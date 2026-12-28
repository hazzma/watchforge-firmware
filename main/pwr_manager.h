#ifndef PWR_MANAGER_H
#define PWR_MANAGER_H

#include <stdint.h>
#include <stdbool.h>
#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    PWR_MODE_PERFORMANCE = 0, // 240 MHz max
    PWR_MODE_BALANCED    = 1, // 160 MHz max
    PWR_MODE_ECO         = 2  // 80 MHz max
} pwr_mode_t;

typedef enum {
    PWR_STATE_ACTIVE = 0,     // Screen ON: CPU_FREQ_MAX + NO_LIGHT_SLEEP held
    PWR_STATE_DIM    = 1,     // 5s before timeout: brightness 20%, locks still held
    PWR_STATE_OFF    = 2      // Screen OFF: locks released, auto light sleep active
} power_state_t;

typedef enum {
    PWR_LOCK_AUDIO = 0,
    PWR_LOCK_ALARM,
    PWR_LOCK_WIFI_OTA,
    PWR_LOCK_HR,
    PWR_LOCK_BLE_SYNC,
    PWR_LOCK_USB,
    PWR_LOCK_DEV_NO_LS,
    PWR_LOCK_COUNT
} pwr_lock_id_t;

typedef struct {
    void (*on_enter_dim)(uint8_t dim_brightness);
    void (*on_exit_dim)(uint8_t active_brightness);
    bool (*on_enter_off)(void);
    bool (*on_exit_off)(const char *reason, uint8_t target_brightness);
    void (*on_nvs_flush_before_off)(void);
} pwr_state_callbacks_t;

esp_err_t pwr_manager_init(void);
esp_err_t pwr_manager_set_mode(pwr_mode_t mode);
pwr_mode_t pwr_manager_get_mode(void);
uint32_t pwr_manager_get_cpu_freq_mhz(void);
const char* pwr_manager_get_mode_str(void);

// Single-owner power_state machine (Fase 1.2 & 1.9)
void pwr_state_init(const pwr_state_callbacks_t *cbs);
// Only the system event task and the power task take this gate. Never
// acquire it from LVGL, a timer callback, an ISR, or with lvgl_mutex held.
void pwr_transition_begin(void);
void pwr_transition_end(void);
power_state_t pwr_state_get(void);
const char *pwr_state_str(power_state_t st);
void pwr_state_notify_activity(void);
void pwr_state_request_off(const char *reason);
void pwr_state_request_on(const char *reason);

// Temporary NO_LIGHT_SLEEP locks
void pwr_lock_acquire(pwr_lock_id_t id);
void pwr_lock_release(pwr_lock_id_t id);
bool pwr_lock_is_held(pwr_lock_id_t id);
void pwr_update_usb_lock(bool usb_present, bool usb_forced_off);
void pwr_set_light_sleep_allowed(bool allowed);
bool pwr_is_light_sleep_allowed(void);

typedef struct {
    bool     valid;
    int64_t  off_start_us;
    uint64_t wall_off_us;
    uint64_t slept_us;
    uint64_t max_sleep_us;
    uint32_t exit_count;
    uint32_t wake_causes[16];
} pwr_ls_summary_t;

typedef struct {
    uint32_t held_mask;
    uint32_t acq_count[PWR_LOCK_COUNT];
    uint32_t rel_count[PWR_LOCK_COUNT];
    uint32_t err_count;
    esp_err_t last_err;
} pwr_lock_diag_t;

void pwr_ls_begin_off(void);
void pwr_ls_record_exit(int64_t sleep_time_us, uint32_t causes_mask);
void pwr_ls_freeze_off(void);
void pwr_get_ls_summary(pwr_ls_summary_t *out_frozen, pwr_ls_summary_t *out_live);
void pwr_get_lock_diag(pwr_lock_diag_t *out);

// Screen Keep-Awake sources (prevents auto-dim & auto-off during active tasks)
typedef enum {
    PWR_KA_HEALTH_MEAS = (1U << 0),
    PWR_KA_FLASHLIGHT  = (1U << 1),
    PWR_KA_TIMER_RUN   = (1U << 2),
    PWR_KA_MEMO_REC    = (1U << 3),
    PWR_KA_CAMERA      = (1U << 4),
    PWR_KA_CALL        = (1U << 5),
} pwr_keep_awake_src_t;

void pwr_keep_awake_set(pwr_keep_awake_src_t src, bool active);
uint32_t pwr_keep_awake_get_mask(void);

// Screen timeout (10/15/30/60s, default 15s, dim 5s prior) & brightness + NVS 2s debounce
void pwr_set_screen_timeout_sec(uint16_t sec);
uint16_t pwr_get_screen_timeout_sec(void);
void pwr_set_active_brightness(uint8_t level);
uint8_t pwr_get_active_brightness(void);
void pwr_nvs_mark_dirty(bool animating_or_swiping);
void pwr_nvs_flush_now(void);

// Wakeup latency metric (button/event to first frame)
uint32_t pwr_get_last_wake_latency_us(void);

#ifdef __cplusplus
}
#endif

#endif // PWR_MANAGER_H
