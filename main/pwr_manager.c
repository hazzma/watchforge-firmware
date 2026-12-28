#include "pwr_manager.h"
#include "esp_pm.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "esp_private/esp_clk.h"
#include "driver/usb_serial_jtag.h"
#include "nvs_flash.h"
#include "nvs.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include "freertos/queue.h"
#include "diag_cli.h"
#include <string.h>

static const char *TAG = "PWR_MGR";

#define NVS_NS_CFG       "watch_cfg"
#define NVS_KEY_TIMEOUT  "scr_timeout"
#define NVS_KEY_BRIGHT   "scr_bright"
#define DIM_LEAD_SEC     5
#define DIM_BRIGHTNESS   51  // ~20% of 255

static pwr_mode_t s_current_mode = PWR_MODE_PERFORMANCE;
static SemaphoreHandle_t s_pwr_mutex = NULL;
static SemaphoreHandle_t s_transition_gate;

void pwr_transition_begin(void) {
    ESP_ERROR_CHECK(xSemaphoreTake(s_transition_gate, portMAX_DELAY) == pdTRUE ? ESP_OK : ESP_FAIL);
}

void pwr_transition_end(void) {
    ESP_ERROR_CHECK(xSemaphoreGive(s_transition_gate) == pdTRUE ? ESP_OK : ESP_FAIL);
}


static volatile power_state_t s_power_state = PWR_STATE_ACTIVE;
static pwr_state_callbacks_t s_cbs = {0};

static esp_pm_lock_handle_t s_active_cpu_lock = NULL;
static esp_pm_lock_handle_t s_active_ls_lock = NULL;
static bool s_active_locks_held = false;

static esp_pm_lock_handle_t s_temp_locks[PWR_LOCK_COUNT] = {0};
static bool s_temp_held[PWR_LOCK_COUNT] = {0};
static uint32_t s_lock_acq_cnt[PWR_LOCK_COUNT] = {0};
static uint32_t s_lock_rel_cnt[PWR_LOCK_COUNT] = {0};
static uint32_t s_lock_err_cnt = 0;
static esp_err_t s_lock_last_err = ESP_OK;
static portMUX_TYPE s_lock_mux = portMUX_INITIALIZER_UNLOCKED;
static portMUX_TYPE s_ls_stat_mux = portMUX_INITIALIZER_UNLOCKED;
static pwr_ls_summary_t s_ls_live = {0};
static pwr_ls_summary_t s_ls_frozen = {0};
static const char *s_temp_lock_names[PWR_LOCK_COUNT] = {
    "pwr_audio", "pwr_alarm", "pwr_wifi", "pwr_hr", "pwr_ble_sync", "pwr_usb", "pwr_dev_no_ls"
};
static volatile bool s_ls_allowed = false; // Default OFF at boot: safe for USB programming/debug
static volatile uint32_t s_keep_awake_mask = 0;

static uint16_t s_timeout_sec = 15;
static uint8_t s_active_brightness = 204; // ~80%
static bool s_nvs_dirty = false;
static uint32_t s_last_wake_latency_us = 0;

static esp_timer_handle_t s_inactivity_timer = NULL;
static esp_timer_handle_t s_nvs_debounce_timer = NULL;

typedef enum {
    PWR_MSG_ACTIVITY = 1,
    PWR_MSG_DIM_TIMEOUT,
    PWR_MSG_OFF_TIMEOUT,
    PWR_MSG_REQ_OFF,
    PWR_MSG_REQ_ON,
    PWR_MSG_NVS_FLUSH
} pwr_msg_type_t;

typedef struct {
    pwr_msg_type_t type;
    int64_t ts_us;
    char reason[24];
} pwr_msg_t;

static QueueHandle_t s_pwr_queue = NULL;

static void acquire_active_locks(void) {
    if (s_active_locks_held) return;
    if (s_active_cpu_lock) esp_pm_lock_acquire(s_active_cpu_lock);
    if (s_active_ls_lock) esp_pm_lock_acquire(s_active_ls_lock);
    s_active_locks_held = true;
}

