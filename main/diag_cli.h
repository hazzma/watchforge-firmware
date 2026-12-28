#ifndef DIAG_CLI_H
#define DIAG_CLI_H

#include <stdbool.h>
#include <stdint.h>
#include "esp_sleep.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Initialize Fase 0.2 diagnostic serial CLI & RAM sleep log buffer.
 * Commands: pm, wake, batt, heap, tasks, usb on|off, ramlog, help
 */
void diag_cli_init(void);
void diag_cli_suspend(void);
void diag_cli_resume(void);

/**
 * @brief Append a timestamped line to the RAM ring buffer (safe during light sleep).
 */
void diag_ram_log(const char *fmt, ...) __attribute__((format(printf, 1, 2)));

/**
 * @brief Print all buffered RAM log entries to stdout and clear the buffer.
 */
void diag_ram_log_dump(void);

/**
 * @brief Record a wakeup event by cause (for wakeups/min telemetry).
 */
void diag_record_wakeup(esp_sleep_wakeup_cause_t cause);
void diag_record_wakeup_causes(uint32_t causes_mask);

/**
 * @brief Returns true if user issued `usb off` to allow light sleep while USB is plugged.
 */
bool diag_usb_is_forced_off(void);
void diag_usb_set_forced_off(bool off);
bool diag_usb_has_active_host(void);

/**
 * @brief RTC NOINIT breadcrumb trace surviving manual resets after sleep hangs.
 */
void diag_rtc_trace(uint8_t stage);
void diag_rtc_trace_dump(void);

typedef struct {
    int chrg_stat;
    int chrg_en;
    bool usb_present;
    bool hw_charging;
    int8_t est_trend;
    bool crate_valid;
    float vbat_v;
    float soc_pct;
    float crate_pct_hr;
    bool is_charging;
    uint16_t vcell_raw;
    uint16_t soc_raw;
    int16_t  crate_raw;
    esp_err_t vcell_err;
    esp_err_t soc_err;
    esp_err_t crate_err;
    bool     raw_valid;
    bool     filtered_valid;
    float    filtered_v;
    float    filtered_soc;
    int64_t  sample_age_ms;
    uint32_t model_seq;
    uint32_t err_count;
    uint32_t partial_err_count;
} power_chrg_diag_t;

typedef enum {
    RTW_EFF_OFF = 0,
    RTW_EFF_ACCEL_250MS = 1,
    RTW_EFF_ORIG_GYRO_80MS = 2,
    RTW_EFF_HW_INT = 3
} rtw_eff_mode_t;

typedef struct {
    bool rtw_enabled;
    rtw_eff_mode_t req_mode;
    rtw_eff_mode_t eff_mode;
    const char *mode_reason;
    bool pin_verified;
    bool stopped_on_err;
    int gpio15_lvl;
    uint32_t timer_fires;
    uint32_t svc_calls;
    uint32_t valid_reads;
    uint32_t read_errors;
    uint32_t isr_count;
    uint32_t wake_count;
    uint32_t reject_count;
    const char *last_reject_reason;
    float last_az_g;
} power_rtw_diag_t;

void power_get_chrg_diag(power_chrg_diag_t *out);
void power_get_rtw_diag(power_rtw_diag_t *out);
void power_set_rtw_pin_verified(bool verified);
bool power_set_rtw_mode_req(const char *mode_str);
const char *power_rtw_mode_str(rtw_eff_mode_t m);

#ifdef __cplusplus
}
#endif

#endif // DIAG_CLI_H
