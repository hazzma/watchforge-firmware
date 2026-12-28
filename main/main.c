#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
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
#include "ui/ui_apps.h"
#include "ui/ui_aod.h"
#include "ui/ui_camera.h"
#include "ui/ui_reply.h"
#include "ui/ui_music.h"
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
#define TOUCH_INT_PIN   GPIO_NUM_4   // CST9217 INT Active LOW
#define BTN_5_PIN       GPIO_NUM_5   // Next Page (Active LOW)
#define BTN_7_PIN       GPIO_NUM_7   // Middle: Wake / Home / Sleep / Hold-Shutdown (Active LOW)
#define GYRO_INT_PIN    GPIO_NUM_15  // LSM6DSO INT1/INT2 Active HIGH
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
#define NOTIFY_GYRO_ISR      (1U << 8)
#define NOTIFY_TOUCH_WAKE_ISR (1U << 9)
#define NOTIFY_AOD_MIN_TICK    (1U << 10)
#define NOTIFY_AOD_MEDIA_UPD   (1U << 11)
#define NOTIFY_SINGLE_TAP_EXP  (1U << 12)
#define NOTIFY_AOD_PEEK_END    (1U << 13)
#define NOTIFY_TEMP_AOD_END    (1U << 14)
#define NOTIFY_RTW_POLL        (1U << 15)
#define NOTIFY_CALL_EVT        (1U << 16)
#define NOTIFY_BTN_REBOOT_COMBO (1U << 17)

// --- Raise-to-Wake (RTW) Tunables & Safe Effective-Mode Control ---
#define RTW_POLL_MS             80U         // Opt-in gyro+accel fusion cadence (ms)
#define RTW_ACCEL_POLL_MS       250U        // Opt-in accel-only cadence (ms, gyro OFF)
#define RTW_MAX_ERR_STREAK      8           // Stop poll timer after consecutive read errors
#define RTW_GYRO_MIN_DPS        110.0f      // Wrist-twist angular velocity threshold (100-140 dps)
#define RTW_MOTION_WINDOW_MS    700         // Max window after wrist twist for dwell to complete
#define RTW_PITCH_MIN_DEG       15.0f       // Viewing window min tilt from horizontal (deg)
#define RTW_PITCH_MAX_DEG       65.0f       // Viewing window max tilt from horizontal (deg)
#define RTW_ROLL_MAX_DEG        35.0f       // Viewing window max cross-axis roll (deg)
#define RTW_WRIST_DOWN_DEG      75.0f       // Tilt >=75 deg (or az > -0.25g) = wrist down / relaxed
#define RTW_DWELL_MS            200         // Continuous hold in viewing window before firing (ms)
#define RTW_COOLDOWN_MS         1500        // Minimum lockout after RTW fires (ms)
#define RTW_TEMP_AOD_MS         4500000ULL  // Case 1: 4.5s temporary AOD on RTW
#define RTW_AOD_BOOST_MS        5000000ULL  // Case 2: 5.0s AOD brightness boost on RTW

static TaskHandle_t s_evt_task_handle = NULL;
static uint8_t s_phone_vol_pct = 50;

static bool s_chrg_state = false;
static uint8_t s_chrg_debounce_cnt = 0;
static float s_last_crate = 0.0f;
static float s_last_soc = 0.0f;
static float s_last_volt = 0.0f;
static uint32_t s_batt_model_seq = 0;
static bool s_last_soc_valid = false;
static int64_t s_last_batt_ts_us = 0;

static uint32_t s_rtw_isr_count = 0;
static uint32_t s_rtw_wake_count = 0;
static uint32_t s_rtw_reject_count = 0;
static const char *s_rtw_last_reject = "none";
static float s_rtw_last_az_g = 0.0f;
static volatile rtw_eff_mode_t s_rtw_req_mode = RTW_EFF_OFF; /* Safe diagnostic default: no auto polling */
static volatile rtw_eff_mode_t s_rtw_eff_mode = RTW_EFF_OFF;
static const char *s_rtw_mode_reason = "default_off";
static volatile bool s_rtw_pin_verified = false;
static volatile bool s_rtw_stopped_on_err = false;
static volatile uint32_t s_rtw_timer_fires = 0;
static uint32_t s_rtw_svc_calls = 0;
static uint32_t s_rtw_valid_reads = 0;
static uint32_t s_rtw_read_errors = 0;
static uint8_t s_rtw_err_streak = 0;

const char *power_rtw_mode_str(rtw_eff_mode_t m) {
    switch (m) {
        case RTW_EFF_OFF:            return "off";
        case RTW_EFF_ACCEL_250MS:    return "accel";
        case RTW_EFF_ORIG_GYRO_80MS: return "orig";
        case RTW_EFF_HW_INT:         return "int";
        default:                     return "?";
    }
}

static rtw_eff_mode_t rtw_resolve_effective_mode(const char **out_reason) {
    if (!dm_get_raise_to_wake_en()) {
        if (out_reason) *out_reason = "pref_off";
        return RTW_EFF_OFF;
    }
    if (s_rtw_req_mode == RTW_EFF_OFF) {
        if (out_reason) *out_reason = s_rtw_pin_verified ? "req_off" : "pin_unverified_default_off";
        return RTW_EFF_OFF;
    }
    if (!lsm6dso_is_healthy()) {
        if (out_reason) *out_reason = "imu_unhealthy";
        return RTW_EFF_OFF;
    }
    if (s_rtw_req_mode == RTW_EFF_HW_INT && !s_rtw_pin_verified) {
        if (out_reason) *out_reason = "pin_unverified";
        return RTW_EFF_OFF;
    }
    if (out_reason) *out_reason = "ok";
    return s_rtw_req_mode;
}

void power_set_rtw_pin_verified(bool verified) {
    s_rtw_pin_verified = verified;
}

bool power_set_rtw_mode_req(const char *mode_str) {
    if (!mode_str) return false;
    if (strcmp(mode_str, "off") == 0) s_rtw_req_mode = RTW_EFF_OFF;
    else if (strcmp(mode_str, "accel") == 0) s_rtw_req_mode = RTW_EFF_ACCEL_250MS;
    else if (strcmp(mode_str, "orig") == 0) s_rtw_req_mode = RTW_EFF_ORIG_GYRO_80MS;
    else if (strcmp(mode_str, "int") == 0) s_rtw_req_mode = RTW_EFF_HW_INT;
    else return false;
    s_rtw_stopped_on_err = false;
    s_rtw_err_streak = 0;
    const char *why = "ok";
    s_rtw_eff_mode = rtw_resolve_effective_mode(&why);
    s_rtw_mode_reason = why;
    return true;
}

static bool power_is_charging_eval(bool debounce, float *out_crate) {
    int chrg_stat = gpio_get_level(CHRG_STAT_PIN);
    bool usb_present = usb_serial_jtag_is_connected();
    float crate = s_last_crate;
    float tmp_c = 0.0f;
    if (max17048_read_crate(&tmp_c) == ESP_OK) {
        crate = tmp_c;
        s_last_crate = tmp_c;
    }
    if (out_crate) *out_crate = crate;

    bool raw_chrg;
    if (crate > 1.0f) {
        raw_chrg = true;
    } else if (crate < -1.0f) {
        raw_chrg = false;
    } else {
        raw_chrg = (chrg_stat == 0) && (usb_present || crate > 0.5f);
    }

    if (!debounce) {
        s_chrg_state = raw_chrg;
        s_chrg_debounce_cnt = 0;
    } else {
        if (raw_chrg != s_chrg_state) {
            if (++s_chrg_debounce_cnt >= 2) {
                s_chrg_state = raw_chrg;
                s_chrg_debounce_cnt = 0;
            }
        } else {
            s_chrg_debounce_cnt = 0;
        }
    }
    return s_chrg_state;
}

void power_get_chrg_diag(power_chrg_diag_t *out) {
    if (!out) return;
    memset(out, 0, sizeof(*out));
    max17048_raw_sample_t raw;
    (void)max17048_read_raw(&raw);
    max17048_diag_t gd;
    max17048_get_diag(&gd);
    int64_t now = esp_timer_get_time();

    out->chrg_stat = gpio_get_level(CHRG_STAT_PIN);
    out->chrg_en = gpio_get_level(CHRG_EN_PIN);
    out->usb_present = usb_serial_jtag_is_connected();
    out->hw_charging = (out->chrg_stat == 0);
    out->crate_valid = (raw.crate_err == ESP_OK);
    out->crate_pct_hr = out->crate_valid ? raw.crate_pct_hr : 0.0f;
    out->est_trend = (!out->crate_valid) ? 0 :
                     (raw.crate_pct_hr > 1.0f ? 1 : (raw.crate_pct_hr < -1.0f ? -1 : 0));
    out->vbat_v = raw.valid ? raw.voltage_v : 0.0f;
    out->soc_pct = raw.valid ? raw.soc_pct : 0.0f;
    out->is_charging = s_chrg_state; /* read-only cached debounced state */
    out->vcell_raw = raw.vcell_raw;
    out->soc_raw = raw.soc_raw;
    out->crate_raw = raw.crate_raw;
    out->vcell_err = raw.vcell_err;
    out->soc_err = raw.soc_err;
    out->crate_err = raw.crate_err;
    out->raw_valid = raw.valid;
    out->filtered_valid = s_last_soc_valid;
    out->filtered_v = s_last_volt;
    out->filtered_soc = s_last_soc;
    out->sample_age_ms = (s_last_batt_ts_us > 0 && now >= s_last_batt_ts_us) ? ((now - s_last_batt_ts_us) / 1000) : -1;
    out->model_seq = s_batt_model_seq;
    out->err_count = gd.err_count;
    out->partial_err_count = gd.partial_err_count;
}

