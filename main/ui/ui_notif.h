#ifndef UI_NOTIF_H
#define UI_NOTIF_H

#include "lvgl.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

void ui_notif_build(lv_obj_t *parent_tile);
void ui_notif_refresh(void);
uint32_t ui_notif_get_selected_id(void);

#ifdef __cplusplus
}
#endif

#endif // UI_NOTIF_H
