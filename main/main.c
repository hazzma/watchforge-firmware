#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <sys/time.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "driver/rtc_io.h"
#include "hal/gpio_ll.h"
#include "soc/gpio_struct.h"
#include "driver/i2c_master.h"
#include "driver/usb_serial_jtag.h"
#include "driver/usb_serial_jtag_vfs.h"
#include "esp_log.h"
#include "esp_pm.h"
#include "esp_timer.h"
#include "esp_sleep.h"
#include "nvs_flash.h"
#include "nvs.h"

#include "display_co5300.h"
#include "touch_cst9217.h"
#include "max17048.h"
#include "max30103.h"
#include "lsm6dso.h"
#include "ui_integration.h"
#include "wifi_manager.h"
#include "diag_cli.h"
#include "ble_manager.h"
#include "pwr_manager.h"
#include "data_model.h"
#include "app_clock.h"
#include "ui.h"

static const char *TAG = "MAIN";

// Documented Hardware GPIOs (NEVER modify pinout)
#define CHRG_STAT_PIN   GPIO_NUM_1   // Open-Drain Active LOW
#define BATT_INT_PIN    GPIO_NUM_2   // MAX17048 ALRT Active LOW
#define BTN_5_PIN       GPIO_NUM_5   // Next Page (Active LOW)
#define BTN_7_PIN       GPIO_NUM_7   // Middle: Wake / Home / Sleep / Hold-Shutdown (Active LOW)
#define BTN_16_PIN      GPIO_NUM_16  // Prev Page (Active LOW)
#define SDAMP_PIN       GPIO_NUM_38  // NS4168 Shutdown (LOW = shutdown)
#define VIBRATOR_PIN    GPIO_NUM_41  // Haptic Motor (Active HIGH)
#define CHRG_EN_PIN     GPIO_NUM_42  // AO3400 PROG FET (HIGH = enable charging)

#define MAX30103_I2C_ADDR 0x57

// Event Task Notification Bits
#define NOTIFY_BTN_ISR       (1U << 0)
#define NOTIFY_BTN_DEBOUNCE  (1U << 1)
#define NOTIFY_BTN7_LONG     (1U << 2)
#define NOTIFY_CHRG_ISR      (1U << 3)
#define NOTIFY_BATT_ALRT_ISR (1U << 4)
#define NOTIFY_UI_SEC        (1U << 5)
#define NOTIFY_CHRG_60S      (1U << 6)
#define NOTIFY_BATT_30M_LOG  (1U << 7)

static TaskHandle_t s_evt_task_handle = NULL;
static esp_timer_handle_t s_btn_debounce_timer = NULL;
static esp_timer_handle_t s_btn7_long_timer = NULL;
static esp_timer_handle_t s_ui_sec_timer = NULL;
static esp_timer_handle_t s_chrg_60s_timer = NULL;
static esp_timer_handle_t s_batt_30m_timer = NULL;

static uint8_t current_hour = 0;
static uint8_t current_min = 0;
static uint8_t current_sec = 0;
static char s_date_buf[32] = "--";
static bool s_time_synced = false;
static int16_t s_tz_offset_min = 0;
static float s_last_soc = 0.0f;
static float s_last_volt = 0.0f;
static uint32_t s_cur_steps = 0;
static bool s_chrg_cutoff_active = false;
static volatile uint32_t s_isr_btn_mask = 0;

static void on_wifi_scan_done(uint16_t count, const wifi_scanned_ap_t *ap_list) {
    ui_update_wifi_scan_results(count, ap_list);
}

static void on_wifi_status_changed(wifi_mgr_state_t state, const char *ip_addr) {
    ESP_LOGW(TAG, "Wi-Fi State=%d, IP=%s", state, ip_addr ? ip_addr : "0.0.0.0");
}

static void save_rtc_nvs(void) {
    if (!s_time_synced) return;
    struct timeval tv;
    gettimeofday(&tv, NULL);
    nvs_handle_t h;
    if (nvs_open("watch_cfg", NVS_READWRITE, &h) == ESP_OK) {
        nvs_set_i64(h, "rtc_epoch", (int64_t)tv.tv_sec);
        nvs_set_i16(h, "tz_min", s_tz_offset_min);
        nvs_commit(h);
        nvs_close(h);
    }
}