void power_get_rtw_diag(power_rtw_diag_t *out) {
    if (!out) return;
    const char *why = "ok";
    rtw_eff_mode_t eff = rtw_resolve_effective_mode(&why);
    out->rtw_enabled = dm_get_raise_to_wake_en();
    out->req_mode = s_rtw_req_mode;
    out->eff_mode = eff;
    out->mode_reason = s_rtw_stopped_on_err ? "i2c_err_stop" : why;
    out->pin_verified = s_rtw_pin_verified;
    out->stopped_on_err = s_rtw_stopped_on_err;
    out->gpio15_lvl = gpio_get_level(GYRO_INT_PIN);
    out->timer_fires = s_rtw_timer_fires;
    out->svc_calls = s_rtw_svc_calls;
    out->valid_reads = s_rtw_valid_reads;
    out->read_errors = s_rtw_read_errors;
    out->isr_count = s_rtw_isr_count;
    out->wake_count = s_rtw_wake_count;
    out->reject_count = s_rtw_reject_count;
    out->last_reject_reason = s_rtw_last_reject;
    out->last_az_g = s_rtw_last_az_g;
}
static int64_t s_last_off_ms = 0;
static esp_timer_handle_t s_btn_debounce_timer = NULL;
static esp_timer_handle_t s_btn7_long_timer = NULL;
static esp_timer_handle_t s_btn_reboot_timer = NULL;
static esp_timer_handle_t s_ui_sec_timer = NULL;
static esp_timer_handle_t s_chrg_60s_timer = NULL;
static esp_timer_handle_t s_batt_30m_timer = NULL;
static esp_timer_handle_t s_aod_min_timer    = NULL;
static esp_timer_handle_t s_single_tap_timer = NULL;
static esp_timer_handle_t s_aod_peek_timer   = NULL;
static esp_timer_handle_t s_temp_aod_timer   = NULL;
static esp_timer_handle_t s_rtw_poll_timer   = NULL;

static volatile bool s_aod_active = false;
static volatile bool s_temp_aod_active = false;
static volatile bool s_aod_peeking = false;
static volatile bool s_aod_raise_temp = false;
static volatile bool s_aod_boost_by_rtw = false;
static bool    s_rtw_armed = false;
static int64_t s_rtw_motion_ts_ms = 0;
static int64_t s_rtw_dwell_start_ms = 0;
static int64_t s_rtw_last_fire_ms = 0;
static uint8_t s_rtw_wrist_down_cnt = 0;
static uint16_t s_aod_elapsed_min = 0;
static int64_t  s_last_tap_rel_ms = 0;
static uint8_t  s_aod_still_min = 0;
static float    s_aod_prev_ax = 0.0f, s_aod_prev_ay = 0.0f, s_aod_prev_az = 0.0f;
static bool     s_aod_has_prev_imu = false;

static uint8_t current_hour = 0;
static uint8_t current_min = 0;
static uint8_t current_sec = 0;
static char s_date_buf[32] = "--";
static bool s_time_synced = false;
static int16_t s_tz_offset_min = 0;
static uint32_t s_cur_steps = 0;
static RTC_DATA_ATTR uint16_t s_rtc_last_hw_steps = 0;
static RTC_DATA_ATTR uint32_t s_rtc_hw_magic = 0;
#define RTC_HW_STEP_MAGIC 0x48575331U

static void sync_hw_steps_to_dm(void) {
    uint16_t hw_steps = 0;
    if (!lsm6dso_read_steps(&hw_steps)) {
        s_cur_steps = dm_get_steps();
        return;
    }
    if (s_rtc_hw_magic != RTC_HW_STEP_MAGIC) {
        s_rtc_last_hw_steps = hw_steps;
        s_rtc_hw_magic = RTC_HW_STEP_MAGIC;
    } else if (hw_steps != s_rtc_last_hw_steps) {
        uint32_t delta = (hw_steps >= s_rtc_last_hw_steps)
                         ? (uint32_t)(hw_steps - s_rtc_last_hw_steps)
                         : (uint32_t)hw_steps;
        s_rtc_last_hw_steps = hw_steps;
        if (delta > 0 && delta < 50000U) {
            dm_add_steps(delta);
        }
    }
    s_cur_steps = dm_get_steps();
}

static void check_daily_step_rollover(void) {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    if (tv.tv_sec <= 1700000000LL) return;
    struct tm ti;
    gmtime_r(&tv.tv_sec, &ti);
    uint32_t yyyymmdd = (uint32_t)((ti.tm_year + 1900) * 10000 + (ti.tm_mon + 1) * 100 + ti.tm_mday);
    if (dm_steps_check_rollover(yyyymmdd, (uint8_t)ti.tm_wday)) {
        lsm6dso_reset_steps();
        s_rtc_last_hw_steps = 0;
        s_rtc_hw_magic = RTC_HW_STEP_MAGIC;
        s_cur_steps = 0;
        ui_update_health(0, dm_get_hr_bpm(), dm_get_spo2_pct(), 0);
        diag_ram_log("STEP_ROLLOVER date=%lu", (unsigned long)yyyymmdd);
    }
}
static bool s_chrg_cutoff_active = false;
static volatile uint32_t s_isr_btn_mask = 0;
static volatile int64_t s_last_wake_ms = 0;
static int64_t s_last_tap_wake_ms = 0;
static esp_timer_handle_t s_ble_vib_timer = NULL;

static void ble_vib_off_cb(void *arg) {
    (void)arg;
    gpio_set_level(VIBRATOR_PIN, 0);
}

static void ble_vib_pulse_ms(uint32_t ms) {
    if (dm_get_dnd_en() || !dm_get_vib_en()) return;
    if (!s_ble_vib_timer) {
        const esp_timer_create_args_t args = {
            .callback = ble_vib_off_cb,
            .name = "ble_vib"
        };
        esp_timer_create(&args, &s_ble_vib_timer);
    }
    gpio_set_level(VIBRATOR_PIN, 1);
    if (s_ble_vib_timer) {
        esp_timer_stop(s_ble_vib_timer);
        esp_timer_start_once(s_ble_vib_timer, (uint64_t)ms * 1000ULL);
    }
}

static void on_wifi_scan_done(uint16_t count, const wifi_scanned_ap_t *ap_list) {
    ui_update_wifi_scan_results(count, ap_list);
}

static void on_wifi_status_changed(wifi_mgr_state_t state, const char *ip_addr) {
    ESP_LOGW(TAG, "Wi-Fi State=%d, IP=%s", state, ip_addr ? ip_addr : "0.0.0.0");
}

static void format_date_from_tm(const struct tm *ti) {
    static const char *days[]   = {"SUN", "MON", "TUE", "WED", "THU", "FRI", "SAT"};
    static const char *months[] = {"JAN", "FEB", "MAR", "APR", "MAY", "JUN", "JUL", "AUG", "SEP", "OCT", "NOV", "DEC"};
    snprintf(s_date_buf, sizeof(s_date_buf), "%s, %d %s",
             days[ti->tm_wday % 7], ti->tm_mday, months[ti->tm_mon % 12]);
}

static void save_rtc_nvs(void) {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    if (!s_time_synced && tv.tv_sec <= 1700000000LL) return;
    nvs_handle_t h;
    if (nvs_open("watch_cfg", NVS_READWRITE, &h) == ESP_OK) {
        nvs_set_i64(h, "rtc_epoch", (int64_t)tv.tv_sec);
        nvs_set_i16(h, "tz_min", s_tz_offset_min);
        nvs_commit(h);
        nvs_close(h);
    }
}

void main_persist_rtc_now(void) {
    save_rtc_nvs();
}

static void restore_rtc_nvs(void) {
    struct timeval tv_now;
    gettimeofday(&tv_now, NULL);
    esp_reset_reason_t rst = esp_reset_reason();

    if (tv_now.tv_sec > 1700000000LL) {
        // Preserve ESP32-S3 internal RTC across deep sleep / soft reset
        nvs_handle_t h;
        if (nvs_open("watch_cfg", NVS_READONLY, &h) == ESP_OK) {
            nvs_get_i16(h, "tz_min", &s_tz_offset_min);
            nvs_close(h);
        }
        struct tm ti;
        gmtime_r(&tv_now.tv_sec, &ti);
        format_date_from_tm(&ti);
        s_time_synced = true;
        check_daily_step_rollover();
        ESP_LOGW(TAG, "RTC preserved (rst=%d, epoch=%lld)", (int)rst, (long long)tv_now.tv_sec);
        return;
    }

    // Cold boot / power loss: fall back to NVS rtc_epoch
    nvs_handle_t h;
    if (nvs_open("watch_cfg", NVS_READONLY, &h) == ESP_OK) {
        int64_t ep = 0;
        int16_t tz = 0;
        if (nvs_get_i64(h, "rtc_epoch", &ep) == ESP_OK && ep > 1700000000LL) {
            nvs_get_i16(h, "tz_min", &tz);
            s_tz_offset_min = tz;
            struct timeval tv = { .tv_sec = (time_t)ep, .tv_usec = 0 };
            settimeofday(&tv, NULL);
            struct tm ti;
            gmtime_r(&tv.tv_sec, &ti);
            format_date_from_tm(&ti);
            s_time_synced = true;
            check_daily_step_rollover();
            ESP_LOGW(TAG, "RTC restored from NVS fallback (epoch=%lld)", (long long)ep);
        }
        nvs_close(h);
    }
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
    check_daily_step_rollover();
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
    ui_request_refresh_live();
    diag_ram_log("BLE NOTIF [%s] len=%u", sender ? sender : "", (unsigned)(message ? strlen(message) : 0));
    ble_vib_pulse_ms(60);
}

static char s_call_app[32] = "Phone";
static char s_call_caller[64] = "Unknown";
static volatile bool s_call_incoming = false;

void main_call_stop_vibration(void) {
    gpio_set_level(VIBRATOR_PIN, 0);
}

static void on_ble_call_ex(const char *app, const char *caller, bool incoming) {
    if (incoming) {
        snprintf(s_call_app, sizeof(s_call_app), "%s", (app && app[0]) ? app : "Phone");
        snprintf(s_call_caller, sizeof(s_call_caller), "%s", (caller && caller[0]) ? caller : "Unknown");
    }
    s_call_incoming = incoming;
    diag_ram_log("BLE CALL [%s|%s] inc=%d", s_call_app, s_call_caller, incoming ? 1 : 0);
    if (s_evt_task_handle) {
        xTaskNotify(s_evt_task_handle, NOTIFY_CALL_EVT, eSetBits);
    }
}

static void on_ble_call(const char *caller, bool incoming) {
    on_ble_call_ex("Phone", caller, incoming);
}

static void on_ble_find_watch(bool ring) {
    diag_ram_log("BLE FIND_WATCH=%d", ring ? 1 : 0);
    gpio_set_level(VIBRATOR_PIN, ring ? 1 : 0);
}

