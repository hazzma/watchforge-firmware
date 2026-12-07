#ifndef UI_CORE_H
#define UI_CORE_H

#include "lvgl.h"

extern lv_obj_t *ui_scr_main;
extern lv_obj_t *ui_main_tileview;
extern lv_obj_t *ui_tile_home_obj;
extern lv_obj_t *ui_cc_bright_slider;

void ui_core_init(void);

#endif // UI_CORE_H
