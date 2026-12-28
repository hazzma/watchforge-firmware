#ifndef UI_WATCHFACES_H
#define UI_WATCHFACES_H

#include "lvgl.h"
#include <stdbool.h>
#include <stdint.h>

#define UI_WF_COUNT 7

void ui_wf_build(lv_obj_t *home_tile, uint8_t wf_idx);
uint8_t ui_wf_get_active(void);
void ui_wf_open_picker(void);
void ui_wf_update_time(uint8_t h, uint8_t m, uint8_t s, const char *date_str);
bool ui_wf_shows_seconds(void);
bool ui_wf_get_sec_bounds(lv_area_t *out);
void ui_wf_update_metrics(uint32_t steps, uint16_t bpm, uint8_t batt_pct, bool ble_conn);
void ui_wf_update_imu_eyes(float ax_g, float ay_g);

#endif // UI_WATCHFACES_H
