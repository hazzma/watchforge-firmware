#ifndef UI_CAMERA_H
#define UI_CAMERA_H

#include "lvgl.h"
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

void ui_camera_build_app(lv_obj_t *scr);
void ui_camera_refresh(void);
void ui_camera_on_ble_state(const char *state_str);
bool ui_camera_is_active(void);
void ui_camera_trigger_shutter(void);

#ifdef __cplusplus
}
#endif

#endif // UI_CAMERA_H