static void restore_rtc_nvs(void) {
    nvs_handle_t h;
    if (nvs_open("watch_cfg", NVS_READONLY, &h) == ESP_OK) {
        int64_t ep = 0;
        int16_t tz = 0;
        if (nvs_get_i64(h, "rtc_epoch", &ep) == ESP_OK && ep > 1700000000LL) {
            nvs_get_i16(h, "tz_min", &tz);
            s_tz_offset_min = tz;
            struct timeval tv = { .tv_sec = (time_t)ep, .tv_usec = 0 };
            settimeofday(&tv, NULL);
            // Restored fallback epoch; keep s_time_synced=false until phone syncs
        }
        nvs_close(h);
    }
}

static void format_date_from_tm(const struct tm *ti) {
    static const char *days[]   = {"SUN", "MON", "TUE", "WED", "THU", "FRI", "SAT"};
    static const char *months[] = {"JAN", "FEB", "MAR", "APR", "MAY", "JUN", "JUL", "AUG", "SEP", "OCT", "NOV", "DEC"};
    snprintf(s_date_buf, sizeof(s_date_buf), "%s, %d %s",
             days[ti->tm_wday % 7], ti->tm_mday, months[ti->tm_mon % 12]);
}

static void on_ble_time_sync(uint32_t epoch_sec, int16_t timezone_offset_min) {
    s_tz_offset_min = timezone_offset_min;
    struct timeval tv = { .tv_sec = (time_t)(epoch_sec + (timezone_offset_min * 60)), .tv_usec = 0 };
    settimeofday(&tv, NULL);
    s_time_synced = true;

    struct tm timeinfo;
    gmtime_r(&tv.tv_sec, &timeinfo);
    current_hour = timeinfo.tm_hour;
    current_min  = timeinfo.tm_min;
    current_sec  = timeinfo.tm_sec;

    format_date_from_tm(&timeinfo);
    ui_update_time(current_hour, current_min, current_sec, s_date_buf);
    save_rtc_nvs();
    app_clock_reschedule_alarm();
    diag_ram_log("BLE TIME_SYNC %02u:%02u:%02u %s", current_hour, current_min, current_sec, s_date_buf);
}

static void on_ble_wifi_prov(const char *ssid, const char *password) {
    if (!wifi_manager_is_initialized()) {
        if (wifi_manager_init() != ESP_OK) return;
    }
    wifi_manager_connect(ssid, password);
}

static void on_ble_notif(const char *sender, const char *message) {
    char tbuf[8] = "--";
    if (s_time_synced) {
        snprintf(tbuf, sizeof(tbuf), "%02u:%02u", current_hour, current_min);
    }
    dm_notif_push(sender ? sender : "Notice", sender ? sender : "Notice", message ? message : "", tbuf);
    ui_core_refresh_live();
    diag_ram_log("BLE NOTIF [%s] %s", sender ? sender : "", message ? message : "");
    if (!dm_get_dnd_en() && dm_get_vib_en()) {
        gpio_set_level(VIBRATOR_PIN, 1);
        vTaskDelay(pdMS_TO_TICKS(60));
        gpio_set_level(VIBRATOR_PIN, 0);
    }
}

static void on_ble_call(const char *caller, bool incoming) {
    diag_ram_log("BLE CALL [%s] inc=%d", caller ? caller : "", incoming ? 1 : 0);
    gpio_set_level(VIBRATOR_PIN, incoming ? 1 : 0);
}

static void on_ble_find_watch(bool ring) {
    diag_ram_log("BLE FIND_WATCH=%d", ring ? 1 : 0);
    gpio_set_level(VIBRATOR_PIN, ring ? 1 : 0);
}

static void on_ble_media(const char *title, const char *artist, bool playing) {
    dm_set_music(title, artist, playing);
    diag_ram_log("BLE MEDIA [%s - %s] play=%d", title ? title : "", artist ? artist : "", playing ? 1 : 0);
}

static void on_ble_weather(int16_t temp_c) {
    dm_set_weather(temp_c, true);
    ui_core_refresh_live();
    diag_ram_log("BLE WX=%dC", (int)temp_c);
}