static void release_active_locks(void) {
    if (!s_active_locks_held) return;
    if (s_active_ls_lock) esp_pm_lock_release(s_active_ls_lock);
    if (s_active_cpu_lock) esp_pm_lock_release(s_active_cpu_lock);
    s_active_locks_held = false;
}

static void arm_inactivity_timer(void) {
    if (!s_inactivity_timer) return;
    esp_timer_stop(s_inactivity_timer);
    if (s_power_state == PWR_STATE_ACTIVE) {
        uint64_t dim_us = (uint64_t)(s_timeout_sec > DIM_LEAD_SEC ? (s_timeout_sec - DIM_LEAD_SEC) : 1) * 1000000ULL;
        esp_timer_start_once(s_inactivity_timer, dim_us);
    } else if (s_power_state == PWR_STATE_DIM) {
        esp_timer_start_once(s_inactivity_timer, (uint64_t)DIM_LEAD_SEC * 1000000ULL);
    }
}

static void inactivity_timer_cb(void *arg) {
    (void)arg;
    if (!s_pwr_queue) return;
    pwr_msg_t msg = {
        .type = (s_power_state == PWR_STATE_ACTIVE) ? PWR_MSG_DIM_TIMEOUT : PWR_MSG_OFF_TIMEOUT,
        .ts_us = esp_timer_get_time(),
        .reason = "timeout"
    };
    xQueueSend(s_pwr_queue, &msg, 0);
}

static void nvs_debounce_cb(void *arg) {
    (void)arg;
    if (!s_pwr_queue) return;
    pwr_msg_t msg = { .type = PWR_MSG_NVS_FLUSH, .ts_us = esp_timer_get_time(), .reason = "debounce" };
    xQueueSend(s_pwr_queue, &msg, 0);
}

void pwr_nvs_flush_now(void) {
    if (!s_nvs_dirty) return;
    nvs_handle_t h;
    if (nvs_open(NVS_NS_CFG, NVS_READWRITE, &h) == ESP_OK) {
        nvs_set_u16(h, NVS_KEY_TIMEOUT, s_timeout_sec);
        nvs_set_u8(h, NVS_KEY_BRIGHT, s_active_brightness);
        nvs_commit(h);
        nvs_close(h);
        s_nvs_dirty = false;
    }
}

