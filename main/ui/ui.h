#ifndef UI_H
#define UI_H

#ifdef __cplusplus
extern "C" {
#endif

#include "lvgl.h"
#include "ui_core.h"
#include "ui_watchfaces.h"
#include "ui_apps.h"
#include <stdint.h>
#include <stdbool.h>

void ui_init(void);
void ui_set_watchface(uint8_t wf_idx);
uint8_t ui_get_watchface(void);
void ui_return_home_screen(void);
void ui_return_main_keep_tile(void);
void ui_core_refresh_live(void);
uint8_t ui_core_get_selected_notif_idx(void);

#ifdef __cplusplus
}
#endif

#endif // UI_H
