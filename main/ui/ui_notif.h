#ifndef UI_NOTIF_H
#define UI_NOTIF_H

#include "lvgl.h"
#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

void ui_notif_build(lv_obj_t *parent_tile);
void ui_notif_refresh(void);
uint32_t ui_notif_get_selected_id(void);
bool ui_notif_at_bottom(void);
lv_obj_t *ui_notif_get_scroll_obj(void);

#ifdef __cplusplus
}
#endif

#endif // UI_NOTIF_H