static void pwr_state_task(void *arg) {
    (void)arg;
    pwr_msg_t msg;
    while (1) {
        if (xQueueReceive(s_pwr_queue, &msg, portMAX_DELAY) != pdTRUE) continue;

        // Serialize wake state publication with pending AOD/touch events.
        pwr_transition_begin();
        switch (msg.type) {
            case PWR_MSG_ACTIVITY:
                if (s_power_state == PWR_STATE_DIM) {
                    s_power_state = PWR_STATE_ACTIVE;
                    if (s_cbs.on_exit_dim) s_cbs.on_exit_dim(s_active_brightness);
                    arm_inactivity_timer();
                } else if (s_power_state == PWR_STATE_ACTIVE) {
                    arm_inactivity_timer();
                }
                break;

            case PWR_MSG_DIM_TIMEOUT:
                if (s_power_state == PWR_STATE_ACTIVE) {
                    if (s_keep_awake_mask != 0) {
                        arm_inactivity_timer();
                    } else {
                        s_power_state = PWR_STATE_DIM;
                        if (s_cbs.on_enter_dim) s_cbs.on_enter_dim(DIM_BRIGHTNESS);
                        arm_inactivity_timer();
                    }
                }
                break;

            case PWR_MSG_OFF_TIMEOUT:
                if (s_keep_awake_mask != 0) {
                    arm_inactivity_timer();
                    break;
                }
                // fallthrough
            case PWR_MSG_REQ_OFF:
                if (s_power_state != PWR_STATE_OFF) {
                    if (s_inactivity_timer) esp_timer_stop(s_inactivity_timer);
                    if (s_nvs_debounce_timer) esp_timer_stop(s_nvs_debounce_timer);
                    if (s_cbs.on_nvs_flush_before_off) s_cbs.on_nvs_flush_before_off();
                    pwr_nvs_flush_now();

                    if (s_cbs.on_enter_off && !s_cbs.on_enter_off()) {
                        s_power_state = PWR_STATE_ACTIVE;
                        if (s_cbs.on_exit_dim) s_cbs.on_exit_dim(s_active_brightness);
                        arm_inactivity_timer();
                        diag_ram_log("OFF cancelled: panel not ready");
                        break;
                    }
                    s_power_state = PWR_STATE_OFF;
                    release_active_locks();
                    diag_ram_log("PWR -> OFF (%s)", msg.reason);
                }
                break;

            case PWR_MSG_REQ_ON:
                if (strcmp(msg.reason, "sleep_test") == 0) {
                    diag_usb_set_forced_off(false);
                    pwr_update_usb_lock(usb_serial_jtag_is_connected(), false);
                }
                if (s_power_state == PWR_STATE_OFF) {
                    acquire_active_locks();
                    if (s_cbs.on_exit_off && !s_cbs.on_exit_off(msg.reason, s_active_brightness)) {
                        release_active_locks();
                        diag_ram_log("Wake failed: retained OFF, retry with button");
                        break;
                    }
                    s_power_state = PWR_STATE_ACTIVE;
                    diag_cli_resume(); // Publish ACTIVE before unblocking the CLI.
                    s_last_wake_latency_us = (uint32_t)(esp_timer_get_time() - msg.ts_us);
                    diag_ram_log("PWR -> ACTIVE (%s) wake_lat=%lu us", msg.reason, (unsigned long)s_last_wake_latency_us);
                    arm_inactivity_timer();
                } else if (s_power_state == PWR_STATE_DIM) {
                    s_power_state = PWR_STATE_ACTIVE;
                    if (s_cbs.on_exit_dim) s_cbs.on_exit_dim(s_active_brightness);
                    arm_inactivity_timer();
                } else {
                    arm_inactivity_timer();
                }
                break;

            case PWR_MSG_NVS_FLUSH:
                pwr_nvs_flush_now();
                break;
        }
        pwr_transition_end();
    }
}

esp_err_t pwr_manager_init(void) {
    if (!s_transition_gate) s_transition_gate = xSemaphoreCreateMutex();
    if (!s_pwr_mutex) {
        s_pwr_mutex = xSemaphoreCreateMutex();
    }
    if (!s_transition_gate || !s_pwr_mutex) return ESP_ERR_NO_MEM;

#if CONFIG_PM_ENABLE
    esp_pm_config_t pm_config = {
        .max_freq_mhz = 240,
        .min_freq_mhz = 80,
        .light_sleep_enable = true
    };
    esp_err_t err = esp_pm_configure(&pm_config);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Failed to configure PM: %s", esp_err_to_name(err));
        return err;
    }

    ESP_ERROR_CHECK(esp_pm_lock_create(ESP_PM_CPU_FREQ_MAX, 0, "pwr_active_cpu", &s_active_cpu_lock));
    ESP_ERROR_CHECK(esp_pm_lock_create(ESP_PM_NO_LIGHT_SLEEP, 0, "pwr_active_ls", &s_active_ls_lock));
    for (int i = 0; i < PWR_LOCK_COUNT; i++) {
        ESP_ERROR_CHECK(esp_pm_lock_create(ESP_PM_NO_LIGHT_SLEEP, 0, s_temp_lock_names[i], &s_temp_locks[i]));
    }
    acquire_active_locks();
    pwr_set_light_sleep_allowed(true); // Light sleep allowed when PWR_STATE_OFF and USB unplugged
#endif

    // Load persisted timeout & brightness from NVS
    nvs_handle_t h;
    if (nvs_open(NVS_NS_CFG, NVS_READONLY, &h) == ESP_OK) {
        uint16_t t = 15;
        uint8_t b = 204;
        if (nvs_get_u16(h, NVS_KEY_TIMEOUT, &t) == ESP_OK &&
            (t == 10 || t == 15 || t == 30 || t == 60)) {
            s_timeout_sec = t;
        }
        if (nvs_get_u8(h, NVS_KEY_BRIGHT, &b) == ESP_OK && b >= 20) {
            s_active_brightness = b;
        }
        nvs_close(h);
    }

    s_current_mode = PWR_MODE_PERFORMANCE;
    ESP_LOGW(TAG, "PM initialized: 80-240 MHz DFS + light_sleep=true, timeout=%us", s_timeout_sec);
    return ESP_OK;
}