// --- GPIO ISRs (Zero polling, IRAM safe) ---
static void IRAM_ATTR btn_gpio_isr_handler(void *arg) {
    uint32_t pin = (uint32_t)(uintptr_t)arg;
    gpio_ll_intr_disable(&GPIO, pin);
    s_isr_btn_mask |= (1U << pin);
    BaseType_t hpw = pdFALSE;
    if (s_evt_task_handle) {
        xTaskNotifyFromISR(s_evt_task_handle, NOTIFY_BTN_ISR, eSetBits, &hpw);
    }
    if (hpw) portYIELD_FROM_ISR();
}

#if CONFIG_PM_LIGHT_SLEEP_CALLBACKS
static esp_err_t IRAM_ATTR pm_light_sleep_exit_cb(int64_t sleep_time_us, void *arg) {
    (void)sleep_time_us;
    (void)arg;
    if (pwr_state_get() == PWR_STATE_OFF) {
        uint32_t causes = esp_sleep_get_wakeup_causes();
        // EXT1 routes pads to RTC mux, so digital gpio_get_level is unreliable here: trust the cause bits.
        if (causes & (BIT(ESP_SLEEP_WAKEUP_EXT1) | BIT(ESP_SLEEP_WAKEUP_GPIO))) {
            if (s_evt_task_handle) {
                xTaskNotify(s_evt_task_handle, NOTIFY_BTN_ISR, eSetBits);
            }
        }
    }
    return ESP_OK;
}
#endif

static void IRAM_ATTR chrg_gpio_isr_handler(void *arg) {
    (void)arg;
    BaseType_t hpw = pdFALSE;
    if (s_evt_task_handle) {
        xTaskNotifyFromISR(s_evt_task_handle, NOTIFY_CHRG_ISR, eSetBits, &hpw);
    }
    if (hpw) portYIELD_FROM_ISR();
}

static void IRAM_ATTR batt_alrt_isr_handler(void *arg) {
    (void)arg;
    BaseType_t hpw = pdFALSE;
    if (s_evt_task_handle) {
        xTaskNotifyFromISR(s_evt_task_handle, NOTIFY_BATT_ALRT_ISR, eSetBits, &hpw);
    }
    if (hpw) portYIELD_FROM_ISR();
}

// --- esp_timer callbacks (Zero busy loops) ---
static void btn_debounce_cb(void *arg) {
    (void)arg;
    if (s_evt_task_handle) xTaskNotify(s_evt_task_handle, NOTIFY_BTN_DEBOUNCE, eSetBits);
}

static void btn7_long_cb(void *arg) {
    (void)arg;
    if (s_evt_task_handle) xTaskNotify(s_evt_task_handle, NOTIFY_BTN7_LONG, eSetBits);
}

static void ui_sec_cb(void *arg) {
    (void)arg;
    if (s_evt_task_handle) xTaskNotify(s_evt_task_handle, NOTIFY_UI_SEC, eSetBits);
}

static void chrg_60s_cb(void *arg) {
    (void)arg;
    if (s_evt_task_handle) xTaskNotify(s_evt_task_handle, NOTIFY_CHRG_60S, eSetBits);
}

static void batt_30m_cb(void *arg) {
    (void)arg;
    if (s_evt_task_handle) xTaskNotify(s_evt_task_handle, NOTIFY_BATT_30M_LOG, eSetBits);
}

static void arm_button_light_sleep_wakeup(void) {
    // Wait briefly for any active button press/bounce to release before arming LOW-level wakeup
    for (int w = 0; w < 30; w++) {
        if (gpio_get_level(BTN_5_PIN) == 1 &&
            gpio_get_level(BTN_7_PIN) == 1 &&
            gpio_get_level(BTN_16_PIN) == 1) {
            break;
        }
        vTaskDelay(pdMS_TO_TICKS(10));
    }
    const gpio_num_t pins[3] = {BTN_5_PIN, BTN_7_PIN, BTN_16_PIN};
    uint64_t ext1_mask = 0;
    for (int i = 0; i < 3; i++) {
        gpio_intr_disable(pins[i]);
        gpio_sleep_sel_dis(pins[i]);
        gpio_pullup_en(pins[i]);
        gpio_pulldown_dis(pins[i]);
        gpio_wakeup_enable(pins[i], GPIO_INTR_LOW_LEVEL);
        ext1_mask |= (1ULL << pins[i]);
    }
    esp_sleep_enable_gpio_wakeup();
    // EXT1 (RTC controller, level LOW) is the same proven path that wakes from deep sleep on GPIO7;
    // use it for light sleep too so wake never depends on the digital GPIO interrupt matrix.
    esp_sleep_pd_config(ESP_PD_DOMAIN_RTC_PERIPH, ESP_PD_OPTION_ON);
    esp_sleep_enable_ext1_wakeup_io(ext1_mask, ESP_EXT1_WAKEUP_ANY_LOW);
}

