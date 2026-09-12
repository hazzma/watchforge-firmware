#ifndef UI_H
#define UI_H

#ifdef __cplusplus
extern "C" {
#endif

#include "lvgl.h"

// Custom Font definitions
LV_FONT_DECLARE(ui_font_montserrat_12);
LV_FONT_DECLARE(ui_font_montserrat_11);
LV_FONT_DECLARE(ui_font_montserrat_110);
// Custom external font (fallback to built-in Montserrat size 12)
#ifdef UI_FONT_CUSTOM_MONTSERRAT_13
LV_FONT_DECLARE(ui_font_montserrat_13);
#else
#define ui_font_montserrat_13 lv_font_montserrat_12
#endif
LV_FONT_DECLARE(ui_font_montserrat_16);
LV_FONT_DECLARE(ui_font_montserrat_14);
LV_FONT_DECLARE(ui_font_montserrat_32);
LV_FONT_DECLARE(ui_font_montserrat_24);
LV_FONT_DECLARE(ui_font_montserrat_44);
LV_FONT_DECLARE(ui_font_montserrat_10);
LV_FONT_DECLARE(ui_font_montserrat_18);
LV_FONT_DECLARE(ui_font_montserrat_28);
LV_FONT_DECLARE(ui_font_montserrat_36);
LV_FONT_DECLARE(ui_font_montserrat_26);
LV_FONT_DECLARE(ui_font_montserrat_22);


// Image Asset declarations
LV_IMG_DECLARE(ui_koloro_1716820713807__2_);
LV_IMG_DECLARE(ui_img_hl_bpm_icon);
LV_IMG_DECLARE(ui_img_wg_music_prev);
LV_IMG_DECLARE(ui_img_wg_music_play);
LV_IMG_DECLARE(ui_img_wg_music_next);
LV_IMG_DECLARE(ui_img_cc_bright_icon);
LV_IMG_DECLARE(ui_img_cc_vol_icon);

// Wallpaper Gallery Selector Array
extern const lv_img_dsc_t* ui_wallpapers[1];
#define UI_WALLPAPER_COUNT 1
#define UI_DEFAULT_WALLPAPER (&ui_koloro_1716820713807__2_)


// Screen definitions
extern lv_obj_t *ui_screen_main;
void ui_screen_main_screen_init(void);
extern lv_obj_t *ui_screen_camera;
void ui_screen_camera_screen_init(void);
extern lv_obj_t *ui_screen_maps;
void ui_screen_maps_screen_init(void);
extern lv_obj_t *ui_screen_calc;
void ui_screen_calc_screen_init(void);
extern lv_obj_t *ui_screen_messages;
void ui_screen_messages_screen_init(void);
extern lv_obj_t *ui_screen_clock;
void ui_screen_clock_screen_init(void);
extern lv_obj_t *ui_screen_settings;
void ui_screen_settings_screen_init(void);


void ui_init(void);

#ifdef __cplusplus
}
#endif

#endif // UI_H