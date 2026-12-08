#include "data_model.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "esp_timer.h"
#include "nvs_flash.h"
#include "nvs.h"
#include <stdio.h>
#include <string.h>

#define DM_NVS_NS "watch_dm"

typedef struct {
    // Metrics
    uint32_t steps_today;
    uint32_t steps_goal;
    uint16_t hr_bpm;
    uint8_t  spo2_pct;
    uint16_t volt_mv;
    float    soc_pct;
    bool     is_charging;
    bool     ble_connected;
    int16_t  weather_temp_c;
    bool     weather_valid;
    char     music_title[32];
    char     music_artist[32];
    bool     music_playing;
    bool     music_valid;

    // Settings
    uint8_t  brightness_pct;
    uint16_t screen_timeout_sec;
    bool     dnd_en;
    bool     raise_to_wake_en;
    bool     vib_en;
    bool     power_save_en;
    bool     charge_limit_80_en;
    uint16_t hr_interval_min;
    bool     bt_en;

    // Notifications (newest at index 0)
    dm_notif_t notifs[DM_NOTIF_MAX];
    uint8_t notif_cnt;
    uint32_t next_notif_id;

    // Alarms
    dm_alarm_t alarms[DM_ALARM_MAX];
} dm_store_t;

static dm_store_t s_dm;
static SemaphoreHandle_t s_dm_mux = NULL;
static esp_timer_handle_t s_dm_nvs_timer = NULL;
static volatile bool s_dm_dirty = false;

static void dm_lock(void) {
    if (s_dm_mux) xSemaphoreTake(s_dm_mux, portMAX_DELAY);
}

static void dm_unlock(void) {
    if (s_dm_mux) xSemaphoreGive(s_dm_mux);
}

static void dm_nvs_debounce_cb(void *arg) {
    (void)arg;
    dm_flush_nvs();
}

static void dm_mark_dirty(void) {
    s_dm_dirty = true;
    if (s_dm_nvs_timer) {
        esp_timer_stop(s_dm_nvs_timer);
        esp_timer_start_once(s_dm_nvs_timer, 2000000ULL);
    }
}

void dm_init(void) {
    if (!s_dm_mux) s_dm_mux = xSemaphoreCreateMutex();
    dm_lock();
    memset(&s_dm, 0, sizeof(s_dm));
    s_dm.steps_goal = 10000;
    s_dm.brightness_pct = 80;
    s_dm.screen_timeout_sec = 15;
    s_dm.raise_to_wake_en = true;
    s_dm.vib_en = true;
    s_dm.charge_limit_80_en = true;
    s_dm.hr_interval_min = 30;
    s_dm.bt_en = true;
    s_dm.next_notif_id = 1;

    // Default 2 editable alarm slots (disabled by default)
    s_dm.alarms[0] = (dm_alarm_t){ .hour = 7, .min = 0, .repeat_mask = 0x1F, .enabled = false, .label = "Morning" };
    s_dm.alarms[1] = (dm_alarm_t){ .hour = 8, .min = 30, .repeat_mask = 0x7F, .enabled = false, .label = "Work" };
    s_dm.alarms[2] = (dm_alarm_t){ .hour = 12, .min = 0, .repeat_mask = 0x00, .enabled = false, .label = "Lunch" };
    s_dm.alarms[3] = (dm_alarm_t){ .hour = 18, .min = 0, .repeat_mask = 0x00, .enabled = false, .label = "Gym" };
    s_dm.alarms[4] = (dm_alarm_t){ .hour = 22, .min = 30, .repeat_mask = 0x7F, .enabled = false, .label = "Sleep" };

    nvs_handle_t h;
    if (nvs_open(DM_NVS_NS, NVS_READONLY, &h) == ESP_OK) {
        uint32_t u32 = 0; uint16_t u16 = 0; uint8_t u8 = 0;
        if (nvs_get_u32(h, "goal", &u32) == ESP_OK && u32 >= 1000) s_dm.steps_goal = u32;
        if (nvs_get_u8(h, "bright", &u8) == ESP_OK && u8 >= 10 && u8 <= 100) s_dm.brightness_pct = u8;
        if (nvs_get_u16(h, "timeout", &u16) == ESP_OK &&
            (u16 == 10 || u16 == 15 || u16 == 30 || u16 == 60)) s_dm.screen_timeout_sec = u16;
        if (nvs_get_u8(h, "dnd", &u8) == ESP_OK) s_dm.dnd_en = (u8 != 0);
        if (nvs_get_u8(h, "rtw", &u8) == ESP_OK) s_dm.raise_to_wake_en = (u8 != 0);
        if (nvs_get_u8(h, "vib", &u8) == ESP_OK) s_dm.vib_en = (u8 != 0);
        if (nvs_get_u8(h, "psave", &u8) == ESP_OK) s_dm.power_save_en = (u8 != 0);
        if (nvs_get_u8(h, "lim80", &u8) == ESP_OK) s_dm.charge_limit_80_en = (u8 != 0);
        if (nvs_get_u16(h, "hr_iv", &u16) == ESP_OK) s_dm.hr_interval_min = u16;
        if (nvs_get_u8(h, "bt_en", &u8) == ESP_OK) s_dm.bt_en = (u8 != 0);
        size_t al_sz = sizeof(s_dm.alarms);
        nvs_get_blob(h, "alarms", s_dm.alarms, &al_sz);
        nvs_close(h);
    }
    dm_unlock();

    if (!s_dm_nvs_timer) {
        const esp_timer_create_args_t args = { .callback = dm_nvs_debounce_cb, .name = "dm_nvs" };
        esp_timer_create(&args, &s_dm_nvs_timer);
    }
}

