#ifndef UI_REPLY_H
#define UI_REPLY_H

#include "lvgl.h"
#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

void ui_reply_open(uint32_t notif_id, const char *sender_title);
void ui_reply_build_presets(lv_obj_t *scr);
void ui_reply_build_keyboard(lv_obj_t *scr);
void ui_reply_on_ble_result(uint32_t notif_id, bool ok);

#ifdef __cplusplus
}
#endif

#endif // UI_REPLY_H
