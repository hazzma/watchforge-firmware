#ifndef DATA_MODEL_H
#define DATA_MODEL_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

#define DM_NOTIF_MAX      20
#define DM_ALARM_MAX      5
#define DM_STEP_HIST_DAYS 7

typedef struct {
    uint32_t date_yyyymmdd;
    uint32_t steps;
    uint8_t  wday; // 0=Sun..6=Sat
} dm_step_day_t;

typedef struct {
    uint32_t id;
    char app[20];
    char title[32];
    char body[64];
    char time_str[8];
    bool can_reply;
} dm_notif_t;

typedef struct {
    uint8_t hour;
    uint8_t min;
    uint8_t repeat_mask;
    bool enabled;
    char label[16];
} dm_alarm_t;

void dm_init(void);
void dm_flush_nvs(void);
void dm_dump_cli(void);

// Metrics
void dm_set_steps(uint32_t steps);
void dm_add_steps(uint32_t delta);
uint32_t dm_get_steps(void);
bool dm_steps_check_rollover(uint32_t yyyymmdd, uint8_t wday);
uint32_t dm_get_last_step_date(void);
void dm_get_step_history(dm_step_day_t out[DM_STEP_HIST_DAYS]);
void dm_set_steps_goal(uint32_t goal);
uint32_t dm_get_steps_goal(void);
void dm_set_hr_bpm(uint16_t bpm);
uint16_t dm_get_hr_bpm(void);
void dm_set_spo2_pct(uint8_t spo2);
uint8_t dm_get_spo2_pct(void);
void dm_set_battery(uint16_t volt_mv, float soc_pct, bool is_charging);
uint16_t dm_get_volt_mv(void);
float dm_get_soc_pct(void);
bool dm_get_is_charging(void);
void dm_set_ble_connected(bool conn);
bool dm_get_ble_connected(void);
void dm_set_weather(int16_t temp_c, bool valid);
bool dm_get_weather(int16_t *temp_c);
void dm_set_music(const char *title, const char *artist, bool playing);
void dm_set_music_ex(const char *title, const char *artist, bool playing, uint32_t pos_s, uint32_t dur_s);
bool dm_get_music(char *title, size_t tlen, char *artist, size_t alen, bool *playing);
bool dm_get_music_ex(char *title, size_t tlen, char *artist, size_t alen, bool *playing, uint32_t *pos_s, uint32_t *dur_s);

// Settings (NVS persisted)
void dm_set_brightness_pct(uint8_t pct);
uint8_t dm_get_brightness_pct(void);
uint32_t dm_get_ui_rev(void);
static inline uint8_t dm_bright_pct_to_hw(uint8_t pct) {
    if (pct < 10) pct = 10;
    if (pct > 100) pct = 100;
    return (uint8_t)(15 + (((uint16_t)pct * 240U) / 100U));
}
void dm_set_screen_timeout(uint16_t sec);
uint16_t dm_get_screen_timeout(void);
void dm_set_dnd_en(bool en);
bool dm_get_dnd_en(void);
void dm_set_raise_to_wake_en(bool en);
bool dm_get_raise_to_wake_en(void);
typedef enum {
    DM_AOD_OFF   = 0,
    DM_AOD_1MIN  = 1,
    DM_AOD_5MIN  = 2,
    DM_AOD_15MIN = 3,
    DM_AOD_FULL  = 4
} dm_aod_mode_t;

void dm_set_double_tap_wake_en(bool en);
bool dm_get_double_tap_wake_en(void);
void dm_set_aod_mode(uint8_t mode);
uint8_t dm_get_aod_mode(void);
void dm_set_aod_brightness_pct(uint8_t pct);
uint8_t dm_get_aod_brightness_pct(void);
void dm_set_vib_en(bool en);
bool dm_get_vib_en(void);
void dm_set_power_save_en(bool en);
bool dm_get_power_save_en(void);
void dm_set_dev_mode_en(bool en);
bool dm_get_dev_mode_en(void);
void dm_set_charge_limit_80_en(bool en);
bool dm_get_charge_limit_80_en(void);
void dm_set_hr_interval_min(uint16_t min);
uint16_t dm_get_hr_interval_min(void);
void dm_set_bt_en(bool en);
bool dm_get_bt_en(void);

// Notifications ring buffer
void dm_notif_push(const char *app, const char *title, const char *body, const char *time_str);
uint32_t dm_notif_push_ex(uint32_t id, const char *app, const char *title, const char *body, const char *time_str, bool can_reply);
bool dm_notif_remove_by_id(uint32_t id);
uint32_t dm_notif_generation(void);
uint8_t dm_notif_count(void);
bool dm_notif_get(uint8_t idx, dm_notif_t *out);
bool dm_notif_get_by_id(uint32_t id, dm_notif_t *out);
void dm_notif_clear_all(void);

// Alarms (NVS persisted)
uint8_t dm_alarm_count(void);
bool dm_alarm_get(uint8_t idx, dm_alarm_t *out);
bool dm_alarm_set(uint8_t idx, const dm_alarm_t *in);
bool dm_alarm_toggle(uint8_t idx);

#ifdef __cplusplus
}
#endif

#endif // DATA_MODEL_H