void dm_flush_nvs(void) {
    if (!s_dm_dirty) return;
    dm_store_t snap;
    dm_lock();
    snap = s_dm;
    s_dm_dirty = false;
    dm_unlock();

    nvs_handle_t h;
    if (nvs_open(DM_NVS_NS, NVS_READWRITE, &h) == ESP_OK) {
        nvs_set_u32(h, "goal", snap.steps_goal);
        nvs_set_u8(h, "bright", snap.brightness_pct);
        nvs_set_u16(h, "timeout", snap.screen_timeout_sec);
        nvs_set_u8(h, "dnd", snap.dnd_en ? 1 : 0);
        nvs_set_u8(h, "rtw", snap.raise_to_wake_en ? 1 : 0);
        nvs_set_u8(h, "vib", snap.vib_en ? 1 : 0);
        nvs_set_u8(h, "psave", snap.power_save_en ? 1 : 0);
        nvs_set_u8(h, "lim80", snap.charge_limit_80_en ? 1 : 0);
        nvs_set_u16(h, "hr_iv", snap.hr_interval_min);
        nvs_set_u8(h, "bt_en", snap.bt_en ? 1 : 0);
        nvs_set_blob(h, "alarms", snap.alarms, sizeof(snap.alarms));
        nvs_commit(h);
        nvs_close(h);
    }
}

void dm_dump_cli(void) {
    dm_lock();
    dm_store_t c = s_dm;
    dm_unlock();
    printf("=== DATA MODEL ===\n");
    printf("Steps: %lu / %lu | HR: %u | SpO2: %u%%\n",
           (unsigned long)c.steps_today, (unsigned long)c.steps_goal,
           (unsigned)c.hr_bpm, (unsigned)c.spo2_pct);
    printf("Batt : %u mV (%.2f%%) chrg=%d | BLE=%d | WX=%s(%dC)\n",
           (unsigned)c.volt_mv, c.soc_pct, c.is_charging ? 1 : 0,
           c.ble_connected ? 1 : 0, c.weather_valid ? "OK" : "--", (int)c.weather_temp_c);
    printf("Cfg  : bright=%u%% timeout=%us DND=%d RTW=%d VIB=%d PSAVE=%d LIM80=%d\n",
           (unsigned)c.brightness_pct, (unsigned)c.screen_timeout_sec,
           c.dnd_en ? 1 : 0, c.raise_to_wake_en ? 1 : 0,
           c.vib_en ? 1 : 0, c.power_save_en ? 1 : 0, c.charge_limit_80_en ? 1 : 0);
    printf("Notif: %u items | Alarms:\n", (unsigned)c.notif_cnt);
    for (int i = 0; i < DM_ALARM_MAX; i++) {
        printf("  [%d] %02u:%02u %s (%s)\n", i, c.alarms[i].hour, c.alarms[i].min,
               c.alarms[i].enabled ? "ON " : "OFF", c.alarms[i].label);
    }
    printf("==================\n");
    fflush(stdout);
}