static void disarm_button_light_sleep_wakeup(void) {
    esp_sleep_disable_wakeup_source(ESP_SLEEP_WAKEUP_EXT1);
    esp_sleep_disable_wakeup_source(ESP_SLEEP_WAKEUP_GPIO);
    esp_sleep_pd_config(ESP_PD_DOMAIN_RTC_PERIPH, ESP_PD_OPTION_AUTO);
    const gpio_num_t pins[3] = {BTN_5_PIN, BTN_7_PIN, BTN_16_PIN};
    for (int i = 0; i < 3; i++) {
        // EXT1 prepare muxed the pad to RTC; hand it back to the digital GPIO matrix
        rtc_gpio_hold_dis(pins[i]);
        rtc_gpio_deinit(pins[i]);
        gpio_set_direction(pins[i], GPIO_MODE_INPUT);
        gpio_pullup_en(pins[i]);
        gpio_pulldown_dis(pins[i]);
        gpio_wakeup_disable(pins[i]);
        gpio_set_intr_type(pins[i], GPIO_INTR_ANYEDGE);
        gpio_intr_enable(pins[i]);
    }
}

static void refresh_rtc_clock_to_ui(void) {
    if (!s_time_synced) {
        ui_update_time(0, 0, 0, "--");
        return;
    }
    struct timeval tv;
    gettimeofday(&tv, NULL);
    struct tm ti;
    gmtime_r(&tv.tv_sec, &ti);
    current_hour = ti.tm_hour;
    current_min  = ti.tm_min;
    current_sec  = ti.tm_sec;
    ui_update_time(current_hour, current_min, current_sec, s_date_buf);
}

static void read_battery_once(bool log_to_ram) {
    float v = 0.0f, soc = 0.0f;
    if (max17048_read_filtered(&v, &soc)) {
        s_last_volt = v;
        s_last_soc = soc;
        // 80% / 76% charge cutoff hysteresis on CHRG_EN_PIN (GPIO 42)
        if (dm_get_charge_limit_80_en()) {
            if (!s_chrg_cutoff_active && soc >= 80.0f) {
                s_chrg_cutoff_active = true;
                gpio_set_level(CHRG_EN_PIN, 0);
            } else if (s_chrg_cutoff_active && soc <= 76.0f) {
                s_chrg_cutoff_active = false;
                gpio_set_level(CHRG_EN_PIN, 1);
            }
        } else if (s_chrg_cutoff_active) {
            s_chrg_cutoff_active = false;
            gpio_set_level(CHRG_EN_PIN, 1);
        }
        bool charging = (gpio_get_level(CHRG_STAT_PIN) == 0);
        dm_set_battery((uint16_t)(v * 1000.0f), soc, charging);
        dm_set_ble_connected(ble_manager_is_connected());
        ui_update_battery(v, soc, charging);

        uint16_t hw_steps = 0;
        if (lsm6dso_read_steps(&hw_steps)) {
            s_cur_steps = hw_steps;
            dm_set_steps(s_cur_steps);
            ui_update_health(s_cur_steps, 0, 0, 0);
        }
        if (ble_manager_is_connected() && pwr_state_get() != PWR_STATE_OFF) {
            ble_manager_send_telemetry(0, 0, s_cur_steps, soc);
        } else {
            ble_manager_update_telemetry(0, 0, s_cur_steps, soc);
        }

        if (log_to_ram) {
            diag_ram_log("BATT: V=%.3fV (%dmV) SOC=%.2f%% chrg=%d cutoff=%d steps=%lu",
                         v, (int)(v * 1000.0f), soc, charging ? 1 : 0,
                         s_chrg_cutoff_active ? 1 : 0, (unsigned long)s_cur_steps);
        }
    }
}

// --- Power State Transition Hooks (Single Owner: pwr_manager) ---
static void pwr_on_enter_dim(uint8_t dim_b) {
    display_set_brightness_immediate(dim_b);
}