void pwr_state_init(const pwr_state_callbacks_t *cbs) {
    if (cbs) s_cbs = *cbs;
    if (!s_pwr_queue) {
        s_pwr_queue = xQueueCreate(16, sizeof(pwr_msg_t));
        const esp_timer_create_args_t inact_args = {
            .callback = inactivity_timer_cb,
            .name = "pwr_inact"
        };
        esp_timer_create(&inact_args, &s_inactivity_timer);

        const esp_timer_create_args_t nvs_args = {
            .callback = nvs_debounce_cb,
            .name = "pwr_nvs"
        };
        esp_timer_create(&nvs_args, &s_nvs_debounce_timer);

        ESP_ERROR_CHECK(s_pwr_queue && s_inactivity_timer && s_nvs_debounce_timer ? ESP_OK : ESP_ERR_NO_MEM);
        ESP_ERROR_CHECK(xTaskCreatePinnedToCore(pwr_state_task, "pwr_state", 4096, NULL, 4, NULL, 0)
                        == pdPASS ? ESP_OK : ESP_ERR_NO_MEM);
        arm_inactivity_timer();
    }
}

power_state_t pwr_state_get(void) {
    return s_power_state;
}

const char *pwr_state_str(power_state_t st) {
    switch (st) {
        case PWR_STATE_ACTIVE: return "ACTIVE";
        case PWR_STATE_DIM:    return "DIM";
        case PWR_STATE_OFF:    return "OFF";
        default:               return "?";
    }
}

void pwr_state_notify_activity(void) {
    if (!s_pwr_queue) return;
    pwr_msg_t msg = { .type = PWR_MSG_ACTIVITY, .ts_us = esp_timer_get_time(), .reason = "touch" };
    xQueueSend(s_pwr_queue, &msg, 0);
}

void pwr_state_request_off(const char *reason) {
    if (!s_pwr_queue) return;
    pwr_msg_t msg = { .type = PWR_MSG_REQ_OFF, .ts_us = esp_timer_get_time() };
    snprintf(msg.reason, sizeof(msg.reason), "%s", reason ? reason : "manual");
    xQueueSend(s_pwr_queue, &msg, 0);
}

void pwr_state_request_on(const char *reason) {
    if (!s_pwr_queue) return;
    pwr_msg_t msg = { .type = PWR_MSG_REQ_ON, .ts_us = esp_timer_get_time() };
    snprintf(msg.reason, sizeof(msg.reason), "%s", reason ? reason : "wake");
    xQueueSend(s_pwr_queue, &msg, 0);
}

// Task callers only. Never touch the reference-counted IDF lock if
// synchronization failed. Use one mutex for the policy and the held flags.
static void set_temp_lock(pwr_lock_id_t id, bool hold) {
    if (id < 0 || id >= PWR_LOCK_COUNT || !s_temp_locks[id]) return;
    if (xSemaphoreTake(s_pwr_mutex, portMAX_DELAY) != pdTRUE) return;
    if (s_temp_held[id] != hold) {
        esp_err_t err = hold ? esp_pm_lock_acquire(s_temp_locks[id])
                             : esp_pm_lock_release(s_temp_locks[id]);
        if (err == ESP_OK) {
            s_temp_held[id] = hold;
            if (hold) s_lock_acq_cnt[id]++;
            else s_lock_rel_cnt[id]++;
        } else {
            s_lock_err_cnt++;
            s_lock_last_err = err;
        }
    }
    if (id == PWR_LOCK_DEV_NO_LS) {
        portENTER_CRITICAL(&s_lock_mux);
        s_ls_allowed = !s_temp_held[id];
        portEXIT_CRITICAL(&s_lock_mux);
    }
    xSemaphoreGive(s_pwr_mutex);
}

