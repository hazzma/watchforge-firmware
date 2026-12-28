#ifndef UI_INTEGRATION_H
#define UI_INTEGRATION_H

#include <stdint.h>
#include <stdbool.h>
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"

extern SemaphoreHandle_t lvgl_mutex;

static inline bool ui_lvgl_lock(void) {
    if (!lvgl_mutex) return false;
    return xSemaphoreTake(lvgl_mutex, pdMS_TO_TICKS(10)) == pdTRUE;
}

static inline void ui_lvgl_unlock(void) {
    if (lvgl_mutex) xSemaphoreGive(lvgl_mutex);
}

void ui_integration_init(void);
void ui_update_time(uint8_t hour, uint8_t min, uint8_t sec, const char *date_str);
void ui_update_battery(float voltage, float percentage, bool is_charging);
void ui_update_health(uint32_t steps, uint16_t bpm, uint8_t spo2, uint16_t co2);
void ui_music_tick(void);

void ui_tile_next(void);
void ui_tile_prev(void);
void ui_tile_home(void);
void ui_tile_control_center(void);

bool ui_is_display_sleeping(void);
bool ui_is_on_home(void);
void ui_sleep_screen(void);
void ui_wake_screen(void);
// Power transitions are synchronous requests to lvgl_task. Callers must
// serialize through the power transition gate and must not hold lvgl_mutex.
bool ui_panel_sleep(void);
bool ui_panel_wake(uint8_t brightness, bool reset);
void main_panel_reset(bool vibrate);
void ui_print_crash_status(void);
bool ui_aod_enter_and_render(uint8_t hour, uint8_t min, const char *date_str, uint8_t soc_pct, uint8_t hw_bright);
bool ui_aod_render_tick(uint8_t hour, uint8_t min, const char *date_str, uint8_t soc_pct, bool advance_shift, uint8_t hw_bright);
void ui_show_volume_hud(uint8_t vol_pct);
void ui_open_power_confirm(void);
void ui_power_off_now(void);
void ui_update_imu(float ax_g, float ay_g);
void ui_request_refresh_live(void);
void ui_request_music_refresh(void);
void ui_request_camera_refresh(void);
void ui_request_call_popup(const char *app, const char *caller, bool show);
void main_persist_rtc_now(void);
bool ui_wf_trace_request(const char *cmd);
void ui_wf_trace_print_status(void);
bool ui_wf_swipe_request(const char *cmd);
void ui_wf_swipe_print_status(void);
bool ui_wf_render_request(const char *cmd);
void ui_wf_render_print_status(void);
bool ui_wf_scroll_request(const char *cmd);
void ui_wf_scroll_print_status(void);
bool ui_wf_launcher_request(const char *cmd);
void ui_wf_launcher_print_status(void);
bool ui_wf_widgets_request(const char *cmd);
void ui_wf_widgets_print_status(void);

struct wifi_scanned_ap_s;
void ui_update_wifi_scan_results(uint16_t count, const void *ap_list_ptr);

#endif // UI_INTEGRATION_H