static void pwr_on_exit_dim(uint8_t active_b) {
    display_set_brightness_immediate(active_b);
}

static void pwr_on_enter_off(void) {
    diag_rtc_trace(10);
    if (s_ui_sec_timer) esp_timer_stop(s_ui_sec_timer);
    ui_suspend_for_sleep();
    diag_rtc_trace(11);
    display_sleep_enter();
    diag_rtc_trace(12);
    touch_cst9217_sleep();
    diag_rtc_trace(13);
    ble_manager_set_screen_state(false);
    arm_button_light_sleep_wakeup();
    diag_rtc_trace(14);
    if (diag_usb_is_forced_off() || !usb_serial_jtag_is_connected()) {
        diag_cli_suspend();
    }
    diag_rtc_trace(15);
}

static void pwr_on_exit_off(const char *reason, uint8_t target_b) {
    diag_rtc_trace(20);
    uint32_t causes = esp_sleep_get_wakeup_causes();
    diag_record_wakeup_causes(causes);
    disarm_button_light_sleep_wakeup();
    diag_cli_resume();
    diag_rtc_trace(21);

    // Tactile wake feedback (useful even when LCD is damaged)
    gpio_set_level(VIBRATOR_PIN, 1);
    touch_cst9217_wake_rst_begin();
    gpio_set_level(VIBRATOR_PIN, 0);

    display_wake_prepare();
    diag_rtc_trace(22);
    touch_cst9217_wake_rst_finish();
    ui_resume_and_render_first_frame();
    diag_rtc_trace(23);
    display_wake_display_on(target_b);
    touch_cst9217_resume_task();
    ble_manager_set_screen_state(true);
    diag_rtc_trace(24);

    refresh_rtc_clock_to_ui();
    read_battery_once(false);
    if (s_ui_sec_timer) {
        esp_timer_start_periodic(s_ui_sec_timer, 1000000ULL);
    }
    diag_ram_log("WAKE reason=%s causes=0x%08lX", reason ? reason : "?", (unsigned long)causes);
    if (usb_serial_jtag_is_connected()) {
        printf("[WAKE] reason=%s causes=0x%08lX\n", reason ? reason : "?", (unsigned long)causes);
        fflush(stdout);
    }
    diag_rtc_trace(25);
}