void pwr_lock_acquire(pwr_lock_id_t id) { set_temp_lock(id, true); }
void pwr_lock_release(pwr_lock_id_t id) { set_temp_lock(id, false); }

bool pwr_lock_is_held(pwr_lock_id_t id) {
    if (id < 0 || id >= PWR_LOCK_COUNT || !s_pwr_mutex) return false;
    if (xSemaphoreTake(s_pwr_mutex, portMAX_DELAY) != pdTRUE) return false;
    bool held = s_temp_held[id];
    xSemaphoreGive(s_pwr_mutex);
    return held;
}

void pwr_update_usb_lock(bool usb_present, bool usb_forced_off) {
    if (usb_present && !usb_forced_off) {
        pwr_lock_acquire(PWR_LOCK_USB);
    } else {
        pwr_lock_release(PWR_LOCK_USB);
    }
}

void pwr_set_light_sleep_allowed(bool allowed) {
    set_temp_lock(PWR_LOCK_DEV_NO_LS, !allowed);
    if (!allowed) diag_cli_resume();
}

bool pwr_is_light_sleep_allowed(void) {
    portENTER_CRITICAL(&s_lock_mux);
    bool v = s_ls_allowed;
    portEXIT_CRITICAL(&s_lock_mux);
    return v;
}

void pwr_ls_begin_off(void) {
    int64_t now = esp_timer_get_time();
    portENTER_CRITICAL(&s_ls_stat_mux);
    memset(&s_ls_live, 0, sizeof(s_ls_live));
    s_ls_live.valid = true;
    s_ls_live.off_start_us = now;
    portEXIT_CRITICAL(&s_ls_stat_mux);
}

void IRAM_ATTR pwr_ls_record_exit(int64_t sleep_time_us, uint32_t causes_mask) {
    portENTER_CRITICAL_ISR(&s_ls_stat_mux);
    if (s_ls_live.valid) {
        s_ls_live.exit_count++;
        if (sleep_time_us > 0) {
            uint64_t su = (uint64_t)sleep_time_us;
            s_ls_live.slept_us += su;
            if (su > s_ls_live.max_sleep_us) s_ls_live.max_sleep_us = su;
        }
        if (causes_mask == 0) {
            s_ls_live.wake_causes[0]++;
        } else {
            for (int i = 0; i < 16; i++) {
                if (causes_mask & (1U << i)) s_ls_live.wake_causes[i]++;
            }
        }
    }
    portEXIT_CRITICAL_ISR(&s_ls_stat_mux);
}

void pwr_ls_freeze_off(void) {
    int64_t now = esp_timer_get_time();
    portENTER_CRITICAL(&s_ls_stat_mux);
    if (s_ls_live.valid) {
        if (now >= s_ls_live.off_start_us) {
            s_ls_live.wall_off_us = (uint64_t)(now - s_ls_live.off_start_us);
        }
        s_ls_frozen = s_ls_live;
        s_ls_live.valid = false;
    }
    portEXIT_CRITICAL(&s_ls_stat_mux);
}

void pwr_get_ls_summary(pwr_ls_summary_t *out_frozen, pwr_ls_summary_t *out_live) {
    int64_t now = esp_timer_get_time();
    portENTER_CRITICAL(&s_ls_stat_mux);
    if (out_frozen) *out_frozen = s_ls_frozen;
    if (out_live) {
        *out_live = s_ls_live;
        if (out_live->valid && now >= out_live->off_start_us) {
            out_live->wall_off_us = (uint64_t)(now - out_live->off_start_us);
        }
    }
    portEXIT_CRITICAL(&s_ls_stat_mux);
}

void pwr_get_lock_diag(pwr_lock_diag_t *out) {
    if (!out) return;
    memset(out, 0, sizeof(*out));
    if (!s_pwr_mutex || xSemaphoreTake(s_pwr_mutex, portMAX_DELAY) != pdTRUE) return;
    for (int i = 0; i < PWR_LOCK_COUNT; i++) {
        if (s_temp_held[i]) out->held_mask |= (1U << i);
        out->acq_count[i] = s_lock_acq_cnt[i];
        out->rel_count[i] = s_lock_rel_cnt[i];
    }
    out->err_count = s_lock_err_cnt;
    out->last_err = s_lock_last_err;
    xSemaphoreGive(s_pwr_mutex);
}