void dm_set_steps(uint32_t steps) { dm_lock(); s_dm.steps_today = steps; dm_unlock(); }
uint32_t dm_get_steps(void) { dm_lock(); uint32_t v = s_dm.steps_today; dm_unlock(); return v; }

void dm_set_steps_goal(uint32_t goal) {
    if (goal < 1000) goal = 1000;
    dm_lock(); s_dm.steps_goal = goal; dm_unlock(); dm_mark_dirty();
}
uint32_t dm_get_steps_goal(void) { dm_lock(); uint32_t v = s_dm.steps_goal; dm_unlock(); return v; }

void dm_set_hr_bpm(uint16_t bpm) { dm_lock(); s_dm.hr_bpm = bpm; dm_unlock(); }
uint16_t dm_get_hr_bpm(void) { dm_lock(); uint16_t v = s_dm.hr_bpm; dm_unlock(); return v; }

void dm_set_spo2_pct(uint8_t spo2) { dm_lock(); s_dm.spo2_pct = spo2; dm_unlock(); }
uint8_t dm_get_spo2_pct(void) { dm_lock(); uint8_t v = s_dm.spo2_pct; dm_unlock(); return v; }

void dm_set_battery(uint16_t volt_mv, float soc_pct, bool is_charging) {
    dm_lock();
    s_dm.volt_mv = volt_mv;
    s_dm.soc_pct = soc_pct;
    s_dm.is_charging = is_charging;
    dm_unlock();
}
uint16_t dm_get_volt_mv(void) { dm_lock(); uint16_t v = s_dm.volt_mv; dm_unlock(); return v; }
float dm_get_soc_pct(void) { dm_lock(); float v = s_dm.soc_pct; dm_unlock(); return v; }
bool dm_get_is_charging(void) { dm_lock(); bool v = s_dm.is_charging; dm_unlock(); return v; }

void dm_set_ble_connected(bool conn) { dm_lock(); s_dm.ble_connected = conn; dm_unlock(); }
bool dm_get_ble_connected(void) { dm_lock(); bool v = s_dm.ble_connected; dm_unlock(); return v; }

void dm_set_weather(int16_t temp_c, bool valid) {
    dm_lock(); s_dm.weather_temp_c = temp_c; s_dm.weather_valid = valid; dm_unlock();
}
bool dm_get_weather(int16_t *temp_c) {
    dm_lock();
    bool ok = s_dm.weather_valid;
    if (temp_c) *temp_c = s_dm.weather_temp_c;
    dm_unlock();
    return ok;
}

void dm_set_music(const char *title, const char *artist, bool playing) {
    dm_lock();
    snprintf(s_dm.music_title, sizeof(s_dm.music_title), "%s", (title && title[0]) ? title : "Unknown");
    snprintf(s_dm.music_artist, sizeof(s_dm.music_artist), "%s", (artist && artist[0]) ? artist : "--");
    s_dm.music_playing = playing;
    s_dm.music_valid = true;
    dm_unlock();
}

bool dm_get_music(char *title, size_t tlen, char *artist, size_t alen, bool *playing) {
    dm_lock();
    bool ok = s_dm.music_valid;
    if (title && tlen > 0) snprintf(title, tlen, "%s", ok ? s_dm.music_title : "Nothing playing");
    if (artist && alen > 0) snprintf(artist, alen, "%s", ok ? s_dm.music_artist : "No device");
    if (playing) *playing = ok ? s_dm.music_playing : false;
    dm_unlock();
    return ok;
}

void dm_set_brightness_pct(uint8_t pct) {
    if (pct < 10) pct = 10;
    if (pct > 100) pct = 100;
    dm_lock(); s_dm.brightness_pct = pct; dm_unlock(); dm_mark_dirty();
}
uint8_t dm_get_brightness_pct(void) { dm_lock(); uint8_t v = s_dm.brightness_pct; dm_unlock(); return v; }

void dm_set_screen_timeout(uint16_t sec) {
    if (sec != 10 && sec != 15 && sec != 30 && sec != 60) return;
    dm_lock(); s_dm.screen_timeout_sec = sec; dm_unlock(); dm_mark_dirty();
}
uint16_t dm_get_screen_timeout(void) { dm_lock(); uint16_t v = s_dm.screen_timeout_sec; dm_unlock(); return v; }