static void on_ble_media(const char *title, const char *artist, bool playing) {
    dm_set_music_ex(title, artist, playing, 0, 0);
    ui_request_music_refresh();
    if (s_aod_active && pwr_state_get() == PWR_STATE_OFF && s_evt_task_handle) {
        xTaskNotify(s_evt_task_handle, NOTIFY_AOD_MEDIA_UPD, eSetBits);
    }
    diag_ram_log("BLE MEDIA [%s - %s] play=%d", title ? title : "", artist ? artist : "", playing ? 1 : 0);
}

static void on_ble_media_ex(const char *title, const char *artist, bool playing, uint32_t pos_s, uint32_t dur_s) {
    dm_set_music_ex(title, artist, playing, pos_s, dur_s);
    ui_request_music_refresh();
    if (s_aod_active && pwr_state_get() == PWR_STATE_OFF && s_evt_task_handle) {
        xTaskNotify(s_evt_task_handle, NOTIFY_AOD_MEDIA_UPD, eSetBits);
    }
    diag_ram_log("BLE MEDIA [%s] play=%d %lu/%lus", title ? title : "", playing ? 1 : 0,
                 (unsigned long)pos_s, (unsigned long)dur_s);
}

static void on_ble_art_line(const char *line) {
    ui_music_on_art_line(line);
}

static void on_ble_media_list(uint8_t total, uint8_t idx, const char *video_id, const char *title, const char *artist) {
    ui_music_on_media_list(total, idx, video_id, title, artist);
}

static void on_ble_media_list_ex(uint32_t gen, uint8_t total, uint8_t idx, const char *video_id, const char *title, const char *artist) {
    ui_music_on_media_list_ex(gen, total, idx, video_id, title, artist);
}

static void on_ble_media_page(uint32_t gen, bool has_prev, bool has_more, uint8_t count) {
    ui_music_on_media_page(gen, has_prev, has_more, count);
}

static void on_ble_playlist_list(uint8_t total, uint8_t idx, const char *playlist_id, const char *title, const char *track_count) {
    ui_music_on_playlist_list(total, idx, playlist_id, title, track_count);
}

static void on_ble_cam_state(const char *state_str) {
    ui_camera_on_ble_state(state_str);
}

static void on_ble_notif_v2(uint32_t id, const char *app, const char *title, const char *body, bool can_reply) {
    char tbuf[8] = "--";
    if (s_time_synced) {
        snprintf(tbuf, sizeof(tbuf), "%02u:%02u", current_hour, current_min);
    }
    uint32_t nid = dm_notif_push_ex(id, app ? app : "Notice", title ? title : "--", body ? body : "", tbuf, can_reply);
    ui_request_refresh_live();
    diag_ram_log("BLE NTF id=%lu len=%u reply=%d", (unsigned long)nid,
                 (unsigned)(body ? strlen(body) : 0), can_reply ? 1 : 0);
    ble_vib_pulse_ms(60);
}

static void on_ble_notif_remove(uint32_t id) {
    if (dm_notif_remove_by_id(id)) {
        ui_request_refresh_live();
    }
}

static void on_ble_reply_result(uint32_t id, bool ok) {
    diag_ram_log("BLE REPLY_RES id=%lu ok=%d", (unsigned long)id, ok ? 1 : 0);
    if (ui_lvgl_lock()) {
        ui_reply_on_ble_result(id, ok);
        ui_lvgl_unlock();
    }
}

static void on_ble_vol(uint8_t vol_pct) {
    s_phone_vol_pct = vol_pct;
    ui_show_volume_hud(s_phone_vol_pct);
    diag_ram_log("BLE VOL=%u%%", (unsigned)vol_pct);
}

