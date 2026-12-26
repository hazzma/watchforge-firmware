#ifndef UI_CORE_H
#define UI_CORE_H

#include "lvgl.h"

extern lv_obj_t *ui_scr_main;
extern lv_obj_t *ui_main_tileview;
extern lv_obj_t *ui_tile_home_obj;
extern lv_obj_t *ui_tile_widgets_obj;
extern lv_obj_t *ui_tile_launcher_obj;
extern lv_obj_t *ui_tile_notif_obj;
extern lv_obj_t *ui_tile_cc_obj;
extern lv_obj_t *ui_cc_bright_slider;

void ui_core_init(void);
void ui_swipe_on_model_refresh(uint32_t rev);

#endif // UI_CORE_H