void dm_set_dnd_en(bool en) { dm_lock(); s_dm.dnd_en = en; dm_unlock(); dm_mark_dirty(); }
bool dm_get_dnd_en(void) { dm_lock(); bool v = s_dm.dnd_en; dm_unlock(); return v; }

void dm_set_raise_to_wake_en(bool en) { dm_lock(); s_dm.raise_to_wake_en = en; dm_unlock(); dm_mark_dirty(); }
bool dm_get_raise_to_wake_en(void) { dm_lock(); bool v = s_dm.raise_to_wake_en; dm_unlock(); return v; }

void dm_set_vib_en(bool en) { dm_lock(); s_dm.vib_en = en; dm_unlock(); dm_mark_dirty(); }
bool dm_get_vib_en(void) { dm_lock(); bool v = s_dm.vib_en; dm_unlock(); return v; }

void dm_set_power_save_en(bool en) { dm_lock(); s_dm.power_save_en = en; dm_unlock(); dm_mark_dirty(); }
bool dm_get_power_save_en(void) { dm_lock(); bool v = s_dm.power_save_en; dm_unlock(); return v; }

void dm_set_charge_limit_80_en(bool en) { dm_lock(); s_dm.charge_limit_80_en = en; dm_unlock(); dm_mark_dirty(); }
bool dm_get_charge_limit_80_en(void) { dm_lock(); bool v = s_dm.charge_limit_80_en; dm_unlock(); return v; }

void dm_set_hr_interval_min(uint16_t min) { dm_lock(); s_dm.hr_interval_min = min; dm_unlock(); dm_mark_dirty(); }
uint16_t dm_get_hr_interval_min(void) { dm_lock(); uint16_t v = s_dm.hr_interval_min; dm_unlock(); return v; }

void dm_set_bt_en(bool en) { dm_lock(); s_dm.bt_en = en; dm_unlock(); dm_mark_dirty(); }
bool dm_get_bt_en(void) { dm_lock(); bool v = s_dm.bt_en; dm_unlock(); return v; }

void dm_notif_push(const char *app, const char *title, const char *body, const char *time_str) {
    dm_lock();
    if (s_dm.notif_cnt < DM_NOTIF_MAX) s_dm.notif_cnt++;
    for (int i = (int)s_dm.notif_cnt - 1; i > 0; i--) {
        s_dm.notifs[i] = s_dm.notifs[i - 1];
    }
    dm_notif_t *n = &s_dm.notifs[0];
    n->id = s_dm.next_notif_id++;
    snprintf(n->app, sizeof(n->app), "%s", app ? app : "Notice");
    snprintf(n->title, sizeof(n->title), "%s", title ? title : "--");
    snprintf(n->body, sizeof(n->body), "%s", body ? body : "");
    snprintf(n->time_str, sizeof(n->time_str), "%s", time_str ? time_str : "--");
    dm_unlock();
}

uint8_t dm_notif_count(void) { dm_lock(); uint8_t v = s_dm.notif_cnt; dm_unlock(); return v; }

bool dm_notif_get(uint8_t idx, dm_notif_t *out) {
    if (!out) return false;
    dm_lock();
    bool ok = (idx < s_dm.notif_cnt);
    if (ok) *out = s_dm.notifs[idx];
    dm_unlock();
    return ok;
}

void dm_notif_clear_all(void) {
    dm_lock();
    s_dm.notif_cnt = 0;
    memset(s_dm.notifs, 0, sizeof(s_dm.notifs));
    dm_unlock();
}

uint8_t dm_alarm_count(void) { return DM_ALARM_MAX; }

bool dm_alarm_get(uint8_t idx, dm_alarm_t *out) {
    if (idx >= DM_ALARM_MAX || !out) return false;
    dm_lock(); *out = s_dm.alarms[idx]; dm_unlock();
    return true;
}

bool dm_alarm_set(uint8_t idx, const dm_alarm_t *in) {
    if (idx >= DM_ALARM_MAX || !in) return false;
    dm_lock();
    s_dm.alarms[idx] = *in;
    s_dm.alarms[idx].hour %= 24;
    s_dm.alarms[idx].min %= 60;
    dm_unlock();
    dm_mark_dirty();
    return true;
}

bool dm_alarm_toggle(uint8_t idx) {
    if (idx >= DM_ALARM_MAX) return false;
    dm_lock(); s_dm.alarms[idx].enabled = !s_dm.alarms[idx].enabled; dm_unlock();
    dm_mark_dirty();
    return true;
}