static void on_ble_weather(int16_t temp_c) {
    dm_set_weather(temp_c, true);
    ui_request_refresh_live();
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

static volatile bool s_armed_rtw_gpio = false;
static volatile bool s_armed_touch_gpio = false;

#if CONFIG_PM_LIGHT_SLEEP_CALLBACKS
static esp_err_t IRAM_ATTR pm_light_sleep_exit_cb(int64_t sleep_time_us, void *arg) {
    (void)arg;
    uint32_t causes = esp_sleep_get_wakeup_causes();
    if (pwr_state_get() == PWR_STATE_OFF) {
        pwr_ls_record_exit(sleep_time_us, causes);
        if (causes & BIT(ESP_SLEEP_WAKEUP_GPIO)) {
            uint32_t m = 0;
            if (gpio_get_level(BTN_5_PIN) == 0)  m |= (1U << BTN_5_PIN);
            if (gpio_get_level(BTN_7_PIN) == 0)  m |= (1U << BTN_7_PIN);
            if (gpio_get_level(BTN_16_PIN) == 0) m |= (1U << BTN_16_PIN);
            BaseType_t hpw = pdFALSE;
            if (m != 0) {
                s_isr_btn_mask |= m;
                if (s_evt_task_handle) {
                    xTaskNotifyFromISR(s_evt_task_handle, NOTIFY_BTN_ISR, eSetBits, &hpw);
                }
            } else if (s_armed_touch_gpio && gpio_get_level(TOUCH_INT_PIN) == 0) {
                gpio_ll_intr_disable(&GPIO, TOUCH_INT_PIN);
                if (s_evt_task_handle) {
                    xTaskNotifyFromISR(s_evt_task_handle, NOTIFY_TOUCH_WAKE_ISR, eSetBits, &hpw);
                }
            } else if (s_armed_rtw_gpio && gpio_get_level(GYRO_INT_PIN) == 1) {
                gpio_ll_intr_disable(&GPIO, GYRO_INT_PIN);
                if (s_evt_task_handle) {
                    xTaskNotifyFromISR(s_evt_task_handle, NOTIFY_GYRO_ISR, eSetBits, &hpw);
                }
            }
            (void)hpw; // Never yield from PM critical-section exit callback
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

static void IRAM_ATTR gyro_gpio_isr_handler(void *arg) {
    (void)arg;
    gpio_ll_intr_disable(&GPIO, GYRO_INT_PIN);
    BaseType_t hpw = pdFALSE;
    if (s_evt_task_handle) {
        xTaskNotifyFromISR(s_evt_task_handle, NOTIFY_GYRO_ISR, eSetBits, &hpw);
    }
    if (hpw) portYIELD_FROM_ISR();
}

static void IRAM_ATTR touch_wake_gpio_isr_handler(void *arg) {
    (void)arg;
    gpio_ll_intr_disable(&GPIO, TOUCH_INT_PIN);
    BaseType_t hpw = pdFALSE;
    if (s_evt_task_handle) {
        xTaskNotifyFromISR(s_evt_task_handle, NOTIFY_TOUCH_WAKE_ISR, eSetBits, &hpw);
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

static void btn_reboot_combo_cb(void *arg) {
    (void)arg;
    if (s_evt_task_handle) xTaskNotify(s_evt_task_handle, NOTIFY_BTN_REBOOT_COMBO, eSetBits);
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

static void aod_min_cb(void *arg) {
    (void)arg;
    if (s_evt_task_handle) xTaskNotify(s_evt_task_handle, NOTIFY_AOD_MIN_TICK, eSetBits);
}

static void single_tap_cb(void *arg) {
    (void)arg;
    if (s_evt_task_handle) xTaskNotify(s_evt_task_handle, NOTIFY_SINGLE_TAP_EXP, eSetBits);
}

static void aod_peek_end_cb(void *arg) {
    (void)arg;
    if (s_evt_task_handle) xTaskNotify(s_evt_task_handle, NOTIFY_AOD_PEEK_END, eSetBits);
}

static void temp_aod_end_cb(void *arg) {
    (void)arg;
    if (s_evt_task_handle) xTaskNotify(s_evt_task_handle, NOTIFY_TEMP_AOD_END, eSetBits);
}

static void rtw_poll_cb(void *arg) {
    (void)arg;
    s_rtw_timer_fires++;
    if (s_evt_task_handle) xTaskNotify(s_evt_task_handle, NOTIFY_RTW_POLL, eSetBits);
}

static uint8_t aod_pct_to_hw(uint8_t pct) {
    if (pct < 15) pct = 15;
    if (pct > 45) pct = 45;
    return (uint8_t)(15 + (pct * 240) / 100);
}

static uint8_t aod_current_hw_bright(void) {
    if (s_temp_aod_active || s_aod_peeking) {
        return pwr_get_active_brightness();
    }
    return aod_pct_to_hw(dm_get_aod_brightness_pct());
}

static void wait_for_touch_release(void) {
    int quiet = 0;
    uint16_t rx = 0, ry = 0;
    for (int w = 0; w < 60; w++) {
        bool down = touch_cst9217_poll_once(&rx, &ry);
        if (!down && gpio_get_level(TOUCH_INT_PIN) == 1) {
            if (++quiet >= 4) break; // 40ms of confirmed finger-off
        } else {
            quiet = 0;
        }
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}

static void aod_arm_next_minute_timer(void) {
    if (!s_aod_min_timer) return;
    struct timeval tv;
    gettimeofday(&tv, NULL);
    struct tm ti;
    gmtime_r(&tv.tv_sec, &ti);
    uint32_t wait_s = (ti.tm_sec < 60) ? (uint32_t)(60 - ti.tm_sec) : 60U;
    if (wait_s == 0) wait_s = 60U;
    esp_timer_stop(s_aod_min_timer);
    esp_timer_start_once(s_aod_min_timer, (uint64_t)wait_s * 1000000ULL);
}

static void aod_get_clock_snapshot(uint8_t *h, uint8_t *m, uint8_t *soc) {
    if (s_time_synced) {
        struct timeval tv;
        gettimeofday(&tv, NULL);
        struct tm ti;
        gmtime_r(&tv.tv_sec, &ti);
        current_hour = (uint8_t)ti.tm_hour;
        current_min  = (uint8_t)ti.tm_min;
        current_sec  = (uint8_t)ti.tm_sec;
        *h = current_hour;
        *m = current_min;
    } else {
        *h = 0;
        *m = 0;
    }
    int s = (int)(s_last_soc + 0.5f);
    if (s < 0) s = 0;
    if (s > 100) s = 100;
    *soc = (uint8_t)s;
}

static void arm_button_light_sleep_wakeup(void) {
    const gpio_num_t pins[3] = {BTN_5_PIN, BTN_7_PIN, BTN_16_PIN};
    // Wait up to 1s for any active button press/bounce to release
    int btn_quiet = 0;
    for (int w = 0; w < 100; w++) {
        if (gpio_get_level(BTN_5_PIN) == 1 &&
            gpio_get_level(BTN_7_PIN) == 1 &&
            gpio_get_level(BTN_16_PIN) == 1) {
            if (++btn_quiet >= 4) break; // 40ms clean release
        } else {
            btn_quiet = 0;
        }
        vTaskDelay(pdMS_TO_TICKS(10));
    }
    for (int i = 0; i < 3; i++) {
        gpio_intr_disable(pins[i]);
        gpio_sleep_sel_dis(pins[i]);
        gpio_pullup_en(pins[i]);
        gpio_pulldown_dis(pins[i]);
        if (gpio_get_level(pins[i]) == 1) {
            gpio_wakeup_enable(pins[i], GPIO_INTR_LOW_LEVEL);
            gpio_intr_enable(pins[i]);
        }
    }
    s_armed_rtw_gpio = false;
    gpio_intr_disable(GYRO_INT_PIN);
    gpio_wakeup_disable(GYRO_INT_PIN);
    const char *rtw_why = "ok";
    rtw_eff_mode_t rtw_eff = rtw_resolve_effective_mode(&rtw_why);
    if (rtw_eff == RTW_EFF_HW_INT && s_rtw_pin_verified && lsm6dso_is_healthy()) {
        lsm6dso_set_tilt_wake_enabled(true);
        lsm6dso_clear_wake_int_retry(3);
        gpio_sleep_sel_dis(GYRO_INT_PIN);
        if (gpio_get_level(GYRO_INT_PIN) == 0) {
            gpio_wakeup_enable(GYRO_INT_PIN, GPIO_INTR_HIGH_LEVEL);
            gpio_intr_enable(GYRO_INT_PIN);
            s_armed_rtw_gpio = true;
        }
    } else if (lsm6dso_is_healthy()) {
        lsm6dso_set_tilt_wake_enabled(false);
    }
    gpio_intr_disable(TOUCH_INT_PIN);
    gpio_wakeup_disable(TOUCH_INT_PIN);
    if (dm_get_double_tap_wake_en() || s_aod_active) {
        gpio_sleep_sel_dis(TOUCH_INT_PIN);
        for (int w = 0; w < 30 && gpio_get_level(TOUCH_INT_PIN) == 0; w++) {
            vTaskDelay(pdMS_TO_TICKS(10));
        }
        if (gpio_get_level(TOUCH_INT_PIN) == 1) {
            gpio_wakeup_enable(TOUCH_INT_PIN, GPIO_INTR_LOW_LEVEL);
        }
        s_armed_touch_gpio = true;
        gpio_set_intr_type(TOUCH_INT_PIN, GPIO_INTR_NEGEDGE);
        gpio_intr_enable(TOUCH_INT_PIN);
    } else {
        s_armed_touch_gpio = false;
    }
    esp_sleep_enable_gpio_wakeup();
}

static void disarm_button_light_sleep_wakeup(void) {
    esp_sleep_disable_wakeup_source(ESP_SLEEP_WAKEUP_GPIO);
    const gpio_num_t pins[3] = {BTN_5_PIN, BTN_7_PIN, BTN_16_PIN};
    for (int i = 0; i < 3; i++) {
        gpio_wakeup_disable(pins[i]);
        gpio_set_intr_type(pins[i], GPIO_INTR_ANYEDGE);
        gpio_intr_enable(pins[i]);
    }
    s_armed_rtw_gpio = false;
    s_armed_touch_gpio = false;
    gpio_wakeup_disable(GYRO_INT_PIN);
    gpio_set_intr_type(GYRO_INT_PIN, GPIO_INTR_POSEDGE);
    gpio_intr_enable(GYRO_INT_PIN);
    gpio_wakeup_disable(TOUCH_INT_PIN);
    gpio_intr_disable(TOUCH_INT_PIN);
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
        s_last_soc_valid = true;
        s_last_batt_ts_us = esp_timer_get_time();
        s_batt_model_seq++;
        // 80% / 76% charge cutoff hysteresis on CHRG_EN_PIN (GPIO 42) — valid gauge readings only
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
        bool charging = power_is_charging_eval(true, NULL);
        dm_set_battery((uint16_t)(v * 1000.0f), soc, charging);
        dm_set_ble_connected(ble_manager_is_connected());
        ui_update_battery(v, soc, charging);

        uint32_t prev_steps = s_cur_steps;
        sync_hw_steps_to_dm();
        if (s_cur_steps != prev_steps || log_to_ram) {
            ui_update_health(s_cur_steps, dm_get_hr_bpm(), dm_get_spo2_pct(), 0);
        }
        if (ble_manager_is_connected() && pwr_state_get() != PWR_STATE_OFF) {
            ble_manager_send_telemetry(dm_get_hr_bpm(), dm_get_spo2_pct(), s_cur_steps, soc);
        } else {
            ble_manager_update_telemetry(dm_get_hr_bpm(), dm_get_spo2_pct(), s_cur_steps, soc);
        }

        if (log_to_ram) {
            diag_ram_log("BATT: V=%.3fV (%dmV) SOC=%.2f%% chrg=%d cutoff=%d steps=%lu",
                         v, (int)(v * 1000.0f), soc, charging ? 1 : 0,
                         s_chrg_cutoff_active ? 1 : 0, (unsigned long)s_cur_steps);
        }
    } else if (log_to_ram) {
        diag_ram_log("BATT: INVALID (gauge read failed; keeping last_valid=%d)", s_last_soc_valid ? 1 : 0);
    }
}

// --- Power State Transition Hooks (Single Owner: pwr_manager) ---
static void pwr_on_enter_dim(uint8_t dim_b) {
    display_set_brightness_immediate(dim_b);
}

static void pwr_on_exit_dim(uint8_t active_b) {
    display_set_brightness_immediate(active_b);
}

static bool pwr_on_enter_off(void) {
    s_last_off_ms = esp_timer_get_time() / 1000;
    s_last_tap_wake_ms = 0;
    s_last_tap_rel_ms = 0;
    s_aod_raise_temp = false;
    s_aod_boost_by_rtw = false;
    s_rtw_armed = false;
    s_rtw_motion_ts_ms = 0;
    s_rtw_dwell_start_ms = 0;
    s_rtw_wrist_down_cnt = 0;
    if (s_single_tap_timer) esp_timer_stop(s_single_tap_timer);
    if (s_rtw_poll_timer) esp_timer_stop(s_rtw_poll_timer);
    diag_rtc_trace(10);
    if (s_ui_sec_timer) esp_timer_stop(s_ui_sec_timer);
    diag_rtc_trace(11);

    uint8_t aod_mode = dm_get_aod_mode();
    if (aod_mode != DM_AOD_OFF && s_last_soc_valid && s_last_soc >= 15.0f) {
        s_aod_active = true;
        s_temp_aod_active = false;
        s_aod_peeking = false;
        s_aod_elapsed_min = 0;
        s_aod_still_min = 0;
        lsm6dso_data_t imu;
        s_aod_has_prev_imu = lsm6dso_read(&imu);
        if (s_aod_has_prev_imu) {
            s_aod_prev_ax = imu.accel_x_g;
            s_aod_prev_ay = imu.accel_y_g;
            s_aod_prev_az = imu.accel_z_g;
        }
        uint8_t h = 0, m = 0, soc = 0;
        aod_get_clock_snapshot(&h, &m, &soc);
        uint8_t aod_hw = aod_pct_to_hw(dm_get_aod_brightness_pct());
        if (!ui_aod_enter_and_render(h, m, s_date_buf, soc, aod_hw)) goto cancel_off;
        diag_rtc_trace(12);
        touch_cst9217_sleep_ex(true);
        diag_rtc_trace(13);
        ble_manager_set_screen_state(false);
        arm_button_light_sleep_wakeup();
        aod_arm_next_minute_timer();
        diag_ram_log("AOD -> ENTER mode=%u bri=%u%% soc=%u%%",
                     (unsigned)aod_mode, (unsigned)dm_get_aod_brightness_pct(), (unsigned)soc);
    } else {
        s_aod_active = false;
        s_temp_aod_active = false;
        s_aod_peeking = false;
        if (!ui_panel_sleep()) goto cancel_off;
        diag_rtc_trace(12);
        touch_cst9217_sleep_ex(dm_get_double_tap_wake_en());
        diag_rtc_trace(13);
        ble_manager_set_screen_state(false);
        arm_button_light_sleep_wakeup();
    }
    diag_rtc_trace(14);
    const char *rtw_why = "ok";
    rtw_eff_mode_t rtw_eff = rtw_resolve_effective_mode(&rtw_why);
    s_rtw_eff_mode = rtw_eff;
    s_rtw_mode_reason = rtw_why;
    s_rtw_stopped_on_err = false;
    s_rtw_err_streak = 0;
    if (rtw_eff == RTW_EFF_ORIG_GYRO_80MS) {
        (void)lsm6dso_set_gyro_enabled(true);
        if (s_rtw_poll_timer) {
            esp_timer_start_periodic(s_rtw_poll_timer, (uint64_t)RTW_POLL_MS * 1000ULL);
        }
    } else if (rtw_eff == RTW_EFF_ACCEL_250MS) {
        (void)lsm6dso_set_gyro_enabled(false);
        if (s_rtw_poll_timer) {
            esp_timer_start_periodic(s_rtw_poll_timer, (uint64_t)RTW_ACCEL_POLL_MS * 1000ULL);
        }
    } else {
        (void)lsm6dso_set_gyro_enabled(false);
    }
    bool usb_hold = diag_usb_has_active_host();
    pwr_update_usb_lock(usb_hold, diag_usb_is_forced_off());
    if (diag_usb_is_forced_off() || (!usb_hold && pwr_is_light_sleep_allowed())) {
        diag_cli_suspend();
    }
    pwr_ls_begin_off();
    diag_rtc_trace(15);
    return true;

cancel_off:
    s_aod_active = false;
    // Don't release active locks or arm wake sources on a failed handoff.
    disarm_button_light_sleep_wakeup();
    (void)ui_panel_wake(pwr_get_active_brightness(), false);
    if (s_ui_sec_timer) esp_timer_start_periodic(s_ui_sec_timer, 1000000ULL);
    return false;
}

static void aod_transition_to_panel_off(const char *why) {
    if (!ui_panel_sleep()) {
        pwr_state_request_on("aod_fault");
        return;
    }
    if (s_aod_min_timer) esp_timer_stop(s_aod_min_timer);
    if (s_single_tap_timer) esp_timer_stop(s_single_tap_timer);
    if (s_aod_peek_timer) esp_timer_stop(s_aod_peek_timer);
    if (s_temp_aod_timer) esp_timer_stop(s_temp_aod_timer);
    s_aod_active = false;
    s_temp_aod_active = false;
    s_aod_peeking = false;
    s_aod_raise_temp = false;
    s_aod_boost_by_rtw = false;
    s_rtw_wrist_down_cnt = 0;
    touch_cst9217_sleep_ex(dm_get_double_tap_wake_en());
    arm_button_light_sleep_wakeup();
    diag_ram_log("AOD -> OFF (%s)", why ? why : "?");
}

// Only the display worker may pulse the shared reset at run time.
void main_panel_reset(bool vibrate) {
    if (vibrate) gpio_set_level(VIBRATOR_PIN, 1);
    touch_cst9217_wake_rst_begin();
    if (vibrate) gpio_set_level(VIBRATOR_PIN, 0);
    touch_cst9217_wake_rst_finish();
}

static bool pwr_on_exit_off(const char *reason, uint8_t target_b) {
    pwr_ls_freeze_off();
    s_last_wake_ms = esp_timer_get_time() / 1000;
    diag_rtc_trace(20);
    if (s_aod_min_timer) esp_timer_stop(s_aod_min_timer);
    if (s_single_tap_timer) esp_timer_stop(s_single_tap_timer);
    if (s_aod_peek_timer) esp_timer_stop(s_aod_peek_timer);
    if (s_temp_aod_timer) esp_timer_stop(s_temp_aod_timer);
    if (s_rtw_poll_timer) esp_timer_stop(s_rtw_poll_timer);
    lsm6dso_set_gyro_enabled(false);
    bool was_aod = s_aod_active;
    s_aod_active = false;
    s_temp_aod_active = false;
    s_aod_peeking = false;
    s_aod_raise_temp = false;
    s_aod_boost_by_rtw = false;
    uint32_t causes = esp_sleep_get_wakeup_causes();
    diag_record_wakeup_causes(causes);
    diag_ram_log("WAKE_LVL b5=%d b7=%d b16=%d aod=%d",
                 gpio_get_level(BTN_5_PIN), gpio_get_level(BTN_7_PIN), gpio_get_level(BTN_16_PIN),
                 was_aod ? 1 : 0);
    disarm_button_light_sleep_wakeup();
    diag_rtc_trace(21);
    if (!ui_panel_wake(target_b, !was_aod) && !ui_panel_wake(target_b, true)) {
        diag_rtc_trace(26);
        arm_button_light_sleep_wakeup();
        pwr_ls_begin_off();
        return false;
    }
    diag_rtc_trace(23);
    touch_cst9217_resume_task();
    ble_manager_set_screen_state(true);
    diag_rtc_trace(24);
    diag_ram_log("DISP_WAKE b=%u", (unsigned)target_b);
    refresh_rtc_clock_to_ui();
    read_battery_once(false);
    if (s_ui_sec_timer) {
        esp_timer_start_periodic(s_ui_sec_timer, 1000000ULL);
    }
    diag_ram_log("WAKE reason=%s causes=0x%08lX", reason ? reason : "?", (unsigned long)causes);
    s_last_wake_ms = esp_timer_get_time() / 1000;
    diag_rtc_trace(25);
    return true;
}

// --- Idle Peripherals Shutdown (v2 butir 1.8) ---
static void shutdown_idle_peripherals(void) {
    gpio_config_t chrg_en_cfg = {
        .pin_bit_mask = (1ULL << CHRG_EN_PIN),
        .mode = GPIO_MODE_INPUT_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    gpio_config(&chrg_en_cfg);
    gpio_config_t out_cfg = {
        .pin_bit_mask = (1ULL << SDAMP_PIN) | (1ULL << VIBRATOR_PIN),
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
        // Requests to the power task are queued, never awaited under this gate.
        // The display task does not take it.
        pwr_transition_begin();

        if (bits & NOTIFY_BTN_ISR) {
            uint32_t mask = s_isr_btn_mask;
            s_isr_btn_mask = 0;
            power_state_t st = pwr_state_get();
            diag_ram_log("BTN_ISR mask=0x%lX state=%s", (unsigned long)mask, pwr_state_str(st));
            if (st == PWR_STATE_OFF) {
                s_last_wake_ms = esp_timer_get_time() / 1000;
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

            if (b5 == 0 && b16 == 0) {
                if (s_btn_reboot_timer && !esp_timer_is_active(s_btn_reboot_timer)) {
                    esp_timer_start_once(s_btn_reboot_timer, 3000000ULL); // 3s emergency reboot combo
                }
            } else if (s_btn_reboot_timer) {
                esp_timer_stop(s_btn_reboot_timer);
            }

            if (st == PWR_STATE_OFF) {
                if (b7 == 0 || b5 == 0 || b16 == 0) {
                    s_last_wake_ms = esp_timer_get_time() / 1000;
                    pwr_state_request_on("btn");
                    btn7_long_fired = (b7 == 0); // Prevent immediate sleep on wake release
                }
            } else {
                pwr_state_notify_activity();

                if (b5 == 0 && last_b5 == 1) {
                    s_phone_vol_pct = (s_phone_vol_pct <= 93) ? (s_phone_vol_pct + 7) : 100;
                    diag_ram_log("BTN5 -> VOL_UP (%u%%)", (unsigned)s_phone_vol_pct);
                    if (usb_serial_jtag_is_connected()) printf("[BTN] BTN_5 (GPIO5) -> VOL_UP %u%%\n", (unsigned)s_phone_vol_pct);
                    ble_manager_send_cmd("CMD|VOL_UP");
                    ui_show_volume_hud(s_phone_vol_pct);
                }
                if (b16 == 0 && last_b16 == 1) {
                    s_phone_vol_pct = (s_phone_vol_pct >= 7) ? (s_phone_vol_pct - 7) : 0;
                    diag_ram_log("BTN16 -> VOL_DOWN (%u%%)", (unsigned)s_phone_vol_pct);
                    if (usb_serial_jtag_is_connected()) printf("[BTN] BTN_16 (GPIO16) -> VOL_DOWN %u%%\n", (unsigned)s_phone_vol_pct);
                    ble_manager_send_cmd("CMD|VOL_DOWN");
                    ui_show_volume_hud(s_phone_vol_pct);
                }

                if (b7 == 0 && last_b7 == 1) {
                    btn7_long_fired = false;
                    if (s_btn7_long_timer) {
                        esp_timer_stop(s_btn7_long_timer);
                        esp_timer_start_once(s_btn7_long_timer, 2500000ULL); // 2.5s hold
                    }
                } else if (b7 == 1 && last_b7 == 0) {
                    if (s_btn7_long_timer) esp_timer_stop(s_btn7_long_timer);
                    int64_t since_wake = (esp_timer_get_time() / 1000) - s_last_wake_ms;
                    if (!btn7_long_fired && since_wake > 800) {
                        if (ui_camera_is_active()) {
                            diag_ram_log("BTN7 -> CAM_SHUTTER");
                            ui_camera_trigger_shutter();
                        } else if (!ui_is_on_home()) {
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
            } else if (!off_requested && b5 && b7 && b16) {
                arm_button_light_sleep_wakeup();
            }
        }

        if (bits & NOTIFY_BTN7_LONG) {
            if (gpio_get_level(BTN_7_PIN) == 0 && pwr_state_get() != PWR_STATE_OFF) {
                btn7_long_fired = true;
                ui_open_power_confirm();
            }
        }

        if (bits & NOTIFY_BTN_REBOOT_COMBO) {
            if (gpio_get_level(BTN_5_PIN) == 0 && gpio_get_level(BTN_16_PIN) == 0) {
                diag_rtc_trace(250);
                esp_restart();
            }
        }

        if (bits & NOTIFY_CHRG_ISR) {
            float crate = 0.0f;
            bool charging = power_is_charging_eval(false, &crate);
            pwr_update_usb_lock(diag_usb_has_active_host(), diag_usb_is_forced_off());
            if (charging && s_chrg_60s_timer) {
                esp_timer_start_periodic(s_chrg_60s_timer, 60000000ULL);
            } else if (!charging && s_chrg_60s_timer) {
                esp_timer_stop(s_chrg_60s_timer);
            }
            if (s_last_soc_valid) {
                dm_set_battery((uint16_t)(s_last_volt * 1000.0f), s_last_soc, charging);
            }
            diag_ram_log("CHRG_ISR chg=%d stat=%d crate=%.2f", charging ? 1 : 0,
                         gpio_get_level(CHRG_STAT_PIN), crate);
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
            pwr_update_usb_lock(diag_usb_has_active_host(), diag_usb_is_forced_off());
            read_battery_once(false);
        }

        if (bits & NOTIFY_BATT_30M_LOG) {
            pwr_update_usb_lock(diag_usb_has_active_host(), diag_usb_is_forced_off());
            read_battery_once(true);
            save_rtc_nvs();
        }

        if (bits & NOTIFY_GYRO_ISR) {
            s_rtw_isr_count++;
            bool wu = lsm6dso_clear_tilt_int();
            if (pwr_state_get() != PWR_STATE_OFF) {
                s_rtw_reject_count++;
                s_rtw_last_reject = "not_off";
                gpio_intr_enable(GYRO_INT_PIN);
            } else if (s_rtw_eff_mode != RTW_EFF_HW_INT || !s_rtw_pin_verified) {
                s_rtw_reject_count++;
                s_rtw_last_reject = "int_disabled";
            } else if (!dm_get_raise_to_wake_en()) {
                s_rtw_reject_count++;
                s_rtw_last_reject = "rtw_disabled";
                gpio_intr_enable(GYRO_INT_PIN);
            } else if (!wu) {
                s_rtw_reject_count++;
                s_rtw_last_reject = "no_wu_flag";
                diag_ram_log("RTW rej: no_wu_flag");
                gpio_intr_enable(GYRO_INT_PIN);
            } else {
                int64_t since_off = (esp_timer_get_time() / 1000) - s_last_off_ms;
                if (since_off > 1200) {
                    vTaskDelay(pdMS_TO_TICKS(90));
                    lsm6dso_data_t d = {0};
                    bool read_ok = lsm6dso_read(&d);
                    s_rtw_last_az_g = read_ok ? d.accel_z_g : 0.0f;
                    // Chip faces the wrist (flipped 180 deg): screen facing user -> accel_z_g is negative
                    bool face_up = read_ok &&
                                   (d.accel_z_g <= -0.35f) &&
                                   (fabsf(d.accel_x_g) <= 0.85f) &&
                                   (fabsf(d.accel_y_g) <= 0.85f);
                    if (face_up) {
                        s_rtw_wake_count++;
                        diag_ram_log("RTW -> ON (x=%.2f y=%.2f z=%.2f)", d.accel_x_g, d.accel_y_g, d.accel_z_g);
                        pwr_state_request_on("rtw");
                    } else {
                        s_rtw_reject_count++;
                        s_rtw_last_reject = "angle";
                        diag_ram_log("RTW rej angle (x=%.2f y=%.2f z=%.2f)", d.accel_x_g, d.accel_y_g, d.accel_z_g);
                        lsm6dso_clear_wake_int_retry(3);
                        gpio_intr_enable(GYRO_INT_PIN);
                    }
                } else {
                    s_rtw_reject_count++;
                    s_rtw_last_reject = "cooldown";
                    diag_ram_log("RTW rej cooldown (%lldms)", (long long)since_off);
                    gpio_intr_enable(GYRO_INT_PIN);
                }
            }
        }

        if (bits & NOTIFY_TOUCH_WAKE_ISR) {
            if (pwr_state_get() == PWR_STATE_OFF && s_aod_active) {
                uint16_t tx = 0, ty = 0;
                bool touched = touch_cst9217_poll_once(&tx, &ty);
                aod_media_action_t act = touched ? ui_aod_hit_test(tx, ty) : AOD_HIT_NONE;
                if (act != AOD_HIT_NONE) {
                    if (s_single_tap_timer) esp_timer_stop(s_single_tap_timer);
                    s_last_tap_wake_ms = 0;
                    if (act == AOD_HIT_PREV) {
                        diag_ram_log("AOD PREV (%u,%u)", (unsigned)tx, (unsigned)ty);
                        ble_manager_send_cmd("MEDIA|PREV");
                    } else if (act == AOD_HIT_PLAY_PAUSE) {
                        diag_ram_log("AOD PLAY_PAUSE (%u,%u)", (unsigned)tx, (unsigned)ty);
                        ble_manager_send_cmd("MEDIA|PLAY_PAUSE");
                    } else if (act == AOD_HIT_NEXT) {
                        diag_ram_log("AOD NEXT (%u,%u)", (unsigned)tx, (unsigned)ty);
                        ble_manager_send_cmd("MEDIA|NEXT");
                    }
                    wait_for_touch_release();
                    arm_button_light_sleep_wakeup();
                } else if (s_temp_aod_active && s_aod_raise_temp) {
                    // Case 1: Single tap while in STATE_AOD_TEMP_RAISE -> immediate Home
                    if (s_single_tap_timer) esp_timer_stop(s_single_tap_timer);
                    s_last_tap_wake_ms = 0;
                    diag_ram_log("RTW TEMP_AOD 1-TAP -> HOME");
                    pwr_state_request_on("rtw_tap");
                } else {
                    int64_t now_ms = esp_timer_get_time() / 1000;
                    int64_t dt = now_ms - s_last_tap_wake_ms;
                    int64_t since_rel = now_ms - s_last_tap_rel_ms;
                    if (s_last_tap_wake_ms > 0 && dt >= 80 && dt <= 550 && since_rel >= 60) {
                        if (s_single_tap_timer) esp_timer_stop(s_single_tap_timer);
                        s_last_tap_wake_ms = 0;
                        diag_ram_log("AOD DTAP -> WAKE (dt=%lldms)", (long long)dt);
                        pwr_state_request_on("aod_dtap");
                    } else {
                        s_last_tap_wake_ms = now_ms;
                        if (s_single_tap_timer) {
                            esp_timer_stop(s_single_tap_timer);
                            esp_timer_start_once(s_single_tap_timer, 500000ULL);
                        }
                        wait_for_touch_release();
                        s_last_tap_rel_ms = esp_timer_get_time() / 1000;
                        arm_button_light_sleep_wakeup();
                    }
                }
            } else if (pwr_state_get() == PWR_STATE_OFF && dm_get_double_tap_wake_en()) {
                int64_t now_ms = esp_timer_get_time() / 1000;
                int64_t dt = now_ms - s_last_tap_wake_ms;
                int64_t since_rel = now_ms - s_last_tap_rel_ms;
                if (s_last_tap_wake_ms > 0 && dt >= 80 && dt <= 550 && since_rel >= 60) {
                    if (s_single_tap_timer) esp_timer_stop(s_single_tap_timer);
                    s_last_tap_wake_ms = 0;
                    diag_ram_log("DTAP -> ON (dt=%lldms)", (long long)dt);
                    pwr_state_request_on("dtap");
                } else {
                    s_last_tap_wake_ms = now_ms;
                    if (s_single_tap_timer) {
                        esp_timer_stop(s_single_tap_timer);
                        esp_timer_start_once(s_single_tap_timer, 500000ULL);
                    }
                    wait_for_touch_release();
                    s_last_tap_rel_ms = esp_timer_get_time() / 1000;
                    arm_button_light_sleep_wakeup();
                }
            } else {
                gpio_intr_disable(TOUCH_INT_PIN);
            }
        }

        if (bits & NOTIFY_SINGLE_TAP_EXP) {
            s_last_tap_wake_ms = 0;
            if (pwr_state_get() == PWR_STATE_OFF) {
                if (s_aod_active && !s_temp_aod_active) {
                    // Single-tap brightness peek in AOD (6 seconds at user active brightness)
                    s_aod_peeking = true;
                    uint8_t h = 0, m = 0, s_pct = 0;
                    aod_get_clock_snapshot(&h, &m, &s_pct);
                    if (!ui_aod_render_tick(h, m, s_date_buf, s_pct, false, pwr_get_active_brightness()))
                        pwr_state_request_on("aod_fault");
                    if (s_aod_peek_timer) {
                        esp_timer_stop(s_aod_peek_timer);
                        esp_timer_start_once(s_aod_peek_timer, 6000000ULL);
                    }
                    diag_ram_log("AOD PEEK 6s (bri=%u)", (unsigned)pwr_get_active_brightness());
                } else if (!s_aod_active && !s_temp_aod_active && dm_get_aod_mode() == DM_AOD_OFF) {
                    // AOD OFF: Single tap -> 15s Temp AOD Peek
                    s_temp_aod_active = true;
                    s_aod_active = true;
                    s_aod_peeking = false;
                    uint8_t h = 0, m = 0, s_pct = 0;
                    aod_get_clock_snapshot(&h, &m, &s_pct);
                    uint8_t peek_hw = pwr_get_active_brightness();
                    if (!ui_aod_enter_and_render(h, m, s_date_buf, s_pct, peek_hw)) {
                        s_aod_active = s_temp_aod_active = false;
                        pwr_state_request_on("aod_fault");
                        goto finish_power_events;
                    }
                    arm_button_light_sleep_wakeup();
                    if (s_temp_aod_timer) {
                        esp_timer_stop(s_temp_aod_timer);
                        esp_timer_start_once(s_temp_aod_timer, 15000000ULL);
                    }
                    diag_ram_log("TEMP AOD 15s ON");
                }
            }
        }

        if (bits & NOTIFY_AOD_PEEK_END) {
            if (pwr_state_get() == PWR_STATE_OFF && s_aod_active && !s_temp_aod_active) {
                s_aod_peeking = false;
                s_aod_boost_by_rtw = false;
                uint8_t h = 0, m = 0, s_pct = 0;
                aod_get_clock_snapshot(&h, &m, &s_pct);
                uint8_t aod_hw = aod_pct_to_hw(dm_get_aod_brightness_pct());
                if (!ui_aod_render_tick(h, m, s_date_buf, s_pct, false, aod_hw))
                    pwr_state_request_on("aod_fault");
                diag_ram_log("AOD PEEK END -> DIM (%u%%)", (unsigned)dm_get_aod_brightness_pct());
            }
        }

        if (bits & NOTIFY_TEMP_AOD_END) {
            if (pwr_state_get() == PWR_STATE_OFF && s_temp_aod_active) {
                aod_transition_to_panel_off("temp_aod_timeout");
            }
        }

        if (bits & NOTIFY_RTW_POLL) {
            s_rtw_svc_calls++;
            rtw_eff_mode_t eff = s_rtw_eff_mode;
            if (pwr_state_get() == PWR_STATE_OFF &&
                (eff == RTW_EFF_ACCEL_250MS || eff == RTW_EFF_ORIG_GYRO_80MS) &&
                !s_rtw_stopped_on_err) {
                lsm6dso_data_t d;
                if (!lsm6dso_read(&d)) {
                    s_rtw_read_errors++;
                    if (++s_rtw_err_streak >= RTW_MAX_ERR_STREAK) {
                        s_rtw_stopped_on_err = true;
                        s_rtw_eff_mode = RTW_EFF_OFF;
                        s_rtw_mode_reason = "i2c_err_stop";
                        if (s_rtw_poll_timer) esp_timer_stop(s_rtw_poll_timer);
                        (void)lsm6dso_set_gyro_enabled(false);
                        diag_ram_log("RTW STOPPED after %u I2C read errors", (unsigned)s_rtw_err_streak);
                    }
                } else {
                    s_rtw_valid_reads++;
                    s_rtw_err_streak = 0;
                    int64_t now_ms = esp_timer_get_time() / 1000;
                    // Chip faces the wrist (flipped 180 deg): screen facing user -> accel_z_g is negative
                    float neg_z = -d.accel_z_g;
                    float tilt_x_deg = fabsf(atan2f(d.accel_x_g, neg_z) * (180.0f / 3.14159265f));
                    float tilt_y_deg = fabsf(atan2f(d.accel_y_g, neg_z) * (180.0f / 3.14159265f));
                    float pitch_deg  = fmaxf(tilt_x_deg, tilt_y_deg);
                    float roll_deg   = fminf(tilt_x_deg, tilt_y_deg);
                    float screen_tilt_deg = atan2f(sqrtf(d.accel_x_g * d.accel_x_g + d.accel_y_g * d.accel_y_g), neg_z) * (180.0f / 3.14159265f);
                    float gyro_twist_dps  = sqrtf(d.gyro_x_dps * d.gyro_x_dps + d.gyro_y_dps * d.gyro_y_dps);

                    bool in_view = (d.accel_z_g <= -0.35f) &&
                                   (pitch_deg >= RTW_PITCH_MIN_DEG && pitch_deg <= RTW_PITCH_MAX_DEG) &&
                                   (roll_deg <= RTW_ROLL_MAX_DEG);
                    bool wrist_down = (d.accel_z_g > -0.25f) || (screen_tilt_deg >= RTW_WRIST_DOWN_DEG);

                    bool in_rtw_temp  = (s_aod_active && s_temp_aod_active && s_aod_raise_temp);
                    bool in_rtw_boost = (s_aod_active && !s_temp_aod_active && s_aod_peeking && s_aod_boost_by_rtw);

                    if (in_rtw_temp || in_rtw_boost) {
                        if (wrist_down) {
                            if (++s_rtw_wrist_down_cnt >= 2) {
                                s_rtw_wrist_down_cnt = 0;
                                s_rtw_armed = true;
                                if (in_rtw_temp) {
                                    aod_transition_to_panel_off("rtw_wrist_down");
                                } else {
                                    if (s_aod_peek_timer) esp_timer_stop(s_aod_peek_timer);
                                    s_aod_peeking = false;
                                    s_aod_boost_by_rtw = false;
                                    uint8_t h = 0, m = 0, s_pct = 0;
                                    aod_get_clock_snapshot(&h, &m, &s_pct);
                                    uint8_t aod_hw = aod_pct_to_hw(dm_get_aod_brightness_pct());
                                    if (!ui_aod_render_tick(h, m, s_date_buf, s_pct, false, aod_hw))
                                        pwr_state_request_on("aod_fault");
                                    diag_ram_log("RTW WRIST_DOWN -> AOD_DIM");
                                }
                            }
                        } else {
                            s_rtw_wrist_down_cnt = 0;
                        }
                    } else {
                        if (eff == RTW_EFF_ACCEL_250MS) {
                            /* Accel-only mode: require explicit wrist_down -> in_view transition (no gyro needed) */
                            if (wrist_down) {
                                s_rtw_armed = true;
                                s_rtw_dwell_start_ms = 0;
                            }
                        } else if (!in_view || wrist_down) {
                            s_rtw_armed = true;
                            s_rtw_dwell_start_ms = 0;
                        }
                        if (eff == RTW_EFF_ORIG_GYRO_80MS && s_rtw_armed && gyro_twist_dps >= RTW_GYRO_MIN_DPS) {
                            s_rtw_motion_ts_ms = now_ms;
                        }

                        bool cooldown_ok = (now_ms - s_rtw_last_fire_ms) >= RTW_COOLDOWN_MS;
                        bool motion_ok   = (eff == RTW_EFF_ACCEL_250MS) ? s_rtw_armed :
                                           ((s_rtw_motion_ts_ms > 0) && ((now_ms - s_rtw_motion_ts_ms) <= RTW_MOTION_WINDOW_MS));

                        if (s_rtw_armed && in_view && cooldown_ok && motion_ok) {
                            if (s_rtw_dwell_start_ms == 0) {
                                s_rtw_dwell_start_ms = now_ms;
                            } else if ((now_ms - s_rtw_dwell_start_ms) >= RTW_DWELL_MS) {
                                s_rtw_last_fire_ms = now_ms;
                                s_rtw_armed = false;
                                s_rtw_dwell_start_ms = 0;
                                s_rtw_motion_ts_ms = 0;
                                s_rtw_wrist_down_cnt = 0;
                                s_rtw_wake_count++;
                                s_rtw_last_az_g = d.accel_z_g;

                                if (!s_aod_active) {
                                    // Case 1: AOD is OFF / expired -> wake to STATE_AOD_TEMP_RAISE
                                    if (s_single_tap_timer) esp_timer_stop(s_single_tap_timer);
                                    s_last_tap_wake_ms = 0;
                                    s_temp_aod_active = true;
                                    s_aod_active = true;
                                    s_aod_peeking = false;
                                    s_aod_raise_temp = true;
                                    uint8_t h = 0, m = 0, s_pct = 0;
                                    aod_get_clock_snapshot(&h, &m, &s_pct);
                                    uint8_t peek_hw = pwr_get_active_brightness();
                                    if (!ui_aod_enter_and_render(h, m, s_date_buf, s_pct, peek_hw)) {
                                        s_aod_active = s_temp_aod_active = false;
                                        pwr_state_request_on("aod_fault");
                                        goto finish_power_events;
                                    }
                                    arm_button_light_sleep_wakeup();
                                    if (s_temp_aod_timer) {
                                        esp_timer_stop(s_temp_aod_timer);
                                        esp_timer_start_once(s_temp_aod_timer, RTW_TEMP_AOD_MS);
                                    }
                                    diag_ram_log("RTW -> TEMP_AOD (p=%.0f r=%.0f)", pitch_deg, roll_deg);
                                } else if (!s_temp_aod_active) {
                                    // Case 2: AOD is ON -> boost brightness to STATE_AOD_BOOSTED
                                    s_aod_peeking = true;
                                    s_aod_boost_by_rtw = true;
                                    uint8_t h = 0, m = 0, s_pct = 0;
                                    aod_get_clock_snapshot(&h, &m, &s_pct);
                                    if (!ui_aod_render_tick(h, m, s_date_buf, s_pct, false, pwr_get_active_brightness()))
                                        pwr_state_request_on("aod_fault");
                                    if (s_aod_peek_timer) {
                                        esp_timer_stop(s_aod_peek_timer);
                                        esp_timer_start_once(s_aod_peek_timer, RTW_AOD_BOOST_MS);
                                    }
                                    diag_ram_log("RTW -> AOD_BOOST (p=%.0f r=%.0f)", pitch_deg, roll_deg);
                                }
                            }
                        } else if (!in_view) {
                            s_rtw_dwell_start_ms = 0;
                        }
                    }
                }
            }
        }

        if (bits & NOTIFY_AOD_MIN_TICK) {
            if (pwr_state_get() == PWR_STATE_OFF && s_aod_active && !s_temp_aod_active) {
                s_aod_elapsed_min++;
                float v = 0.0f, soc = 0.0f;
                if (max17048_read_filtered(&v, &soc)) {
                    s_last_volt = v;
                    s_last_soc = soc;
                    s_last_soc_valid = true;
                    s_last_batt_ts_us = esp_timer_get_time();
                    s_batt_model_seq++;
                }
                uint8_t mode = dm_get_aod_mode();
                uint16_t limit_min = 0;
                if (mode == DM_AOD_1MIN) limit_min = 1;
                else if (mode == DM_AOD_5MIN) limit_min = 5;
                else if (mode == DM_AOD_15MIN) limit_min = 15;

                if (!s_last_soc_valid || s_last_soc < 15.0f) {
                    aod_transition_to_panel_off("low_batt");
                } else if (mode == DM_AOD_OFF || (limit_min > 0 && s_aod_elapsed_min >= limit_min)) {
                    aod_transition_to_panel_off("timeout");
                } else {
                    lsm6dso_data_t imu;
                    if (lsm6dso_read(&imu)) {
                        if (s_aod_has_prev_imu) {
                            float delta = fabsf(imu.accel_x_g - s_aod_prev_ax)
                                        + fabsf(imu.accel_y_g - s_aod_prev_ay)
                                        + fabsf(imu.accel_z_g - s_aod_prev_az);
                            if (delta < 0.08f) s_aod_still_min++;
                            else s_aod_still_min = 0;
                        }
                        s_aod_prev_ax = imu.accel_x_g;
                        s_aod_prev_ay = imu.accel_y_g;
                        s_aod_prev_az = imu.accel_z_g;
                        s_aod_has_prev_imu = true;
                    }
                    if (s_aod_still_min >= 15) {
                        aod_transition_to_panel_off("stillness");
                    } else {
                        uint8_t h = 0, m = 0, s_pct = 0;
                        aod_get_clock_snapshot(&h, &m, &s_pct);
                        if (!ui_aod_render_tick(h, m, s_date_buf, s_pct, true, aod_current_hw_bright()))
                            pwr_state_request_on("aod_fault");
                        aod_arm_next_minute_timer();
                    }
                }
            }
        }

        if (bits & NOTIFY_AOD_MEDIA_UPD) {
            if (pwr_state_get() == PWR_STATE_OFF && s_aod_active) {
                uint8_t h = 0, m = 0, s_pct = 0;
                aod_get_clock_snapshot(&h, &m, &s_pct);
                if (!ui_aod_render_tick(h, m, s_date_buf, s_pct, true, aod_current_hw_bright()))
                    pwr_state_request_on("aod_fault");
            }
        }

        if (bits & NOTIFY_CALL_EVT) {
            if (s_call_incoming) {
                pwr_keep_awake_set(PWR_KA_CALL, true);
                if (pwr_state_get() == PWR_STATE_OFF) {
                    pwr_state_request_on("call");
                }
                ui_request_call_popup(s_call_app, s_call_caller, true);
                gpio_set_level(VIBRATOR_PIN, 1);
            } else {
                gpio_set_level(VIBRATOR_PIN, 0);
                pwr_keep_awake_set(PWR_KA_CALL, false);
                ui_request_call_popup("", "", false);
            }
        }

finish_power_events:
        pwr_transition_end();

        if (bits & NOTIFY_UI_SEC) {
            if (pwr_state_get() != PWR_STATE_OFF) {
                refresh_rtc_clock_to_ui();
                static uint8_t s_step_div = 0;
                if ((++s_step_div % 30U) == 0) {
                    check_daily_step_rollover();
                }
                if ((s_step_div & 1U) == 0) {
                    uint32_t prev_steps = s_cur_steps;
                    sync_hw_steps_to_dm();
                    if (s_cur_steps != prev_steps) {
                        ui_update_health(s_cur_steps, dm_get_hr_bpm(), dm_get_spo2_pct(), 0);
                        if (ble_manager_is_connected()) {
                            ble_manager_send_telemetry(dm_get_hr_bpm(), dm_get_spo2_pct(), s_cur_steps, s_last_soc);
                        }
                    }
                }
            }
        }
    }
}

static void flush_all_nvs_before_off(void) {
    save_rtc_nvs();
    dm_flush_nvs();
}

void app_main(void) {
    // 0. Hold-to-Wake (Silent Wake) verification on Deep Sleep wake-up
    if (esp_reset_reason() == ESP_RST_DEEPSLEEP) {
        gpio_config_t lcd_off_cfg = {
            .pin_bit_mask = (1ULL << LCD_EN_PIN),
            .mode = GPIO_MODE_OUTPUT,
            .pull_up_en = GPIO_PULLUP_DISABLE,
            .pull_down_en = GPIO_PULLDOWN_DISABLE,
            .intr_type = GPIO_INTR_DISABLE,
        };
        gpio_config(&lcd_off_cfg);
        gpio_set_level(LCD_EN_PIN, 0);

        rtc_gpio_deinit(BTN_7_PIN);
        gpio_config_t wk_btn_cfg = {
            .pin_bit_mask = (1ULL << BTN_7_PIN),
            .mode = GPIO_MODE_INPUT,
            .pull_up_en = GPIO_PULLUP_ENABLE,
            .pull_down_en = GPIO_PULLDOWN_DISABLE,
            .intr_type = GPIO_INTR_DISABLE,
        };
        gpio_config(&wk_btn_cfg);

        // Require continuous 2.2s hold on BTN_7 (GPIO 7) to wake from deep sleep
        bool held_full = true;
        for (int i = 0; i < 110; i++) {
            if (gpio_get_level(BTN_7_PIN) != 0) {
                held_full = false;
                break;
            }
            vTaskDelay(pdMS_TO_TICKS(20));
        }
        if (!held_full) {
            esp_sleep_disable_wakeup_source(ESP_SLEEP_WAKEUP_ALL);
            esp_sleep_pd_config(ESP_PD_DOMAIN_RTC_PERIPH, ESP_PD_OPTION_ON);
            rtc_gpio_init(BTN_7_PIN);
            rtc_gpio_set_direction(BTN_7_PIN, RTC_GPIO_MODE_INPUT_ONLY);
            rtc_gpio_pullup_en(BTN_7_PIN);
            rtc_gpio_pulldown_dis(BTN_7_PIN);
            esp_sleep_enable_ext1_wakeup_io((1ULL << BTN_7_PIN), ESP_EXT1_WAKEUP_ANY_LOW);
            esp_deep_sleep_start();
        }
    }

    // IDF registers /dev/usbserjtag during startup for the primary USB console.
#if !CONFIG_ESP_CONSOLE_USB_SERIAL_JTAG
    ESP_ERROR_CHECK(usb_serial_jtag_vfs_register());
#endif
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
    ESP_ERROR_CHECK(pwr_manager_init());
#if CONFIG_PM_LIGHT_SLEEP_CALLBACKS
    esp_pm_sleep_cbs_register_config_t ls_cbs = {
        .exit_cb = pm_light_sleep_exit_cb,
        .exit_cb_prior = 0,
    };
    ESP_ERROR_CHECK(esp_pm_light_sleep_register_cbs(&ls_cbs));
#endif
    pwr_set_screen_timeout_sec(dm_get_screen_timeout());
    pwr_set_active_brightness((uint8_t)((dm_get_brightness_pct() * 255) / 100));
    if (dm_get_dev_mode_en()) {
        pwr_set_light_sleep_allowed(false);
    }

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
    ble_manager_set_call_ex_cb(on_ble_call_ex);
    ble_manager_set_find_watch_cb(on_ble_find_watch);
    ble_manager_set_media_cb(on_ble_media);
    ble_manager_set_media_ex_cb(on_ble_media_ex);
    ble_manager_set_notif_v2_cb(on_ble_notif_v2);
    ble_manager_set_notif_remove_cb(on_ble_notif_remove);
    ble_manager_set_reply_result_cb(on_ble_reply_result);
    ble_manager_set_art_line_cb(on_ble_art_line);
    ble_manager_set_media_list_cb(on_ble_media_list);
    ble_manager_set_media_list_ex_cb(on_ble_media_list_ex);
    ble_manager_set_media_page_cb(on_ble_media_page);
    ble_manager_set_playlist_list_cb(on_ble_playlist_list);
    ble_manager_set_cam_state_cb(on_ble_cam_state);
    ble_manager_set_weather_cb(on_ble_weather);
    ble_manager_set_vol_cb(on_ble_vol);
    ble_manager_set_call_cb(on_ble_call);
    ble_manager_set_call_ex_cb(on_ble_call_ex);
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
    refresh_rtc_clock_to_ui();
    ui_update_health(0, 0, 0, 0);
    read_battery_once(false);

    // 9. Event Task & Timers (100% Interrupt-Driven)
    const esp_timer_create_args_t db_args = { .callback = btn_debounce_cb, .name = "btn_db" };
    esp_timer_create(&db_args, &s_btn_debounce_timer);
    const esp_timer_create_args_t lp_args = { .callback = btn7_long_cb, .name = "btn7_lp" };
    esp_timer_create(&lp_args, &s_btn7_long_timer);
    const esp_timer_create_args_t rbt_args = { .callback = btn_reboot_combo_cb, .name = "btn_rbt" };
    esp_timer_create(&rbt_args, &s_btn_reboot_timer);
    const esp_timer_create_args_t sec_args = { .callback = ui_sec_cb, .name = "ui_sec" };
    esp_timer_create(&sec_args, &s_ui_sec_timer);
    const esp_timer_create_args_t c60_args = { .callback = chrg_60s_cb, .name = "chrg_60s" };
    esp_timer_create(&c60_args, &s_chrg_60s_timer);
    const esp_timer_create_args_t b30_args = { .callback = batt_30m_cb, .name = "batt_30m" };
    esp_timer_create(&b30_args, &s_batt_30m_timer);
    const esp_timer_create_args_t aod_args = { .callback = aod_min_cb, .name = "aod_min" };
    esp_timer_create(&aod_args, &s_aod_min_timer);
    const esp_timer_create_args_t stap_args = { .callback = single_tap_cb, .name = "s_tap" };
    esp_timer_create(&stap_args, &s_single_tap_timer);
    const esp_timer_create_args_t peek_args = { .callback = aod_peek_end_cb, .name = "aod_peek" };
    esp_timer_create(&peek_args, &s_aod_peek_timer);
    const esp_timer_create_args_t taod_args = { .callback = temp_aod_end_cb, .name = "tmp_aod" };
    esp_timer_create(&taod_args, &s_temp_aod_timer);
    const esp_timer_create_args_t rtw_args = { .callback = rtw_poll_cb, .name = "rtw_poll" };
    esp_timer_create(&rtw_args, &s_rtw_poll_timer);

    ESP_ERROR_CHECK(xTaskCreatePinnedToCore(system_event_task, "sys_evt_btn", 4096, NULL, 3,
                                            &s_evt_task_handle, 0) == pdPASS ? ESP_OK : ESP_ERR_NO_MEM);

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
    if (gpio_get_level(CHRG_STAT_PIN) == 0 && s_chrg_60s_timer) {
        esp_timer_start_periodic(s_chrg_60s_timer, 60000000ULL);
    }

    gpio_config_t batt_int_cfg = {
        .pin_bit_mask = (1ULL << BATT_INT_PIN),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_NEGEDGE,
    };
    gpio_config(&batt_int_cfg);
    gpio_isr_handler_add(BATT_INT_PIN, batt_alrt_isr_handler, NULL);

    gpio_config_t gyro_int_cfg = {
        .pin_bit_mask = (1ULL << GYRO_INT_PIN),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_ENABLE,
        .intr_type = GPIO_INTR_POSEDGE,
    };
    gpio_config(&gyro_int_cfg);
    gpio_isr_handler_add(GYRO_INT_PIN, gyro_gpio_isr_handler, NULL);
    lsm6dso_clear_tilt_int();

    gpio_set_intr_type(TOUCH_INT_PIN, GPIO_INTR_NEGEDGE);
    gpio_isr_handler_add(TOUCH_INT_PIN, touch_wake_gpio_isr_handler, NULL);
    gpio_intr_disable(TOUCH_INT_PIN);

    // Keep power/reset/IRQ pins from being isolated (Hi-Z) by sleep_gpio during light sleep
    gpio_sleep_sel_dis(LCD_EN_PIN);
    gpio_sleep_sel_dis(LCD_RST_PIN);
    gpio_sleep_sel_dis(LCD_CS_PIN);
    gpio_sleep_sel_dis(CHRG_EN_PIN);
    gpio_sleep_sel_dis(CHRG_STAT_PIN);
    gpio_sleep_sel_dis(BATT_INT_PIN);
    gpio_sleep_sel_dis(GYRO_INT_PIN);
    gpio_hold_en(LCD_EN_PIN);

    // 10. Start power_state machine & USB lock
    pwr_state_callbacks_t cbs = {
        .on_enter_dim = pwr_on_enter_dim,
        .on_exit_dim = pwr_on_exit_dim,
        .on_enter_off = pwr_on_enter_off,
        .on_exit_off = pwr_on_exit_off,
        .on_nvs_flush_before_off = flush_all_nvs_before_off,
    };
    pwr_state_init(&cbs);
    pwr_update_usb_lock(diag_usb_has_active_host(), diag_usb_is_forced_off());
    app_clock_init();

    esp_timer_start_periodic(s_ui_sec_timer, 1000000ULL);
    esp_timer_start_periodic(s_batt_30m_timer, 1800000000ULL); // 30 min ramlog (Gate 1.e)

    diag_cli_init();
    esp_log_level_set("*", ESP_LOG_WARN);
    ESP_LOGW(TAG, "WatchOS v2 Low-Power Engine Ready (USB=%d)", usb_serial_jtag_is_connected() ? 1 : 0);
}
