#ifndef UI_GESTURE_H
#define UI_GESTURE_H

#include "lvgl.h"
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

void ui_gesture_init(void);
void ui_gesture_set_enabled(bool en);
void ui_gesture_sync(void);
bool ui_gesture_process_touch(bool pressed, lv_coord_t x, lv_coord_t y);

#ifdef __cplusplus
}
#endif

#endif // UI_GESTURE_H