// --- Idle Peripherals Shutdown (v2 butir 1.8) ---
static void shutdown_idle_peripherals(void) {
    gpio_config_t out_cfg = {
        .pin_bit_mask = (1ULL << SDAMP_PIN) | (1ULL << VIBRATOR_PIN) | (1ULL << CHRG_EN_PIN),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    gpio_config(&out_cfg);
    gpio_set_level(SDAMP_PIN, 0);     // NS4168 amplifier shutdown
    gpio_set_level(VIBRATOR_PIN, 0);  // Vibrator motor OFF
    gpio_set_level(CHRG_EN_PIN, 1);   // Keep LTC4054 PROG enabled at boot

    // Put MAX30103 (0x57) into hardware shutdown (REG 0x09 = 0x80) if present on I2C bus
    max30103_init();
}

// --- Interrupt-Driven Event Task (Zero polling) ---
static void system_event_task(void *pvParameters) {
    (void)pvParameters;
    int last_b7 = gpio_get_level(BTN_7_PIN);
    int last_b5 = gpio_get_level(BTN_5_PIN);
    int last_b16 = gpio_get_level(BTN_16_PIN);
    bool btn7_long_fired = false;

    while (1) {
        uint32_t bits = 0;
        xTaskNotifyWait(0, 0xFFFFFFFF, &bits, portMAX_DELAY);

        if (bits & NOTIFY_BTN_ISR) {
            uint32_t mask = s_isr_btn_mask;
            s_isr_btn_mask = 0;
            power_state_t st = pwr_state_get();
            diag_ram_log("BTN_ISR mask=0x%lX state=%s", (unsigned long)mask, pwr_state_str(st));
            if (st == PWR_STATE_OFF) {
                pwr_state_request_on("btn");
                btn7_long_fired = true;
            }
            if (s_btn_debounce_timer) {
                esp_timer_stop(s_btn_debounce_timer);
                esp_timer_start_once(s_btn_debounce_timer, 25000ULL); // 25ms debounce
            }
        }

        if (bits & NOTIFY_BTN_DEBOUNCE) {
            int b7 = gpio_get_level(BTN_7_PIN);
            int b5 = gpio_get_level(BTN_5_PIN);
            int b16 = gpio_get_level(BTN_16_PIN);
            power_state_t st = pwr_state_get();
            bool off_requested = false;

            if (st == PWR_STATE_OFF) {
                if (b7 == 0 || b5 == 0 || b16 == 0) {
                    pwr_state_request_on("btn");
                    btn7_long_fired = (b7 == 0); // Prevent immediate sleep on wake release
                }
            } else {
                pwr_state_notify_activity();

                if (b5 == 0 && last_b5 == 1) {
                    diag_ram_log("BTN5 -> NEXT");
                    if (usb_serial_jtag_is_connected()) printf("[BTN] BTN_5 (GPIO5) -> NEXT\n");
                    ui_tile_next();
                }
                if (b16 == 0 && last_b16 == 1) {
                    diag_ram_log("BTN16 -> PREV");
                    if (usb_serial_jtag_is_connected()) printf("[BTN] BTN_16 (GPIO16) -> PREV\n");
                    ui_tile_prev();
                }

                if (b7 == 0 && last_b7 == 1) {
                    btn7_long_fired = false;
                    if (s_btn7_long_timer) {
                        esp_timer_stop(s_btn7_long_timer);
                        esp_timer_start_once(s_btn7_long_timer, 2500000ULL); // 2.5s hold
                    }
                } else if (b7 == 1 && last_b7 == 0) {
                    if (s_btn7_long_timer) esp_timer_stop(s_btn7_long_timer);
                    if (!btn7_long_fired) {
                        if (!ui_is_on_home()) {
                            diag_ram_log("BTN7 -> HOME");
                            if (usb_serial_jtag_is_connected()) printf("[BTN] BTN_7 (GPIO7) -> HOME\n");
                            ui_tile_home();
                        } else {
                            diag_ram_log("BTN7 -> OFF");
                            if (usb_serial_jtag_is_connected()) printf("[BTN] BTN_7 (GPIO7) -> OFF\n");
                            off_requested = true;
                            pwr_state_request_off("btn7");
                        }
                    }
                    btn7_long_fired = false;
                }
            }

            last_b7 = b7;
            last_b5 = b5;
            last_b16 = b16;

            if (!off_requested && pwr_state_get() != PWR_STATE_OFF) {
                gpio_set_intr_type(BTN_5_PIN, GPIO_INTR_ANYEDGE);
                gpio_set_intr_type(BTN_7_PIN, GPIO_INTR_ANYEDGE);
                gpio_set_intr_type(BTN_16_PIN, GPIO_INTR_ANYEDGE);
                gpio_intr_enable(BTN_5_PIN);
                gpio_intr_enable(BTN_7_PIN);
                gpio_intr_enable(BTN_16_PIN);
            } else {
                arm_button_light_sleep_wakeup();
            }
        }

        if (bits & NOTIFY_BTN7_LONG) {
            if (gpio_get_level(BTN_7_PIN) == 0 && pwr_state_get() != PWR_STATE_OFF) {
                btn7_long_fired = true;
                ui_open_power_confirm();
            }
        }

        if (bits & NOTIFY_CHRG_ISR) {
            bool charging = (gpio_get_level(CHRG_STAT_PIN) == 0);
            pwr_update_usb_lock(usb_serial_jtag_is_connected() || charging, diag_usb_is_forced_off());
            if (charging && s_chrg_60s_timer) {
                esp_timer_start_periodic(s_chrg_60s_timer, 60000000ULL);
            } else if (!charging && s_chrg_60s_timer) {
                esp_timer_stop(s_chrg_60s_timer);
            }
            diag_ram_log("CHRG_STAT=%d", charging ? 0 : 1);
            if (pwr_state_get() != PWR_STATE_OFF) {
                read_battery_once(false);
            }
        }

        if (bits & NOTIFY_BATT_ALRT_ISR) {
            diag_ram_log("MAX17048 ALRT triggered");
            max17048_clear_alert();
            read_battery_once(true);
        }

        if (bits & NOTIFY_CHRG_60S) {
            read_battery_once(false);
        }

        if (bits & NOTIFY_BATT_30M_LOG) {
            read_battery_once(true);
        }

        if (bits & NOTIFY_UI_SEC) {
            if (pwr_state_get() != PWR_STATE_OFF) {
                refresh_rtc_clock_to_ui();
            }
        }
    }
}

static void flush_all_nvs_before_off(void) {
    save_rtc_nvs();
    dm_flush_nvs();
}

void app_main(void) {
    // 1. USB Serial/JTAG VFS
    usb_serial_jtag_vfs_register();
    usb_serial_jtag_vfs_use_nonblocking();
    freopen("/dev/usbserjtag", "w", stdout);
    freopen("/dev/usbserjtag", "w", stderr);
    freopen("/dev/usbserjtag", "r", stdin);
    vTaskDelay(pdMS_TO_TICKS(100));

    printf("\n\n================================================\n");
    printf("   ESP32-S3 AMOLED CO5300 (WatchForge v2 Low-Power)\n");
    printf("================================================\n\n");

    // 2. NVS Flash
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);
    dm_init();

    // 3. Power Manager (80-240 MHz DFS + light_sleep_enable=true)
    pwr_manager_init();
#if CONFIG_PM_LIGHT_SLEEP_CALLBACKS
    esp_pm_sleep_cbs_register_config_t ls_cbs = {
        .exit_cb = pm_light_sleep_exit_cb,
        .exit_cb_prior = 0,
    };
    esp_pm_light_sleep_register_cbs(&ls_cbs);
#endif
    pwr_set_screen_timeout_sec(dm_get_screen_timeout());
    pwr_set_active_brightness((uint8_t)((dm_get_brightness_pct() * 255) / 100));

    // 4. Wi-Fi NOT initialized at boot (Fase 1.6)
    wifi_manager_set_scan_cb(on_wifi_scan_done);
    wifi_manager_set_status_cb(on_wifi_status_changed);

    // 5. NimBLE 5.0 (with Modem Sleep + MAIN_XTAL)
    ble_manager_init("WatchForge-S3");
    if (!dm_get_bt_en()) {
        ble_manager_set_enabled(false);
    }
    ble_manager_set_time_sync_cb(on_ble_time_sync);
    ble_manager_set_wifi_prov_cb(on_ble_wifi_prov);
    ble_manager_set_notif_cb(on_ble_notif);
    ble_manager_set_call_cb(on_ble_call);
    ble_manager_set_find_watch_cb(on_ble_find_watch);
    ble_manager_set_media_cb(on_ble_media);
    ble_manager_set_weather_cb(on_ble_weather);
    ble_manager_set_call_cb(on_ble_call);
    ble_manager_set_find_watch_cb(on_ble_find_watch);

    // 6. Power ON AMOLED & Touch Rail (GPIO 8) and reset CST9217 (GPIO 3 + INT GPIO 4)
    gpio_config_t rst_pwr_cfg = {
        .pin_bit_mask = (1ULL << LCD_RST_PIN) | (1ULL << LCD_EN_PIN),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    gpio_config(&rst_pwr_cfg);
    gpio_set_level(LCD_EN_PIN, 1);
    gpio_set_level(LCD_RST_PIN, 1);
    vTaskDelay(pdMS_TO_TICKS(100));

    gpio_config_t int_out_cfg = {
        .pin_bit_mask = (1ULL << 4),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    gpio_config(&int_out_cfg);
    gpio_set_level(4, 1);
    vTaskDelay(pdMS_TO_TICKS(10));
    gpio_set_level(LCD_RST_PIN, 0);
    vTaskDelay(pdMS_TO_TICKS(50));
    gpio_set_level(LCD_RST_PIN, 1);
    vTaskDelay(pdMS_TO_TICKS(200));

    gpio_config_t int_in_cfg = {
        .pin_bit_mask = (1ULL << 4),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    gpio_config(&int_in_cfg);
    vTaskDelay(pdMS_TO_TICKS(50));

    // 7. Drivers
    touch_cst9217_init();
    max17048_init();
    lsm6dso_init();
    shutdown_idle_peripherals();
    {
        uint32_t boot_causes = esp_sleep_get_wakeup_causes();
        diag_ram_log("BOOT wakeup_causes=0x%08lX", (unsigned long)boot_causes);
        printf("[BOOT] wakeup_causes=0x%08lX\n", (unsigned long)boot_causes);
        // Tactile boot feedback (confirms wake from deep sleep even with broken LCD)
        gpio_set_level(VIBRATOR_PIN, 1);
        vTaskDelay(pdMS_TO_TICKS(80));
        gpio_set_level(VIBRATOR_PIN, 0);
    }

    // 8. UI & Display + Fallback RTC
    restore_rtc_nvs();
    ui_integration_init();
    ui_update_time(0, 0, 0, "--");
    ui_update_health(0, 0, 0, 0);
    read_battery_once(false);

    // 9. Event Task & Timers (100% Interrupt-Driven)
    const esp_timer_create_args_t db_args = { .callback = btn_debounce_cb, .name = "btn_db" };
    esp_timer_create(&db_args, &s_btn_debounce_timer);
    const esp_timer_create_args_t lp_args = { .callback = btn7_long_cb, .name = "btn7_lp" };
    esp_timer_create(&lp_args, &s_btn7_long_timer);
    const esp_timer_create_args_t sec_args = { .callback = ui_sec_cb, .name = "ui_sec" };
    esp_timer_create(&sec_args, &s_ui_sec_timer);
    const esp_timer_create_args_t c60_args = { .callback = chrg_60s_cb, .name = "chrg_60s" };
    esp_timer_create(&c60_args, &s_chrg_60s_timer);
    const esp_timer_create_args_t b30_args = { .callback = batt_30m_cb, .name = "batt_30m" };
    esp_timer_create(&b30_args, &s_batt_30m_timer);

    xTaskCreatePinnedToCore(system_event_task, "sys_evt_btn", 4096, NULL, 3, &s_evt_task_handle, 0);

    // Configure Interrupts for Buttons, CHRG_STAT, BATT_INT
    esp_err_t isr_err = gpio_install_isr_service(0);
    if (isr_err != ESP_OK && isr_err != ESP_ERR_INVALID_STATE) {
        ESP_LOGE(TAG, "gpio_install_isr_service failed: %s", esp_err_to_name(isr_err));
    }

    rtc_gpio_deinit(BTN_7_PIN);
    gpio_config_t btn_cfg = {
        .pin_bit_mask = (1ULL << BTN_5_PIN) | (1ULL << BTN_7_PIN) | (1ULL << BTN_16_PIN),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_ANYEDGE,
    };
    gpio_config(&btn_cfg);
    gpio_isr_handler_add(BTN_5_PIN,  btn_gpio_isr_handler, (void *)(uintptr_t)BTN_5_PIN);
    gpio_isr_handler_add(BTN_7_PIN,  btn_gpio_isr_handler, (void *)(uintptr_t)BTN_7_PIN);
    gpio_isr_handler_add(BTN_16_PIN, btn_gpio_isr_handler, (void *)(uintptr_t)BTN_16_PIN);

    gpio_config_t chrg_cfg = {
        .pin_bit_mask = (1ULL << CHRG_STAT_PIN),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_ANYEDGE,
    };
    gpio_config(&chrg_cfg);
    gpio_isr_handler_add(CHRG_STAT_PIN, chrg_gpio_isr_handler, NULL);

    gpio_config_t batt_int_cfg = {
        .pin_bit_mask = (1ULL << BATT_INT_PIN),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_NEGEDGE,
    };
    gpio_config(&batt_int_cfg);
    gpio_isr_handler_add(BATT_INT_PIN, batt_alrt_isr_handler, NULL);

    // 10. Start power_state machine & USB lock
    pwr_state_callbacks_t cbs = {
        .on_enter_dim = pwr_on_enter_dim,
        .on_exit_dim = pwr_on_exit_dim,
        .on_enter_off = pwr_on_enter_off,
        .on_exit_off = pwr_on_exit_off,
        .on_nvs_flush_before_off = flush_all_nvs_before_off,
    };
    pwr_state_init(&cbs);
    pwr_update_usb_lock(usb_serial_jtag_is_connected(), diag_usb_is_forced_off());
    app_clock_init();

    esp_timer_start_periodic(s_ui_sec_timer, 1000000ULL);
    esp_timer_start_periodic(s_batt_30m_timer, 1800000000ULL); // 30 min ramlog (Gate 1.e)

    diag_cli_init();
    esp_log_level_set("*", ESP_LOG_WARN);
    ESP_LOGW(TAG, "WatchOS v2 Low-Power Engine Ready (USB=%d)", usb_serial_jtag_is_connected() ? 1 : 0);
}
