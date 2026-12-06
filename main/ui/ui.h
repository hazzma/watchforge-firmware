#ifndef UI_H
#define UI_H

#ifdef __cplusplus
extern "C" {
#endif

#include "lvgl.h"

// Fallback symbol macros for standard LVGL v8
#ifndef LV_SYMBOL_SEARCH
#define LV_SYMBOL_SEARCH "ï" /* FontAwesome search glyph */
#endif

// Custom Font definitions
LV_FONT_DECLARE(ui_font_montserrat_24);
LV_FONT_DECLARE(ui_font_montserrat_96);
LV_FONT_DECLARE(ui_font_montserrat_48);


// Image Asset declarations
LV_IMG_DECLARE(ui_img_cmf_pill_steps_ico);
LV_IMG_DECLARE(ui_img_cmf_pill_batt_ico);
LV_IMG_DECLARE(ui_img_cmf_home_hr_ico);
LV_IMG_DECLARE(ui_img_cmf_home_wx_ico);
LV_IMG_DECLARE(ui_img_cmf_notif_c1_ico);
LV_IMG_DECLARE(ui_img_cmf_notif_c2_ico);
LV_IMG_DECLARE(ui_img_cmf_cc_wifi_ind);
LV_IMG_DECLARE(ui_img_cmf_cc_bt_ind);
LV_IMG_DECLARE(ui_img_cmf_utl_sw_ico);
LV_IMG_DECLARE(ui_img_cmf_utl_tm_ico);
LV_IMG_DECLARE(ui_img_cmf_hl_hr_ico);
LV_IMG_DECLARE(ui_img_cmf_set_wifi_ico);
LV_IMG_DECLARE(ui_img_cmf_set_bt_ico);
LV_IMG_DECLARE(ui_img_cmf_set_disp_ico);
LV_IMG_DECLARE(ui_img_cmf_set_alarm_ico);
LV_IMG_DECLARE(ui_img_cmf_set_about_ico);


// Animation & Helper declarations
// Screen Transition Animation Helpers
void _ui_screen_change(lv_obj_t ** target, lv_scr_load_anim_t fademode, int spd, int delay, void (*target_init)(void));
void _ui_screen_delete(lv_obj_t ** target);

// Event Callback declarations
void ui_event_cmf_cc_settings(lv_event_t * e);
void ui_tileview_control_gesture_cb_scr_cmfpro_main(lv_event_t * e);
void ui_tileview_control_dismiss_cb_scr_cmfpro_main(lv_event_t * e);
void ui_tileview_scroll_cb_scr_cmfpro_main(lv_event_t * e);
void ui_event_cmf_set_back(lv_event_t * e);
void ui_event_cmf_set_wifi_row(lv_event_t * e);
void ui_event_cmf_set_alarm_row(lv_event_t * e);
void ui_event_cmf_set_about_row(lv_event_t * e);
void ui_event_scr_cmfpro_settings_screen(lv_event_t * e);
void ui_event_cmf_abt_back(lv_event_t * e);
void ui_event_scr_cmfpro_about_screen(lv_event_t * e);
void ui_event_cmf_alm_back(lv_event_t * e);
void ui_event_scr_cmfpro_alarm_screen(lv_event_t * e);
void ui_event_cmf_kb_back(lv_event_t * e);
void ui_event_focus_cmf_kb_textarea(lv_event_t * e);
void ui_event_scr_cmfpro_keyboard_screen(lv_event_t * e);

// Screen definitions
extern lv_obj_t *ui_scr_cmfpro_main;
void ui_scr_cmfpro_main_screen_init(void);
extern lv_obj_t *ui_scr_cmfpro_main_tileview;
extern lv_obj_t *ui_scr_cmfpro_main_tile_1_1;
extern lv_obj_t *ui_scr_cmfpro_main_tile_1_0;
extern lv_obj_t *ui_scr_cmfpro_main_tile_1_2;
extern lv_obj_t *ui_scr_cmfpro_main_tile_0_1;
extern lv_obj_t *ui_scr_cmfpro_main_tile_2_1;
extern lv_obj_t *ui_scr_cmfpro_main_tile_3_1;
extern lv_obj_t *ui_scr_cmfpro_main_tile_4_1;
extern lv_obj_t *ui_cmf_home_dot;
extern lv_obj_t *ui_cmf_notif_hdr;
extern lv_obj_t *ui_cmf_cc_batt;
extern lv_obj_t *ui_cmf_utl_hdr;
extern lv_obj_t *ui_cmf_act_hdr;
extern lv_obj_t *ui_cmf_vm_hdr;
extern lv_obj_t *ui_cmf_hl_hdr;
extern lv_obj_t *ui_cmf_utl_sw;
extern lv_obj_t *ui_cmf_hl_hr_card;
extern lv_obj_t *ui_cmf_home_date;
extern lv_obj_t *ui_cmf_notif_badge;
extern lv_obj_t *ui_cmf_cc_wifi_ind;
extern lv_obj_t *ui_cmf_act_arc;
extern lv_obj_t *ui_cmf_vm_timer;
extern lv_obj_t *ui_cmf_pill_phone;
extern lv_obj_t *ui_cmf_notif_c1;
extern lv_obj_t *ui_cmf_vm_b1;
extern lv_obj_t *ui_cmf_cc_bt_ind;
extern lv_obj_t *ui_cmf_utl_sw_ico;
extern lv_obj_t *ui_cmf_act_steps;
extern lv_obj_t *ui_cmf_hl_bpm_val;
extern lv_obj_t *ui_cmf_pill_phone_dot;
extern lv_obj_t *ui_cmf_vm_b2;
extern lv_obj_t *ui_cmf_notif_c1_ico;
extern lv_obj_t *ui_cmf_cc_wifi;
extern lv_obj_t *ui_cmf_utl_sw_lbl;
extern lv_obj_t *ui_cmf_act_goal;
extern lv_obj_t *ui_cmf_hl_bpm_unit;
extern lv_obj_t *ui_cmf_utl_tm;
extern lv_obj_t *ui_cmf_act_dist_card;
extern lv_obj_t *ui_cmf_vm_b3;
extern lv_obj_t *ui_cmf_pill_phone_txt;
extern lv_obj_t *ui_cmf_notif_c1_meta;
extern lv_obj_t *ui_cmf_cc_bt;
extern lv_obj_t *ui_cmf_hl_hr_ico;
extern lv_obj_t *ui_cmf_vm_b4;
extern lv_obj_t *ui_cmf_hl_p1;
extern lv_obj_t *ui_cmf_home_hour;
extern lv_obj_t *ui_cmf_notif_c1_title;
extern lv_obj_t *ui_cmf_cc_dnd;
extern lv_obj_t *ui_cmf_utl_tm_ico;
extern lv_obj_t *ui_cmf_act_dist_val;
extern lv_obj_t *ui_cmf_vm_b5;
extern lv_obj_t *ui_cmf_hl_p2;
extern lv_obj_t *ui_cmf_home_ampm;
extern lv_obj_t *ui_cmf_notif_c1_body;
extern lv_obj_t *ui_cmf_cc_raise;
extern lv_obj_t *ui_cmf_utl_tm_lbl;
extern lv_obj_t *ui_cmf_act_dist_lbl;
extern lv_obj_t *ui_cmf_notif_c2;
extern lv_obj_t *ui_cmf_utl_media;
extern lv_obj_t *ui_cmf_act_burn_card;
extern lv_obj_t *ui_cmf_vm_b6;
extern lv_obj_t *ui_cmf_hl_p3;
extern lv_obj_t *ui_cmf_home_min;
extern lv_obj_t *ui_cmf_cc_limit;
extern lv_obj_t *ui_cmf_vm_b7;
extern lv_obj_t *ui_cmf_hl_p4;
extern lv_obj_t *ui_cmf_home_sec;
extern lv_obj_t *ui_cmf_notif_c2_ico;
extern lv_obj_t *ui_cmf_cc_settings;
extern lv_obj_t *ui_cmf_utl_track;
extern lv_obj_t *ui_cmf_act_burn_val;
extern lv_obj_t *ui_cmf_vm_b8;
extern lv_obj_t *ui_cmf_hl_p5;
extern lv_obj_t *ui_cmf_home_seclbl;
extern lv_obj_t *ui_cmf_notif_c2_meta;
extern lv_obj_t *ui_cmf_cc_bright;
extern lv_obj_t *ui_cmf_utl_artist;
extern lv_obj_t *ui_cmf_act_burn_lbl;
extern lv_obj_t *ui_cmf_pill_steps;
extern lv_obj_t *ui_cmf_vm_b9;
extern lv_obj_t *ui_cmf_hl_p6;
extern lv_obj_t *ui_cmf_notif_c2_title;
extern lv_obj_t *ui_cmf_utl_prev;
extern lv_obj_t *ui_cmf_act_motion_btn;
extern lv_obj_t *ui_cmf_hl_p7;
extern lv_obj_t *ui_cmf_pill_steps_arc;
extern lv_obj_t *ui_cmf_notif_c2_body;
extern lv_obj_t *ui_cmf_utl_play;
extern lv_obj_t *ui_cmf_vm_rec_btn;
extern lv_obj_t *ui_cmf_vm_card;
extern lv_obj_t *ui_cmf_pill_steps_ico;
extern lv_obj_t *ui_cmf_notif_clear;
extern lv_obj_t *ui_cmf_utl_next;
extern lv_obj_t *ui_cmf_hl_hr_sub;
extern lv_obj_t *ui_cmf_hl_spo2_card;
extern lv_obj_t *ui_cmf_pill_steps_val;
extern lv_obj_t *ui_cmf_vm_name;
extern lv_obj_t *ui_cmf_pill_steps_lbl;
extern lv_obj_t *ui_cmf_vm_dur;
extern lv_obj_t *ui_cmf_hl_spo2_lbl;
extern lv_obj_t *ui_cmf_pill_batt;
extern lv_obj_t *ui_cmf_vm_play_btn;
extern lv_obj_t *ui_cmf_hl_spo2_val;
extern lv_obj_t *ui_cmf_hl_spo2_dot;
extern lv_obj_t *ui_cmf_pill_batt_arc;
extern lv_obj_t *ui_cmf_pill_batt_ico;
extern lv_obj_t *ui_cmf_hl_spo2_st;
extern lv_obj_t *ui_cmf_pill_batt_val;
extern lv_obj_t *ui_cmf_hl_measure;
extern lv_obj_t *ui_cmf_pill_batt_lbl;
extern lv_obj_t *ui_cmf_home_horizon;
extern lv_obj_t *ui_cmf_home_hr_ico;
extern lv_obj_t *ui_cmf_home_hr_val;
extern lv_obj_t *ui_cmf_home_div;
extern lv_obj_t *ui_cmf_home_wx_ico;
extern lv_obj_t *ui_cmf_home_wx_val;
extern lv_obj_t *ui_scr_cmfpro_settings;
void ui_scr_cmfpro_settings_screen_init(void);
extern lv_obj_t *ui_cmf_set_back;
extern lv_obj_t *ui_cmf_set_hdr;
extern lv_obj_t *ui_cmf_set_s1;
extern lv_obj_t *ui_cmf_set_wifi_row;
extern lv_obj_t *ui_cmf_set_wifi_ico;
extern lv_obj_t *ui_cmf_set_wifi_t;
extern lv_obj_t *ui_cmf_set_wifi_v;
extern lv_obj_t *ui_cmf_set_bt_row;
extern lv_obj_t *ui_cmf_set_bt_ico;
extern lv_obj_t *ui_cmf_set_bt_t;
extern lv_obj_t *ui_cmf_set_bt_v;
extern lv_obj_t *ui_cmf_set_s2;
extern lv_obj_t *ui_cmf_set_disp_row;
extern lv_obj_t *ui_cmf_set_disp_ico;
extern lv_obj_t *ui_cmf_set_disp_t;
extern lv_obj_t *ui_cmf_set_disp_v;
extern lv_obj_t *ui_cmf_set_alarm_row;
extern lv_obj_t *ui_cmf_set_alarm_ico;
extern lv_obj_t *ui_cmf_set_alarm_t;
extern lv_obj_t *ui_cmf_set_alarm_v;
extern lv_obj_t *ui_cmf_set_about_row;
extern lv_obj_t *ui_cmf_set_about_ico;
extern lv_obj_t *ui_cmf_set_about_t;
extern lv_obj_t *ui_cmf_set_about_v;
extern lv_obj_t *ui_scr_cmfpro_about;
void ui_scr_cmfpro_about_screen_init(void);
extern lv_obj_t *ui_cmf_abt_back;
extern lv_obj_t *ui_cmf_abt_hdr;
extern lv_obj_t *ui_cmf_abt_hero;
extern lv_obj_t *ui_cmf_abt_os;
extern lv_obj_t *ui_cmf_abt_ver;
extern lv_obj_t *ui_cmf_abt_hk;
extern lv_obj_t *ui_cmf_abt_specs;
extern lv_obj_t *ui_cmf_abt_mcu_k;
extern lv_obj_t *ui_cmf_abt_mcu_v;
extern lv_obj_t *ui_cmf_abt_mem_k;
extern lv_obj_t *ui_cmf_abt_mem_v;
extern lv_obj_t *ui_cmf_abt_ram_k;
extern lv_obj_t *ui_cmf_abt_ram_v;
extern lv_obj_t *ui_cmf_abt_reboot;
extern lv_obj_t *ui_cmf_abt_sleep;
extern lv_obj_t *ui_scr_cmfpro_alarm;
void ui_scr_cmfpro_alarm_screen_init(void);
extern lv_obj_t *ui_cmf_alm_back;
extern lv_obj_t *ui_cmf_alm_hdr;
extern lv_obj_t *ui_cmf_alm_c1;
extern lv_obj_t *ui_cmf_alm_t1;
extern lv_obj_t *ui_cmf_alm_d1;
extern lv_obj_t *ui_cmf_alm_sw1;
extern lv_obj_t *ui_cmf_alm_c2;
extern lv_obj_t *ui_cmf_alm_t2;
extern lv_obj_t *ui_cmf_alm_d2;
extern lv_obj_t *ui_cmf_alm_sw2;
extern lv_obj_t *ui_cmf_alm_add;
extern lv_obj_t *ui_scr_cmfpro_keyboard;
void ui_scr_cmfpro_keyboard_screen_init(void);
extern lv_obj_t *ui_cmf_kb_back;
extern lv_obj_t *ui_cmf_kb_hdr;
extern lv_obj_t *ui_cmf_kb_textarea;
extern lv_obj_t *ui_cmf_kb_widget;


void ui_init(void);

#ifdef __cplusplus
}
#endif

#endif // UI_H