void pwr_set_screen_timeout_sec(uint16_t sec) {
    if (sec != 10 && sec != 15 && sec != 30 && sec != 60) return;
    s_timeout_sec = sec;
    pwr_nvs_mark_dirty(false);
    if (s_power_state != PWR_STATE_OFF) {
        arm_inactivity_timer();
    }
}

uint16_t pwr_get_screen_timeout_sec(void) {
    return s_timeout_sec;
}

void pwr_set_active_brightness(uint8_t level) {
    if (level < 20) level = 20;
    s_active_brightness = level;
    pwr_nvs_mark_dirty(false);
}

uint8_t pwr_get_active_brightness(void) {
    return s_active_brightness;
}

void pwr_nvs_mark_dirty(bool animating_or_swiping) {
    s_nvs_dirty = true;
    if (!s_nvs_debounce_timer) return;
    esp_timer_stop(s_nvs_debounce_timer);
    if (!animating_or_swiping) {
        esp_timer_start_once(s_nvs_debounce_timer, 2000000ULL); // 2s debounce
    }
}

uint32_t pwr_get_last_wake_latency_us(void) {
    return s_last_wake_latency_us;
}

esp_err_t pwr_manager_set_mode(pwr_mode_t mode) {
    if (s_pwr_mutex) {
        if (xSemaphoreTake(s_pwr_mutex, pdMS_TO_TICKS(10)) != pdTRUE) {
            return ESP_ERR_TIMEOUT;
        }
    }

    int target_freq = 240;
    switch (mode) {
        case PWR_MODE_PERFORMANCE: target_freq = 240; break;
        case PWR_MODE_BALANCED:    target_freq = 160; break;
        case PWR_MODE_ECO:         target_freq = 80;  break;
        default:
            if (s_pwr_mutex) xSemaphoreGive(s_pwr_mutex);
            return ESP_ERR_INVALID_ARG;
    }

#if CONFIG_PM_ENABLE
    esp_pm_config_t pm_config = {
        .max_freq_mhz = target_freq,
        .min_freq_mhz = 80,
        .light_sleep_enable = true
    };
    esp_err_t err = esp_pm_configure(&pm_config);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Failed to switch CPU clock to %d MHz: %s", target_freq, esp_err_to_name(err));
        if (s_pwr_mutex) xSemaphoreGive(s_pwr_mutex);
        return err;
    }
#endif

    s_current_mode = mode;
    if (s_pwr_mutex) xSemaphoreGive(s_pwr_mutex);
    return ESP_OK;
}

pwr_mode_t pwr_manager_get_mode(void) {
    return s_current_mode;
}

uint32_t pwr_manager_get_cpu_freq_mhz(void) {
    return (uint32_t)(esp_clk_cpu_freq() / 1000000ULL);
}

const char* pwr_manager_get_mode_str(void) {
    switch (s_current_mode) {
        case PWR_MODE_PERFORMANCE: return "PERFORMANCE (240MHz)";
        case PWR_MODE_BALANCED:    return "BALANCED (160MHz)";
        case PWR_MODE_ECO:         return "ECO SAVING (80MHz)";
        default:                   return "UNKNOWN";
    }
}

void pwr_keep_awake_set(pwr_keep_awake_src_t src, bool active) {
    uint32_t prev = s_keep_awake_mask;
    if (active) {
        s_keep_awake_mask |= (uint32_t)src;
        pwr_state_notify_activity();
    } else {
        s_keep_awake_mask &= ~(uint32_t)src;
        if (prev != 0 && s_keep_awake_mask == 0) {
            // Reset inactivity timer cleanly so user gets a full timeout window to read results
            pwr_state_notify_activity();
        }
    }
}

uint32_t pwr_keep_awake_get_mask(void) {
    return s_keep_awake_mask;
}
