#include "ui.h"

// Font mappings
#define ui_font_montserrat_24 lv_font_montserrat_24
#define ui_font_montserrat_48 lv_font_montserrat_48
#define ui_font_montserrat_28 ui_font_montserrat_24
#define ui_font_montserrat_22 ui_font_montserrat_24
#define ui_font_montserrat_26 ui_font_montserrat_24
#define ui_font_montserrat_38 ui_font_montserrat_48
#define ui_font_montserrat_32 ui_font_montserrat_24
#define ui_font_montserrat_36 ui_font_montserrat_48


// Event Callback Forward Declarations
void ui_event_cmf_cc_settings(lv_event_t * e);
void ui_tileview_control_gesture_cb_scr_cmfpro_main(lv_event_t * e);
void ui_tileview_control_dismiss_cb_scr_cmfpro_main(lv_event_t * e);
void ui_home_wallpaper_scroll_cb_scr_cmfpro_main(lv_event_t * e);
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

// Globals
lv_obj_t *ui_scr_cmfpro_main = NULL;
lv_obj_t *ui_scr_cmfpro_main_tileview = NULL;
lv_obj_t *ui_scr_cmfpro_main_home_wallpaper = NULL;
lv_obj_t *ui_scr_cmfpro_main_tile_1_1 = NULL;
lv_obj_t *ui_scr_cmfpro_main_tile_1_0 = NULL;
lv_obj_t *ui_scr_cmfpro_main_tile_1_2 = NULL;
lv_obj_t *ui_scr_cmfpro_main_tile_0_1 = NULL;
lv_obj_t *ui_scr_cmfpro_main_tile_2_1 = NULL;
lv_obj_t *ui_scr_cmfpro_main_tile_3_1 = NULL;
lv_obj_t *ui_scr_cmfpro_main_tile_4_1 = NULL;
lv_obj_t *ui_cmf_home_clock;
lv_obj_t *ui_cmf_notif_hdr;
lv_obj_t *ui_cmf_cc_batt;
lv_obj_t *ui_cmf_utl_hdr;
lv_obj_t *ui_cmf_act_hdr;
lv_obj_t *ui_cmf_vm_hdr;
lv_obj_t *ui_cmf_hl_hdr;
lv_obj_t *ui_cmf_utl_sw;
lv_obj_t *ui_cmf_hl_hr_card;
lv_obj_t *ui_cmf_home_date;
lv_obj_t *ui_cmf_notif_badge;
lv_obj_t *ui_cmf_cc_wifi_ind;
lv_obj_t *ui_cmf_act_arc;
lv_obj_t *ui_cmf_vm_timer;
lv_obj_t *ui_cmf_pill_steps;
lv_obj_t *ui_cmf_notif_c1;
lv_obj_t *ui_cmf_vm_b1;
lv_obj_t *ui_cmf_cc_bt_ind;
lv_obj_t *ui_cmf_utl_sw_ico;
lv_obj_t *ui_cmf_act_steps;
lv_obj_t *ui_cmf_hl_bpm_val;
lv_obj_t *ui_cmf_vm_b2;
lv_obj_t *ui_cmf_pill_steps_ico;
lv_obj_t *ui_cmf_notif_c1_ico;
lv_obj_t *ui_cmf_cc_wifi;
lv_obj_t *ui_cmf_utl_sw_lbl;
lv_obj_t *ui_cmf_act_goal;
lv_obj_t *ui_cmf_hl_bpm_unit;
lv_obj_t *ui_cmf_utl_tm;
lv_obj_t *ui_cmf_act_dist_card;
lv_obj_t *ui_cmf_vm_b3;
lv_obj_t *ui_cmf_pill_steps_val;
lv_obj_t *ui_cmf_notif_c1_meta;
lv_obj_t *ui_cmf_cc_bt;
lv_obj_t *ui_cmf_hl_hr_ico;
lv_obj_t *ui_cmf_pill_batt;
lv_obj_t *ui_cmf_vm_b4;
lv_obj_t *ui_cmf_hl_p1;
lv_obj_t *ui_cmf_notif_c1_title;
lv_obj_t *ui_cmf_cc_dnd;
lv_obj_t *ui_cmf_utl_tm_ico;
lv_obj_t *ui_cmf_act_dist_val;
lv_obj_t *ui_cmf_vm_b5;
lv_obj_t *ui_cmf_hl_p2;
lv_obj_t *ui_cmf_pill_batt_ico;
lv_obj_t *ui_cmf_notif_c1_body;
lv_obj_t *ui_cmf_cc_raise;
lv_obj_t *ui_cmf_utl_tm_lbl;
lv_obj_t *ui_cmf_act_dist_lbl;
lv_obj_t *ui_cmf_notif_c2;
lv_obj_t *ui_cmf_utl_media;
lv_obj_t *ui_cmf_act_burn_card;
lv_obj_t *ui_cmf_vm_b6;
lv_obj_t *ui_cmf_hl_p3;
lv_obj_t *ui_cmf_pill_batt_val;
lv_obj_t *ui_cmf_cc_limit;
lv_obj_t *ui_cmf_pill_phone;
lv_obj_t *ui_cmf_vm_b7;
lv_obj_t *ui_cmf_hl_p4;
lv_obj_t *ui_cmf_notif_c2_ico;
lv_obj_t *ui_cmf_cc_settings;
lv_obj_t *ui_cmf_utl_track;
lv_obj_t *ui_cmf_act_burn_val;
lv_obj_t *ui_cmf_pill_phone_dot;
lv_obj_t *ui_cmf_vm_b8;
lv_obj_t *ui_cmf_hl_p5;
lv_obj_t *ui_cmf_notif_c2_meta;
lv_obj_t *ui_cmf_cc_bright;
lv_obj_t *ui_cmf_utl_artist;
lv_obj_t *ui_cmf_act_burn_lbl;
lv_obj_t *ui_cmf_vm_b9;
lv_obj_t *ui_cmf_hl_p6;
lv_obj_t *ui_cmf_pill_phone_txt;
lv_obj_t *ui_cmf_notif_c2_title;
lv_obj_t *ui_cmf_utl_prev;
lv_obj_t *ui_cmf_act_motion_btn;
lv_obj_t *ui_cmf_hl_p7;
lv_obj_t *ui_cmf_notif_c2_body;
lv_obj_t *ui_cmf_utl_play;
lv_obj_t *ui_cmf_vm_rec_btn;
lv_obj_t *ui_cmf_vm_card;
lv_obj_t *ui_cmf_notif_clear;
lv_obj_t *ui_cmf_utl_next;
lv_obj_t *ui_cmf_hl_hr_sub;
lv_obj_t *ui_cmf_hl_spo2_card;
lv_obj_t *ui_cmf_vm_name;
lv_obj_t *ui_cmf_vm_dur;
lv_obj_t *ui_cmf_hl_spo2_lbl;
lv_obj_t *ui_cmf_vm_play_btn;
lv_obj_t *ui_cmf_hl_spo2_val;
lv_obj_t *ui_cmf_hl_spo2_dot;
lv_obj_t *ui_cmf_hl_spo2_st;
lv_obj_t *ui_cmf_hl_measure;

void ui_scr_cmfpro_main_screen_init(void) {
    ui_scr_cmfpro_main = lv_obj_create(NULL);
    lv_obj_clear_flag(ui_scr_cmfpro_main, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_scr_cmfpro_main, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_scr_cmfpro_main, 255, LV_PART_MAIN);

    lv_obj_t *parent = ui_scr_cmfpro_main;

    ui_scr_cmfpro_main_tileview = lv_tileview_create(ui_scr_cmfpro_main);
    lv_obj_set_size(ui_scr_cmfpro_main_tileview, LV_PCT(100), LV_PCT(100));
    lv_obj_set_style_bg_opa(ui_scr_cmfpro_main_tileview, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_clear_flag(ui_scr_cmfpro_main_tileview, LV_OBJ_FLAG_GESTURE_BUBBLE);
    lv_obj_set_scrollbar_mode(ui_scr_cmfpro_main_tileview, LV_SCROLLBAR_MODE_OFF);

    // Page: Home Watchface (grid 0, 0) → col=1, row=1
    ui_scr_cmfpro_main_tile_1_1 = lv_tileview_add_tile(ui_scr_cmfpro_main_tileview, 1, 1, LV_DIR_HOR | LV_DIR_VER);
    lv_obj_clear_flag(ui_scr_cmfpro_main_tile_1_1, LV_OBJ_FLAG_SCROLLABLE);
    parent = ui_scr_cmfpro_main_tile_1_1;
    // Hybrid AMOLED Wallpaper: Home-only image object with pure black base for fade-to-black
    lv_obj_set_style_bg_color(ui_scr_cmfpro_main_tile_1_1, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_scr_cmfpro_main_tile_1_1, LV_OPA_COVER, LV_PART_MAIN);
    ui_scr_cmfpro_main_home_wallpaper = lv_img_create(ui_scr_cmfpro_main_tile_1_1);
    lv_img_set_src(ui_scr_cmfpro_main_home_wallpaper, &ui_koloro_1716820713807);
    lv_obj_set_pos(ui_scr_cmfpro_main_home_wallpaper, 0, 0);
    lv_obj_clear_flag(ui_scr_cmfpro_main_home_wallpaper, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_move_background(ui_scr_cmfpro_main_home_wallpaper);

    ui_cmf_home_clock = lv_label_create(parent);
    lv_obj_clear_flag(ui_cmf_home_clock, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_home_clock, "10:09");
    lv_obj_set_style_text_color(ui_cmf_home_clock, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_home_clock, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_home_clock, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_home_clock, &ui_font_montserrat_72, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_home_clock, 362);
    lv_obj_set_height(ui_cmf_home_clock, 88);
    lv_obj_set_pos(ui_cmf_home_clock, 24, 120);
    ui_cmf_home_date = lv_label_create(parent);
    lv_obj_clear_flag(ui_cmf_home_date, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_home_date, "WED 15 JUL");
    lv_obj_set_style_text_color(ui_cmf_home_date, lv_color_hex(0x8E8E93), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_home_date, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_home_date, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_home_date, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_home_date, 362);
    lv_obj_set_height(ui_cmf_home_date, 32);
    lv_obj_set_pos(ui_cmf_home_date, 24, 218);
    ui_cmf_pill_steps = lv_obj_create(parent);
    lv_obj_clear_flag(ui_cmf_pill_steps, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(ui_cmf_pill_steps, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_bg_color(ui_cmf_pill_steps, lv_color_hex(0x141416), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_pill_steps, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_pill_steps, 0, LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_cmf_pill_steps, lv_color_hex(0x2C2C30), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_cmf_pill_steps, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_pill_steps, 999, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_pill_steps, 178);
    lv_obj_set_height(ui_cmf_pill_steps, 80);
    lv_obj_set_pos(ui_cmf_pill_steps, 20, 290);
    ui_cmf_pill_steps_ico = lv_img_create(parent);
    lv_img_set_src(ui_cmf_pill_steps_ico, &ui_img_cmf_pill_steps_ico);
    lv_obj_set_width(ui_cmf_pill_steps_ico, 28);
    lv_obj_set_height(ui_cmf_pill_steps_ico, 28);
    lv_obj_set_pos(ui_cmf_pill_steps_ico, 36, 316);
    ui_cmf_pill_steps_val = lv_label_create(ui_cmf_pill_steps);
    lv_obj_clear_flag(ui_cmf_pill_steps_val, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_pill_steps_val, "8,420");
    lv_obj_set_style_text_color(ui_cmf_pill_steps_val, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_pill_steps_val, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_pill_steps_val, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_pill_steps_val, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_pill_steps_val, 110);
    lv_obj_set_height(ui_cmf_pill_steps_val, 32);
    lv_obj_set_pos(ui_cmf_pill_steps_val, 54, 24);
    ui_cmf_pill_batt = lv_obj_create(parent);
    lv_obj_clear_flag(ui_cmf_pill_batt, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(ui_cmf_pill_batt, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_bg_color(ui_cmf_pill_batt, lv_color_hex(0x141416), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_pill_batt, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_pill_batt, 0, LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_cmf_pill_batt, lv_color_hex(0x2C2C30), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_cmf_pill_batt, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_pill_batt, 999, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_pill_batt, 178);
    lv_obj_set_height(ui_cmf_pill_batt, 80);
    lv_obj_set_pos(ui_cmf_pill_batt, 212, 290);
    ui_cmf_pill_batt_ico = lv_img_create(parent);
    lv_img_set_src(ui_cmf_pill_batt_ico, &ui_img_cmf_pill_batt_ico);
    lv_obj_set_width(ui_cmf_pill_batt_ico, 28);
    lv_obj_set_height(ui_cmf_pill_batt_ico, 28);
    lv_obj_set_pos(ui_cmf_pill_batt_ico, 228, 316);
    ui_cmf_pill_batt_val = lv_label_create(ui_cmf_pill_batt);
    lv_obj_clear_flag(ui_cmf_pill_batt_val, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_pill_batt_val, "88%");
    lv_obj_set_style_text_color(ui_cmf_pill_batt_val, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_pill_batt_val, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_pill_batt_val, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_pill_batt_val, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_pill_batt_val, 100);
    lv_obj_set_height(ui_cmf_pill_batt_val, 32);
    lv_obj_set_pos(ui_cmf_pill_batt_val, 56, 24);
    ui_cmf_pill_phone = lv_obj_create(parent);
    lv_obj_clear_flag(ui_cmf_pill_phone, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(ui_cmf_pill_phone, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_bg_color(ui_cmf_pill_phone, lv_color_hex(0x141416), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_pill_phone, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_pill_phone, 0, LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_cmf_pill_phone, lv_color_hex(0x2C2C30), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_cmf_pill_phone, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_pill_phone, 999, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_pill_phone, 200);
    lv_obj_set_height(ui_cmf_pill_phone, 80);
    lv_obj_set_pos(ui_cmf_pill_phone, 104, 384);
    ui_cmf_pill_phone_dot = lv_obj_create(parent);
    lv_obj_clear_flag(ui_cmf_pill_phone_dot, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(ui_cmf_pill_phone_dot, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_bg_color(ui_cmf_pill_phone_dot, lv_color_hex(0x30D158), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_pill_phone_dot, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_pill_phone_dot, 0, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_cmf_pill_phone_dot, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_pill_phone_dot, 0, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_pill_phone_dot, 14);
    lv_obj_set_height(ui_cmf_pill_phone_dot, 14);
    lv_obj_set_pos(ui_cmf_pill_phone_dot, 132, 416);
    ui_cmf_pill_phone_txt = lv_label_create(ui_cmf_pill_phone);
    lv_obj_clear_flag(ui_cmf_pill_phone_txt, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_pill_phone_txt, "Phone");
    lv_obj_set_style_text_color(ui_cmf_pill_phone_txt, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_pill_phone_txt, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_pill_phone_txt, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_pill_phone_txt, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_pill_phone_txt, 120);
    lv_obj_set_height(ui_cmf_pill_phone_txt, 32);
    lv_obj_set_pos(ui_cmf_pill_phone_txt, 54, 24);
    // Page: Notification Shade (grid 0, -1) → col=1, row=0
    ui_scr_cmfpro_main_tile_1_0 = lv_tileview_add_tile(ui_scr_cmfpro_main_tileview, 1, 0, LV_DIR_VER);
    lv_obj_clear_flag(ui_scr_cmfpro_main_tile_1_0, LV_OBJ_FLAG_SCROLLABLE);
    parent = ui_scr_cmfpro_main_tile_1_0;
    ui_cmf_notif_hdr = lv_label_create(parent);
    lv_obj_clear_flag(ui_cmf_notif_hdr, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_notif_hdr, "ALERTS");
    lv_obj_set_style_text_color(ui_cmf_notif_hdr, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_notif_hdr, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_notif_hdr, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_notif_hdr, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_notif_hdr, 220);
    lv_obj_set_height(ui_cmf_notif_hdr, 36);
    lv_obj_set_pos(ui_cmf_notif_hdr, 20, 32);
    ui_cmf_notif_badge = lv_btn_create(parent);
    lv_obj_add_flag(ui_cmf_notif_badge, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_cmf_notif_badge, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_cmf_notif_badge, lv_color_hex(0xFF4F00), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_notif_badge, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_notif_badge, 999, LV_PART_MAIN);
    lv_obj_t *ui_cmf_notif_badge_label = lv_label_create(ui_cmf_notif_badge);
    lv_obj_add_flag(ui_cmf_notif_badge_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_cmf_notif_badge_label, "3");
    lv_obj_set_style_text_color(ui_cmf_notif_badge_label, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_center(ui_cmf_notif_badge_label);
    lv_obj_set_width(ui_cmf_notif_badge, 68);
    lv_obj_set_height(ui_cmf_notif_badge, 42);
    lv_obj_set_pos(ui_cmf_notif_badge, 322, 28);
    ui_cmf_notif_c1 = lv_obj_create(parent);
    lv_obj_clear_flag(ui_cmf_notif_c1, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(ui_cmf_notif_c1, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_bg_color(ui_cmf_notif_c1, lv_color_hex(0x141416), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_notif_c1, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_notif_c1, 0, LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_cmf_notif_c1, lv_color_hex(0x2C2C30), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_cmf_notif_c1, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_notif_c1, 8, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_notif_c1, 378);
    lv_obj_set_height(ui_cmf_notif_c1, 134);
    lv_obj_set_pos(ui_cmf_notif_c1, 16, 88);
    ui_cmf_notif_c1_ico = lv_img_create(parent);
    lv_img_set_src(ui_cmf_notif_c1_ico, &ui_img_cmf_notif_c1_ico);
    lv_obj_set_width(ui_cmf_notif_c1_ico, 26);
    lv_obj_set_height(ui_cmf_notif_c1_ico, 26);
    lv_obj_set_pos(ui_cmf_notif_c1_ico, 32, 104);
    ui_cmf_notif_c1_meta = lv_label_create(ui_cmf_notif_c1);
    lv_obj_clear_flag(ui_cmf_notif_c1_meta, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_notif_c1_meta, "Alex - 2m");
    lv_obj_set_style_text_color(ui_cmf_notif_c1_meta, lv_color_hex(0x8E8E93), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_notif_c1_meta, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_notif_c1_meta, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_notif_c1_meta, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_notif_c1_meta, 290);
    lv_obj_set_height(ui_cmf_notif_c1_meta, 28);
    lv_obj_set_pos(ui_cmf_notif_c1_meta, 52, 14);
    ui_cmf_notif_c1_title = lv_label_create(ui_cmf_notif_c1);
    lv_obj_clear_flag(ui_cmf_notif_c1_title, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_notif_c1_title, "Lunch at 12?");
    lv_obj_set_style_text_color(ui_cmf_notif_c1_title, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_notif_c1_title, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_notif_c1_title, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_notif_c1_title, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_notif_c1_title, 340);
    lv_obj_set_height(ui_cmf_notif_c1_title, 34);
    lv_obj_set_pos(ui_cmf_notif_c1_title, 16, 48);
    ui_cmf_notif_c1_body = lv_label_create(ui_cmf_notif_c1);
    lv_obj_clear_flag(ui_cmf_notif_c1_body, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_notif_c1_body, "Meet at lobby...");
    lv_obj_set_style_text_color(ui_cmf_notif_c1_body, lv_color_hex(0x8E8E93), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_notif_c1_body, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_notif_c1_body, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_notif_c1_body, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_notif_c1_body, 340);
    lv_obj_set_height(ui_cmf_notif_c1_body, 28);
    lv_obj_set_pos(ui_cmf_notif_c1_body, 16, 86);
    ui_cmf_notif_c2 = lv_obj_create(parent);
    lv_obj_clear_flag(ui_cmf_notif_c2, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(ui_cmf_notif_c2, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_bg_color(ui_cmf_notif_c2, lv_color_hex(0x141416), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_notif_c2, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_notif_c2, 0, LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_cmf_notif_c2, lv_color_hex(0x2C2C30), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_cmf_notif_c2, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_notif_c2, 8, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_notif_c2, 378);
    lv_obj_set_height(ui_cmf_notif_c2, 134);
    lv_obj_set_pos(ui_cmf_notif_c2, 16, 234);
    ui_cmf_notif_c2_ico = lv_img_create(parent);
    lv_img_set_src(ui_cmf_notif_c2_ico, &ui_img_cmf_notif_c2_ico);
    lv_obj_set_width(ui_cmf_notif_c2_ico, 26);
    lv_obj_set_height(ui_cmf_notif_c2_ico, 26);
    lv_obj_set_pos(ui_cmf_notif_c2_ico, 32, 250);
    ui_cmf_notif_c2_meta = lv_label_create(ui_cmf_notif_c2);
    lv_obj_clear_flag(ui_cmf_notif_c2_meta, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_notif_c2_meta, "Work - 18m");
    lv_obj_set_style_text_color(ui_cmf_notif_c2_meta, lv_color_hex(0x8E8E93), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_notif_c2_meta, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_notif_c2_meta, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_notif_c2_meta, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_notif_c2_meta, 290);
    lv_obj_set_height(ui_cmf_notif_c2_meta, 28);
    lv_obj_set_pos(ui_cmf_notif_c2_meta, 52, 14);
    ui_cmf_notif_c2_title = lv_label_create(ui_cmf_notif_c2);
    lv_obj_clear_flag(ui_cmf_notif_c2_title, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_notif_c2_title, "Design Review");
    lv_obj_set_style_text_color(ui_cmf_notif_c2_title, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_notif_c2_title, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_notif_c2_title, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_notif_c2_title, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_notif_c2_title, 340);
    lv_obj_set_height(ui_cmf_notif_c2_title, 34);
    lv_obj_set_pos(ui_cmf_notif_c2_title, 16, 48);
    ui_cmf_notif_c2_body = lv_label_create(ui_cmf_notif_c2);
    lv_obj_clear_flag(ui_cmf_notif_c2_body, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_notif_c2_body, "Slides ready");
    lv_obj_set_style_text_color(ui_cmf_notif_c2_body, lv_color_hex(0x8E8E93), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_notif_c2_body, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_notif_c2_body, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_notif_c2_body, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_notif_c2_body, 340);
    lv_obj_set_height(ui_cmf_notif_c2_body, 28);
    lv_obj_set_pos(ui_cmf_notif_c2_body, 16, 86);
    ui_cmf_notif_clear = lv_btn_create(parent);
    lv_obj_add_flag(ui_cmf_notif_clear, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_cmf_notif_clear, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_cmf_notif_clear, lv_color_hex(0x1E1E22), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_notif_clear, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_notif_clear, 999, LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_cmf_notif_clear, lv_color_hex(0x2C2C30), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_cmf_notif_clear, 1, LV_PART_MAIN);
    lv_obj_t *ui_cmf_notif_clear_label = lv_label_create(ui_cmf_notif_clear);
    lv_obj_add_flag(ui_cmf_notif_clear_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_cmf_notif_clear_label, "CLEAR ALL");
    lv_obj_set_style_text_color(ui_cmf_notif_clear_label, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_center(ui_cmf_notif_clear_label);
    lv_obj_set_width(ui_cmf_notif_clear, 378);
    lv_obj_set_height(ui_cmf_notif_clear, 82);
    lv_obj_set_pos(ui_cmf_notif_clear, 16, 384);
    // Page: Control Center (grid 0, 1) → col=1, row=2
    ui_scr_cmfpro_main_tile_1_2 = lv_tileview_add_tile(ui_scr_cmfpro_main_tileview, 1, 2, LV_DIR_VER);
    lv_obj_clear_flag(ui_scr_cmfpro_main_tile_1_2, LV_OBJ_FLAG_SCROLLABLE);
    parent = ui_scr_cmfpro_main_tile_1_2;
    ui_cmf_cc_batt = lv_label_create(parent);
    lv_obj_clear_flag(ui_cmf_cc_batt, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_cc_batt, "88% CHG");
    lv_obj_set_style_text_color(ui_cmf_cc_batt, lv_color_hex(0x30D158), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_cc_batt, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_cc_batt, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_cc_batt, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_cc_batt, 160);
    lv_obj_set_height(ui_cmf_cc_batt, 30);
    lv_obj_set_pos(ui_cmf_cc_batt, 24, 28);
    ui_cmf_cc_wifi_ind = lv_img_create(parent);
    lv_img_set_src(ui_cmf_cc_wifi_ind, &ui_img_cmf_cc_wifi_ind);
    lv_obj_set_width(ui_cmf_cc_wifi_ind, 26);
    lv_obj_set_height(ui_cmf_cc_wifi_ind, 26);
    lv_obj_set_pos(ui_cmf_cc_wifi_ind, 316, 28);
    ui_cmf_cc_bt_ind = lv_img_create(parent);
    lv_img_set_src(ui_cmf_cc_bt_ind, &ui_img_cmf_cc_bt_ind);
    lv_obj_set_width(ui_cmf_cc_bt_ind, 26);
    lv_obj_set_height(ui_cmf_cc_bt_ind, 26);
    lv_obj_set_pos(ui_cmf_cc_bt_ind, 354, 28);
    ui_cmf_cc_wifi = lv_btn_create(parent);
    lv_obj_add_flag(ui_cmf_cc_wifi, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_cmf_cc_wifi, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_cmf_cc_wifi, lv_color_hex(0xFF4F00), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_cc_wifi, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_cc_wifi, 24, LV_PART_MAIN);
    lv_obj_t *ui_cmf_cc_wifi_label = lv_label_create(ui_cmf_cc_wifi);
    lv_obj_add_flag(ui_cmf_cc_wifi_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_cmf_cc_wifi_label, "Wi-Fi");
    lv_obj_set_style_text_color(ui_cmf_cc_wifi_label, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_center(ui_cmf_cc_wifi_label);
    lv_obj_set_width(ui_cmf_cc_wifi, 184);
    lv_obj_set_height(ui_cmf_cc_wifi, 92);
    lv_obj_set_pos(ui_cmf_cc_wifi, 16, 74);
    ui_cmf_cc_bt = lv_btn_create(parent);
    lv_obj_add_flag(ui_cmf_cc_bt, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_cmf_cc_bt, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_cmf_cc_bt, lv_color_hex(0xFF4F00), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_cc_bt, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_cc_bt, 24, LV_PART_MAIN);
    lv_obj_t *ui_cmf_cc_bt_label = lv_label_create(ui_cmf_cc_bt);
    lv_obj_add_flag(ui_cmf_cc_bt_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_cmf_cc_bt_label, "Bluetooth");
    lv_obj_set_style_text_color(ui_cmf_cc_bt_label, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_center(ui_cmf_cc_bt_label);
    lv_obj_set_width(ui_cmf_cc_bt, 184);
    lv_obj_set_height(ui_cmf_cc_bt, 92);
    lv_obj_set_pos(ui_cmf_cc_bt, 210, 74);
    ui_cmf_cc_dnd = lv_btn_create(parent);
    lv_obj_add_flag(ui_cmf_cc_dnd, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_cmf_cc_dnd, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_cmf_cc_dnd, lv_color_hex(0x1E1E22), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_cc_dnd, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_cc_dnd, 24, LV_PART_MAIN);
    lv_obj_t *ui_cmf_cc_dnd_label = lv_label_create(ui_cmf_cc_dnd);
    lv_obj_add_flag(ui_cmf_cc_dnd_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_cmf_cc_dnd_label, "DND");
    lv_obj_set_style_text_color(ui_cmf_cc_dnd_label, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_center(ui_cmf_cc_dnd_label);
    lv_obj_set_width(ui_cmf_cc_dnd, 184);
    lv_obj_set_height(ui_cmf_cc_dnd, 92);
    lv_obj_set_pos(ui_cmf_cc_dnd, 16, 178);
    ui_cmf_cc_raise = lv_btn_create(parent);
    lv_obj_add_flag(ui_cmf_cc_raise, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_cmf_cc_raise, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_cmf_cc_raise, lv_color_hex(0xFF4F00), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_cc_raise, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_cc_raise, 24, LV_PART_MAIN);
    lv_obj_t *ui_cmf_cc_raise_label = lv_label_create(ui_cmf_cc_raise);
    lv_obj_add_flag(ui_cmf_cc_raise_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_cmf_cc_raise_label, "Raise");
    lv_obj_set_style_text_color(ui_cmf_cc_raise_label, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_center(ui_cmf_cc_raise_label);
    lv_obj_set_width(ui_cmf_cc_raise, 184);
    lv_obj_set_height(ui_cmf_cc_raise, 92);
    lv_obj_set_pos(ui_cmf_cc_raise, 210, 178);
    ui_cmf_cc_limit = lv_btn_create(parent);
    lv_obj_add_flag(ui_cmf_cc_limit, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_cmf_cc_limit, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_cmf_cc_limit, lv_color_hex(0xFF4F00), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_cc_limit, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_cc_limit, 24, LV_PART_MAIN);
    lv_obj_t *ui_cmf_cc_limit_label = lv_label_create(ui_cmf_cc_limit);
    lv_obj_add_flag(ui_cmf_cc_limit_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_cmf_cc_limit_label, "80% Limit");
    lv_obj_set_style_text_color(ui_cmf_cc_limit_label, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_center(ui_cmf_cc_limit_label);
    lv_obj_set_width(ui_cmf_cc_limit, 184);
    lv_obj_set_height(ui_cmf_cc_limit, 92);
    lv_obj_set_pos(ui_cmf_cc_limit, 16, 282);
    ui_cmf_cc_settings = lv_btn_create(parent);
    lv_obj_add_flag(ui_cmf_cc_settings, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_cmf_cc_settings, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_cmf_cc_settings, lv_color_hex(0x1E1E22), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_cc_settings, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_cc_settings, 24, LV_PART_MAIN);
    lv_obj_t *ui_cmf_cc_settings_label = lv_label_create(ui_cmf_cc_settings);
    lv_obj_add_flag(ui_cmf_cc_settings_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_cmf_cc_settings_label, "Settings");
    lv_obj_set_style_text_color(ui_cmf_cc_settings_label, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_center(ui_cmf_cc_settings_label);
    lv_obj_set_width(ui_cmf_cc_settings, 184);
    lv_obj_set_height(ui_cmf_cc_settings, 92);
    lv_obj_set_pos(ui_cmf_cc_settings, 210, 282);
    lv_obj_add_flag(ui_cmf_cc_settings, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(ui_cmf_cc_settings, ui_event_cmf_cc_settings, LV_EVENT_CLICKED, NULL);
    ui_cmf_cc_bright = lv_slider_create(parent);
    lv_slider_set_range(ui_cmf_cc_bright, 10, 100);
    lv_slider_set_value(ui_cmf_cc_bright, 80, LV_ANIM_OFF);
    lv_obj_set_style_bg_color(ui_cmf_cc_bright, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_bg_color(ui_cmf_cc_bright, lv_color_hex(0x000000), LV_PART_INDICATOR);
    lv_obj_set_style_bg_color(ui_cmf_cc_bright, lv_color_hex(0xFFFFFF), LV_PART_KNOB);
    lv_obj_set_width(ui_cmf_cc_bright, 378);
    lv_obj_set_height(ui_cmf_cc_bright, 80);
    lv_obj_set_pos(ui_cmf_cc_bright, 16, 390);
    // Page: Utility Hub (grid -1, 0) → col=0, row=1
    ui_scr_cmfpro_main_tile_0_1 = lv_tileview_add_tile(ui_scr_cmfpro_main_tileview, 0, 1, LV_DIR_HOR);
    lv_obj_clear_flag(ui_scr_cmfpro_main_tile_0_1, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_event_cb(ui_scr_cmfpro_main_tile_0_1, ui_tileview_control_gesture_cb_scr_cmfpro_main, LV_EVENT_GESTURE, ui_scr_cmfpro_main_tileview);
    parent = ui_scr_cmfpro_main_tile_0_1;
    ui_cmf_utl_hdr = lv_label_create(parent);
    lv_obj_clear_flag(ui_cmf_utl_hdr, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_utl_hdr, "UTILITIES");
    lv_obj_set_style_text_color(ui_cmf_utl_hdr, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_utl_hdr, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_utl_hdr, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_utl_hdr, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_utl_hdr, 370);
    lv_obj_set_height(ui_cmf_utl_hdr, 36);
    lv_obj_set_pos(ui_cmf_utl_hdr, 20, 28);
    ui_cmf_utl_sw = lv_obj_create(parent);
    lv_obj_clear_flag(ui_cmf_utl_sw, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(ui_cmf_utl_sw, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_bg_color(ui_cmf_utl_sw, lv_color_hex(0x141416), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_utl_sw, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_utl_sw, 0, LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_cmf_utl_sw, lv_color_hex(0x2C2C30), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_cmf_utl_sw, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_utl_sw, 22, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_utl_sw, 184);
    lv_obj_set_height(ui_cmf_utl_sw, 128);
    lv_obj_set_pos(ui_cmf_utl_sw, 16, 84);
    ui_cmf_utl_sw_ico = lv_img_create(parent);
    lv_img_set_src(ui_cmf_utl_sw_ico, &ui_img_cmf_utl_sw_ico);
    lv_obj_set_width(ui_cmf_utl_sw_ico, 40);
    lv_obj_set_height(ui_cmf_utl_sw_ico, 40);
    lv_obj_set_pos(ui_cmf_utl_sw_ico, 88, 102);
    ui_cmf_utl_sw_lbl = lv_label_create(ui_cmf_utl_sw);
    lv_obj_clear_flag(ui_cmf_utl_sw_lbl, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_utl_sw_lbl, "Stopwatch");
    lv_obj_set_style_text_color(ui_cmf_utl_sw_lbl, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_utl_sw_lbl, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_utl_sw_lbl, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_utl_sw_lbl, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_utl_sw_lbl, 168);
    lv_obj_set_height(ui_cmf_utl_sw_lbl, 34);
    lv_obj_set_pos(ui_cmf_utl_sw_lbl, 8, 72);
    ui_cmf_utl_tm = lv_obj_create(parent);
    lv_obj_clear_flag(ui_cmf_utl_tm, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(ui_cmf_utl_tm, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_bg_color(ui_cmf_utl_tm, lv_color_hex(0x141416), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_utl_tm, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_utl_tm, 0, LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_cmf_utl_tm, lv_color_hex(0x2C2C30), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_cmf_utl_tm, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_utl_tm, 22, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_utl_tm, 184);
    lv_obj_set_height(ui_cmf_utl_tm, 128);
    lv_obj_set_pos(ui_cmf_utl_tm, 210, 84);
    ui_cmf_utl_tm_ico = lv_img_create(parent);
    lv_img_set_src(ui_cmf_utl_tm_ico, &ui_img_cmf_utl_tm_ico);
    lv_obj_set_width(ui_cmf_utl_tm_ico, 40);
    lv_obj_set_height(ui_cmf_utl_tm_ico, 40);
    lv_obj_set_pos(ui_cmf_utl_tm_ico, 282, 102);
    ui_cmf_utl_tm_lbl = lv_label_create(ui_cmf_utl_tm);
    lv_obj_clear_flag(ui_cmf_utl_tm_lbl, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_utl_tm_lbl, "Timer");
    lv_obj_set_style_text_color(ui_cmf_utl_tm_lbl, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_utl_tm_lbl, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_utl_tm_lbl, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_utl_tm_lbl, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_utl_tm_lbl, 168);
    lv_obj_set_height(ui_cmf_utl_tm_lbl, 34);
    lv_obj_set_pos(ui_cmf_utl_tm_lbl, 8, 72);
    ui_cmf_utl_media = lv_obj_create(parent);
    lv_obj_clear_flag(ui_cmf_utl_media, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(ui_cmf_utl_media, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_bg_color(ui_cmf_utl_media, lv_color_hex(0x141416), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_utl_media, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_utl_media, 0, LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_cmf_utl_media, lv_color_hex(0x2C2C30), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_cmf_utl_media, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_utl_media, 8, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_utl_media, 378);
    lv_obj_set_height(ui_cmf_utl_media, 234);
    lv_obj_set_pos(ui_cmf_utl_media, 16, 232);
    ui_cmf_utl_track = lv_label_create(ui_cmf_utl_media);
    lv_obj_clear_flag(ui_cmf_utl_track, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_utl_track, "Midnight City");
    lv_obj_set_style_text_color(ui_cmf_utl_track, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_utl_track, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_utl_track, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_utl_track, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_utl_track, 346);
    lv_obj_set_height(ui_cmf_utl_track, 36);
    lv_obj_set_pos(ui_cmf_utl_track, 16, 22);
    ui_cmf_utl_artist = lv_label_create(ui_cmf_utl_media);
    lv_obj_clear_flag(ui_cmf_utl_artist, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_utl_artist, "M83");
    lv_obj_set_style_text_color(ui_cmf_utl_artist, lv_color_hex(0x8E8E93), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_utl_artist, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_utl_artist, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_utl_artist, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_utl_artist, 346);
    lv_obj_set_height(ui_cmf_utl_artist, 28);
    lv_obj_set_pos(ui_cmf_utl_artist, 16, 62);
    ui_cmf_utl_prev = lv_btn_create(parent);
    lv_obj_add_flag(ui_cmf_utl_prev, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_cmf_utl_prev, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_cmf_utl_prev, lv_color_hex(0x1E1E22), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_utl_prev, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_utl_prev, 999, LV_PART_MAIN);
    lv_obj_t *ui_cmf_utl_prev_label = lv_label_create(ui_cmf_utl_prev);
    lv_obj_add_flag(ui_cmf_utl_prev_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_cmf_utl_prev_label, "<<");
    lv_obj_set_style_text_color(ui_cmf_utl_prev_label, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_center(ui_cmf_utl_prev_label);
    lv_obj_set_width(ui_cmf_utl_prev, 102);
    lv_obj_set_height(ui_cmf_utl_prev, 88);
    lv_obj_set_pos(ui_cmf_utl_prev, 32, 352);
    ui_cmf_utl_play = lv_btn_create(parent);
    lv_obj_add_flag(ui_cmf_utl_play, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_cmf_utl_play, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_cmf_utl_play, lv_color_hex(0xFF4F00), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_utl_play, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_utl_play, 999, LV_PART_MAIN);
    lv_obj_t *ui_cmf_utl_play_label = lv_label_create(ui_cmf_utl_play);
    lv_obj_add_flag(ui_cmf_utl_play_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_cmf_utl_play_label, "PLAY");
    lv_obj_set_style_text_color(ui_cmf_utl_play_label, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_center(ui_cmf_utl_play_label);
    lv_obj_set_width(ui_cmf_utl_play, 102);
    lv_obj_set_height(ui_cmf_utl_play, 88);
    lv_obj_set_pos(ui_cmf_utl_play, 154, 352);
    ui_cmf_utl_next = lv_btn_create(parent);
    lv_obj_add_flag(ui_cmf_utl_next, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_cmf_utl_next, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_cmf_utl_next, lv_color_hex(0x1E1E22), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_utl_next, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_utl_next, 999, LV_PART_MAIN);
    lv_obj_t *ui_cmf_utl_next_label = lv_label_create(ui_cmf_utl_next);
    lv_obj_add_flag(ui_cmf_utl_next_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_cmf_utl_next_label, ">>");
    lv_obj_set_style_text_color(ui_cmf_utl_next_label, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_center(ui_cmf_utl_next_label);
    lv_obj_set_width(ui_cmf_utl_next, 102);
    lv_obj_set_height(ui_cmf_utl_next, 88);
    lv_obj_set_pos(ui_cmf_utl_next, 276, 352);
    // Page: Activity & Motion (grid 1, 0) → col=2, row=1
    ui_scr_cmfpro_main_tile_2_1 = lv_tileview_add_tile(ui_scr_cmfpro_main_tileview, 2, 1, LV_DIR_HOR);
    lv_obj_clear_flag(ui_scr_cmfpro_main_tile_2_1, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_event_cb(ui_scr_cmfpro_main_tile_2_1, ui_tileview_control_gesture_cb_scr_cmfpro_main, LV_EVENT_GESTURE, ui_scr_cmfpro_main_tileview);
    parent = ui_scr_cmfpro_main_tile_2_1;
    ui_cmf_act_hdr = lv_label_create(parent);
    lv_obj_clear_flag(ui_cmf_act_hdr, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_act_hdr, "ACTIVITY");
    lv_obj_set_style_text_color(ui_cmf_act_hdr, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_act_hdr, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_act_hdr, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_act_hdr, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_act_hdr, 370);
    lv_obj_set_height(ui_cmf_act_hdr, 36);
    lv_obj_set_pos(ui_cmf_act_hdr, 20, 28);
    ui_cmf_act_arc = lv_arc_create(parent);
    lv_arc_set_range(ui_cmf_act_arc, 0, 100);
    lv_arc_set_value(ui_cmf_act_arc, 84);
    lv_arc_set_bg_angles(ui_cmf_act_arc, 135, 45);
    lv_obj_set_style_arc_color(ui_cmf_act_arc, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_arc_color(ui_cmf_act_arc, lv_color_hex(0x000000), LV_PART_INDICATOR);
    lv_obj_set_style_arc_width(ui_cmf_act_arc, 8, LV_PART_MAIN);
    lv_obj_set_style_arc_width(ui_cmf_act_arc, 8, LV_PART_INDICATOR);
    lv_obj_set_style_arc_rounded(ui_cmf_act_arc, false, LV_PART_MAIN);
    lv_obj_set_style_arc_rounded(ui_cmf_act_arc, false, LV_PART_INDICATOR);
    lv_obj_remove_style(ui_cmf_act_arc, NULL, LV_PART_KNOB);
    lv_obj_clear_flag(ui_cmf_act_arc, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_width(ui_cmf_act_arc, 190);
    lv_obj_set_height(ui_cmf_act_arc, 190);
    lv_obj_set_pos(ui_cmf_act_arc, 110, 74);
    ui_cmf_act_steps = lv_label_create(parent);
    lv_obj_clear_flag(ui_cmf_act_steps, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_act_steps, "8,420");
    lv_obj_set_style_text_color(ui_cmf_act_steps, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_act_steps, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_act_steps, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_act_steps, &ui_font_montserrat_48, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_act_steps, 170);
    lv_obj_set_height(ui_cmf_act_steps, 44);
    lv_obj_set_pos(ui_cmf_act_steps, 120, 138);
    ui_cmf_act_goal = lv_label_create(parent);
    lv_obj_clear_flag(ui_cmf_act_goal, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_act_goal, "84% goal");
    lv_obj_set_style_text_color(ui_cmf_act_goal, lv_color_hex(0x8E8E93), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_act_goal, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_act_goal, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_act_goal, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_act_goal, 170);
    lv_obj_set_height(ui_cmf_act_goal, 28);
    lv_obj_set_pos(ui_cmf_act_goal, 120, 184);
    ui_cmf_act_dist_card = lv_obj_create(parent);
    lv_obj_clear_flag(ui_cmf_act_dist_card, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(ui_cmf_act_dist_card, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_bg_color(ui_cmf_act_dist_card, lv_color_hex(0x141416), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_act_dist_card, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_act_dist_card, 0, LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_cmf_act_dist_card, lv_color_hex(0x2C2C30), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_cmf_act_dist_card, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_act_dist_card, 22, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_act_dist_card, 184);
    lv_obj_set_height(ui_cmf_act_dist_card, 96);
    lv_obj_set_pos(ui_cmf_act_dist_card, 16, 278);
    ui_cmf_act_dist_val = lv_label_create(ui_cmf_act_dist_card);
    lv_obj_clear_flag(ui_cmf_act_dist_val, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_act_dist_val, "6.2 km");
    lv_obj_set_style_text_color(ui_cmf_act_dist_val, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_act_dist_val, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_act_dist_val, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_act_dist_val, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_act_dist_val, 156);
    lv_obj_set_height(ui_cmf_act_dist_val, 34);
    lv_obj_set_pos(ui_cmf_act_dist_val, 14, 16);
    ui_cmf_act_dist_lbl = lv_label_create(ui_cmf_act_dist_card);
    lv_obj_clear_flag(ui_cmf_act_dist_lbl, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_act_dist_lbl, "Distance");
    lv_obj_set_style_text_color(ui_cmf_act_dist_lbl, lv_color_hex(0x8E8E93), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_act_dist_lbl, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_act_dist_lbl, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_act_dist_lbl, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_act_dist_lbl, 156);
    lv_obj_set_height(ui_cmf_act_dist_lbl, 28);
    lv_obj_set_pos(ui_cmf_act_dist_lbl, 14, 54);
    ui_cmf_act_burn_card = lv_obj_create(parent);
    lv_obj_clear_flag(ui_cmf_act_burn_card, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(ui_cmf_act_burn_card, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_bg_color(ui_cmf_act_burn_card, lv_color_hex(0x141416), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_act_burn_card, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_act_burn_card, 0, LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_cmf_act_burn_card, lv_color_hex(0x2C2C30), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_cmf_act_burn_card, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_act_burn_card, 22, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_act_burn_card, 184);
    lv_obj_set_height(ui_cmf_act_burn_card, 96);
    lv_obj_set_pos(ui_cmf_act_burn_card, 210, 278);
    ui_cmf_act_burn_val = lv_label_create(ui_cmf_act_burn_card);
    lv_obj_clear_flag(ui_cmf_act_burn_val, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_act_burn_val, "340 kcal");
    lv_obj_set_style_text_color(ui_cmf_act_burn_val, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_act_burn_val, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_act_burn_val, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_act_burn_val, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_act_burn_val, 156);
    lv_obj_set_height(ui_cmf_act_burn_val, 34);
    lv_obj_set_pos(ui_cmf_act_burn_val, 14, 16);
    ui_cmf_act_burn_lbl = lv_label_create(ui_cmf_act_burn_card);
    lv_obj_clear_flag(ui_cmf_act_burn_lbl, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_act_burn_lbl, "Burn");
    lv_obj_set_style_text_color(ui_cmf_act_burn_lbl, lv_color_hex(0x8E8E93), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_act_burn_lbl, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_act_burn_lbl, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_act_burn_lbl, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_act_burn_lbl, 156);
    lv_obj_set_height(ui_cmf_act_burn_lbl, 28);
    lv_obj_set_pos(ui_cmf_act_burn_lbl, 14, 54);
    ui_cmf_act_motion_btn = lv_btn_create(parent);
    lv_obj_add_flag(ui_cmf_act_motion_btn, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_cmf_act_motion_btn, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_cmf_act_motion_btn, lv_color_hex(0x1E1E22), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_act_motion_btn, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_act_motion_btn, 999, LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_cmf_act_motion_btn, lv_color_hex(0x2C2C30), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_cmf_act_motion_btn, 1, LV_PART_MAIN);
    lv_obj_t *ui_cmf_act_motion_btn_label = lv_label_create(ui_cmf_act_motion_btn);
    lv_obj_add_flag(ui_cmf_act_motion_btn_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_cmf_act_motion_btn_label, "Motion Level");
    lv_obj_set_style_text_color(ui_cmf_act_motion_btn_label, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_center(ui_cmf_act_motion_btn_label);
    lv_obj_set_width(ui_cmf_act_motion_btn, 378);
    lv_obj_set_height(ui_cmf_act_motion_btn, 82);
    lv_obj_set_pos(ui_cmf_act_motion_btn, 16, 388);
    // Page: Voice Memo (grid 2, 0) → col=3, row=1
    ui_scr_cmfpro_main_tile_3_1 = lv_tileview_add_tile(ui_scr_cmfpro_main_tileview, 3, 1, LV_DIR_HOR);
    lv_obj_clear_flag(ui_scr_cmfpro_main_tile_3_1, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_event_cb(ui_scr_cmfpro_main_tile_3_1, ui_tileview_control_gesture_cb_scr_cmfpro_main, LV_EVENT_GESTURE, ui_scr_cmfpro_main_tileview);
    parent = ui_scr_cmfpro_main_tile_3_1;
    ui_cmf_vm_hdr = lv_label_create(parent);
    lv_obj_clear_flag(ui_cmf_vm_hdr, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_vm_hdr, "VOICE MEMO");
    lv_obj_set_style_text_color(ui_cmf_vm_hdr, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_vm_hdr, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_vm_hdr, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_vm_hdr, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_vm_hdr, 370);
    lv_obj_set_height(ui_cmf_vm_hdr, 36);
    lv_obj_set_pos(ui_cmf_vm_hdr, 20, 28);
    ui_cmf_vm_timer = lv_label_create(parent);
    lv_obj_clear_flag(ui_cmf_vm_timer, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_vm_timer, "00:14");
    lv_obj_set_style_text_color(ui_cmf_vm_timer, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_vm_timer, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_vm_timer, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_vm_timer, &ui_font_montserrat_48, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_vm_timer, 290);
    lv_obj_set_height(ui_cmf_vm_timer, 56);
    lv_obj_set_pos(ui_cmf_vm_timer, 60, 74);
    ui_cmf_vm_b1 = lv_obj_create(parent);
    lv_obj_clear_flag(ui_cmf_vm_b1, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(ui_cmf_vm_b1, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_bg_color(ui_cmf_vm_b1, lv_color_hex(0xFF4F00), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_vm_b1, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_vm_b1, 0, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_cmf_vm_b1, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_vm_b1, 0, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_vm_b1, 16);
    lv_obj_set_height(ui_cmf_vm_b1, 24);
    lv_obj_set_pos(ui_cmf_vm_b1, 82, 162);
    ui_cmf_vm_b2 = lv_obj_create(parent);
    lv_obj_clear_flag(ui_cmf_vm_b2, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(ui_cmf_vm_b2, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_bg_color(ui_cmf_vm_b2, lv_color_hex(0xFF4F00), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_vm_b2, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_vm_b2, 0, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_cmf_vm_b2, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_vm_b2, 0, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_vm_b2, 16);
    lv_obj_set_height(ui_cmf_vm_b2, 38);
    lv_obj_set_pos(ui_cmf_vm_b2, 110, 148);
    ui_cmf_vm_b3 = lv_obj_create(parent);
    lv_obj_clear_flag(ui_cmf_vm_b3, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(ui_cmf_vm_b3, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_bg_color(ui_cmf_vm_b3, lv_color_hex(0xFF4F00), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_vm_b3, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_vm_b3, 0, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_cmf_vm_b3, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_vm_b3, 0, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_vm_b3, 16);
    lv_obj_set_height(ui_cmf_vm_b3, 48);
    lv_obj_set_pos(ui_cmf_vm_b3, 138, 138);
    ui_cmf_vm_b4 = lv_obj_create(parent);
    lv_obj_clear_flag(ui_cmf_vm_b4, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(ui_cmf_vm_b4, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_bg_color(ui_cmf_vm_b4, lv_color_hex(0xFF4F00), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_vm_b4, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_vm_b4, 0, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_cmf_vm_b4, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_vm_b4, 0, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_vm_b4, 16);
    lv_obj_set_height(ui_cmf_vm_b4, 36);
    lv_obj_set_pos(ui_cmf_vm_b4, 166, 150);
    ui_cmf_vm_b5 = lv_obj_create(parent);
    lv_obj_clear_flag(ui_cmf_vm_b5, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(ui_cmf_vm_b5, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_bg_color(ui_cmf_vm_b5, lv_color_hex(0xFF4F00), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_vm_b5, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_vm_b5, 0, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_cmf_vm_b5, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_vm_b5, 0, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_vm_b5, 16);
    lv_obj_set_height(ui_cmf_vm_b5, 46);
    lv_obj_set_pos(ui_cmf_vm_b5, 194, 140);
    ui_cmf_vm_b6 = lv_obj_create(parent);
    lv_obj_clear_flag(ui_cmf_vm_b6, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(ui_cmf_vm_b6, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_bg_color(ui_cmf_vm_b6, lv_color_hex(0x1E1E22), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_vm_b6, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_vm_b6, 0, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_cmf_vm_b6, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_vm_b6, 0, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_vm_b6, 16);
    lv_obj_set_height(ui_cmf_vm_b6, 28);
    lv_obj_set_pos(ui_cmf_vm_b6, 222, 158);
    ui_cmf_vm_b7 = lv_obj_create(parent);
    lv_obj_clear_flag(ui_cmf_vm_b7, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(ui_cmf_vm_b7, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_bg_color(ui_cmf_vm_b7, lv_color_hex(0x1E1E22), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_vm_b7, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_vm_b7, 0, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_cmf_vm_b7, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_vm_b7, 0, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_vm_b7, 16);
    lv_obj_set_height(ui_cmf_vm_b7, 32);
    lv_obj_set_pos(ui_cmf_vm_b7, 250, 154);
    ui_cmf_vm_b8 = lv_obj_create(parent);
    lv_obj_clear_flag(ui_cmf_vm_b8, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(ui_cmf_vm_b8, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_bg_color(ui_cmf_vm_b8, lv_color_hex(0x1E1E22), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_vm_b8, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_vm_b8, 0, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_cmf_vm_b8, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_vm_b8, 0, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_vm_b8, 16);
    lv_obj_set_height(ui_cmf_vm_b8, 22);
    lv_obj_set_pos(ui_cmf_vm_b8, 278, 164);
    ui_cmf_vm_b9 = lv_obj_create(parent);
    lv_obj_clear_flag(ui_cmf_vm_b9, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(ui_cmf_vm_b9, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_bg_color(ui_cmf_vm_b9, lv_color_hex(0x1E1E22), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_vm_b9, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_vm_b9, 0, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_cmf_vm_b9, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_vm_b9, 0, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_vm_b9, 16);
    lv_obj_set_height(ui_cmf_vm_b9, 26);
    lv_obj_set_pos(ui_cmf_vm_b9, 306, 160);
    ui_cmf_vm_rec_btn = lv_btn_create(parent);
    lv_obj_add_flag(ui_cmf_vm_rec_btn, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_cmf_vm_rec_btn, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_cmf_vm_rec_btn, lv_color_hex(0xFF4F00), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_vm_rec_btn, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_vm_rec_btn, 999, LV_PART_MAIN);
    lv_obj_t *ui_cmf_vm_rec_btn_label = lv_label_create(ui_cmf_vm_rec_btn);
    lv_obj_add_flag(ui_cmf_vm_rec_btn_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_cmf_vm_rec_btn_label, "REC");
    lv_obj_set_style_text_color(ui_cmf_vm_rec_btn_label, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_center(ui_cmf_vm_rec_btn_label);
    lv_obj_set_width(ui_cmf_vm_rec_btn, 100);
    lv_obj_set_height(ui_cmf_vm_rec_btn, 100);
    lv_obj_set_pos(ui_cmf_vm_rec_btn, 154, 212);
    ui_cmf_vm_card = lv_obj_create(parent);
    lv_obj_clear_flag(ui_cmf_vm_card, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(ui_cmf_vm_card, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_bg_color(ui_cmf_vm_card, lv_color_hex(0x141416), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_vm_card, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_vm_card, 0, LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_cmf_vm_card, lv_color_hex(0x2C2C30), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_cmf_vm_card, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_vm_card, 8, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_vm_card, 378);
    lv_obj_set_height(ui_cmf_vm_card, 120);
    lv_obj_set_pos(ui_cmf_vm_card, 16, 344);
    ui_cmf_vm_name = lv_label_create(ui_cmf_vm_card);
    lv_obj_clear_flag(ui_cmf_vm_name, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_vm_name, "Memo 01");
    lv_obj_set_style_text_color(ui_cmf_vm_name, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_vm_name, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_vm_name, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_vm_name, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_vm_name, 220);
    lv_obj_set_height(ui_cmf_vm_name, 34);
    lv_obj_set_pos(ui_cmf_vm_name, 18, 22);
    ui_cmf_vm_dur = lv_label_create(ui_cmf_vm_card);
    lv_obj_clear_flag(ui_cmf_vm_dur, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_vm_dur, "0:24");
    lv_obj_set_style_text_color(ui_cmf_vm_dur, lv_color_hex(0x8E8E93), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_vm_dur, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_vm_dur, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_vm_dur, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_vm_dur, 140);
    lv_obj_set_height(ui_cmf_vm_dur, 28);
    lv_obj_set_pos(ui_cmf_vm_dur, 18, 64);
    ui_cmf_vm_play_btn = lv_btn_create(parent);
    lv_obj_add_flag(ui_cmf_vm_play_btn, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_cmf_vm_play_btn, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_cmf_vm_play_btn, lv_color_hex(0x1E1E22), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_vm_play_btn, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_vm_play_btn, 999, LV_PART_MAIN);
    lv_obj_t *ui_cmf_vm_play_btn_label = lv_label_create(ui_cmf_vm_play_btn);
    lv_obj_add_flag(ui_cmf_vm_play_btn_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_cmf_vm_play_btn_label, "PLAY");
    lv_obj_set_style_text_color(ui_cmf_vm_play_btn_label, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_center(ui_cmf_vm_play_btn_label);
    lv_obj_set_width(ui_cmf_vm_play_btn, 86);
    lv_obj_set_height(ui_cmf_vm_play_btn, 80);
    lv_obj_set_pos(ui_cmf_vm_play_btn, 290, 364);
    // Page: Health & Vitals (grid 3, 0) → col=4, row=1
    ui_scr_cmfpro_main_tile_4_1 = lv_tileview_add_tile(ui_scr_cmfpro_main_tileview, 4, 1, LV_DIR_HOR);
    lv_obj_clear_flag(ui_scr_cmfpro_main_tile_4_1, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_event_cb(ui_scr_cmfpro_main_tile_4_1, ui_tileview_control_gesture_cb_scr_cmfpro_main, LV_EVENT_GESTURE, ui_scr_cmfpro_main_tileview);
    parent = ui_scr_cmfpro_main_tile_4_1;
    ui_cmf_hl_hdr = lv_label_create(parent);
    lv_obj_clear_flag(ui_cmf_hl_hdr, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_hl_hdr, "HEALTH");
    lv_obj_set_style_text_color(ui_cmf_hl_hdr, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_hl_hdr, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_hl_hdr, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_hl_hdr, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_hl_hdr, 370);
    lv_obj_set_height(ui_cmf_hl_hdr, 36);
    lv_obj_set_pos(ui_cmf_hl_hdr, 20, 28);
    ui_cmf_hl_hr_card = lv_obj_create(parent);
    lv_obj_clear_flag(ui_cmf_hl_hr_card, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(ui_cmf_hl_hr_card, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_bg_color(ui_cmf_hl_hr_card, lv_color_hex(0x141416), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_hl_hr_card, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_hl_hr_card, 0, LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_cmf_hl_hr_card, lv_color_hex(0x2C2C30), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_cmf_hl_hr_card, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_hl_hr_card, 8, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_hl_hr_card, 378);
    lv_obj_set_height(ui_cmf_hl_hr_card, 174);
    lv_obj_set_pos(ui_cmf_hl_hr_card, 16, 78);
    ui_cmf_hl_bpm_val = lv_label_create(ui_cmf_hl_hr_card);
    lv_obj_clear_flag(ui_cmf_hl_bpm_val, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_hl_bpm_val, "74");
    lv_obj_set_style_text_color(ui_cmf_hl_bpm_val, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_hl_bpm_val, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_hl_bpm_val, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_hl_bpm_val, &ui_font_montserrat_48, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_hl_bpm_val, 92);
    lv_obj_set_height(ui_cmf_hl_bpm_val, 56);
    lv_obj_set_pos(ui_cmf_hl_bpm_val, 18, 14);
    ui_cmf_hl_bpm_unit = lv_label_create(ui_cmf_hl_hr_card);
    lv_obj_clear_flag(ui_cmf_hl_bpm_unit, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_hl_bpm_unit, "BPM");
    lv_obj_set_style_text_color(ui_cmf_hl_bpm_unit, lv_color_hex(0x8E8E93), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_hl_bpm_unit, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_hl_bpm_unit, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_hl_bpm_unit, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_hl_bpm_unit, 80);
    lv_obj_set_height(ui_cmf_hl_bpm_unit, 30);
    lv_obj_set_pos(ui_cmf_hl_bpm_unit, 116, 36);
    ui_cmf_hl_hr_ico = lv_img_create(parent);
    lv_img_set_src(ui_cmf_hl_hr_ico, &ui_img_cmf_hl_hr_ico);
    lv_obj_set_width(ui_cmf_hl_hr_ico, 36);
    lv_obj_set_height(ui_cmf_hl_hr_ico, 36);
    lv_obj_set_pos(ui_cmf_hl_hr_ico, 332, 96);
    ui_cmf_hl_p1 = lv_obj_create(parent);
    lv_obj_clear_flag(ui_cmf_hl_p1, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(ui_cmf_hl_p1, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_bg_color(ui_cmf_hl_p1, lv_color_hex(0x1E1E22), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_hl_p1, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_hl_p1, 0, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_cmf_hl_p1, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_hl_p1, 0, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_hl_p1, 24);
    lv_obj_set_height(ui_cmf_hl_p1, 24);
    lv_obj_set_pos(ui_cmf_hl_p1, 36, 174);
    ui_cmf_hl_p2 = lv_obj_create(parent);
    lv_obj_clear_flag(ui_cmf_hl_p2, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(ui_cmf_hl_p2, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_bg_color(ui_cmf_hl_p2, lv_color_hex(0xFF4F00), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_hl_p2, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_hl_p2, 0, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_cmf_hl_p2, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_hl_p2, 0, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_hl_p2, 24);
    lv_obj_set_height(ui_cmf_hl_p2, 36);
    lv_obj_set_pos(ui_cmf_hl_p2, 70, 162);
    ui_cmf_hl_p3 = lv_obj_create(parent);
    lv_obj_clear_flag(ui_cmf_hl_p3, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(ui_cmf_hl_p3, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_bg_color(ui_cmf_hl_p3, lv_color_hex(0xFF4F00), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_hl_p3, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_hl_p3, 0, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_cmf_hl_p3, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_hl_p3, 0, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_hl_p3, 24);
    lv_obj_set_height(ui_cmf_hl_p3, 46);
    lv_obj_set_pos(ui_cmf_hl_p3, 104, 152);
    ui_cmf_hl_p4 = lv_obj_create(parent);
    lv_obj_clear_flag(ui_cmf_hl_p4, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(ui_cmf_hl_p4, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_bg_color(ui_cmf_hl_p4, lv_color_hex(0xFF4F00), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_hl_p4, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_hl_p4, 0, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_cmf_hl_p4, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_hl_p4, 0, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_hl_p4, 24);
    lv_obj_set_height(ui_cmf_hl_p4, 32);
    lv_obj_set_pos(ui_cmf_hl_p4, 138, 166);
    ui_cmf_hl_p5 = lv_obj_create(parent);
    lv_obj_clear_flag(ui_cmf_hl_p5, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(ui_cmf_hl_p5, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_bg_color(ui_cmf_hl_p5, lv_color_hex(0xFF4F00), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_hl_p5, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_hl_p5, 0, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_cmf_hl_p5, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_hl_p5, 0, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_hl_p5, 24);
    lv_obj_set_height(ui_cmf_hl_p5, 40);
    lv_obj_set_pos(ui_cmf_hl_p5, 172, 158);
    ui_cmf_hl_p6 = lv_obj_create(parent);
    lv_obj_clear_flag(ui_cmf_hl_p6, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(ui_cmf_hl_p6, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_bg_color(ui_cmf_hl_p6, lv_color_hex(0x1E1E22), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_hl_p6, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_hl_p6, 0, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_cmf_hl_p6, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_hl_p6, 0, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_hl_p6, 24);
    lv_obj_set_height(ui_cmf_hl_p6, 24);
    lv_obj_set_pos(ui_cmf_hl_p6, 206, 174);
    ui_cmf_hl_p7 = lv_obj_create(parent);
    lv_obj_clear_flag(ui_cmf_hl_p7, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(ui_cmf_hl_p7, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_bg_color(ui_cmf_hl_p7, lv_color_hex(0x1E1E22), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_hl_p7, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_hl_p7, 0, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_cmf_hl_p7, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_hl_p7, 0, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_hl_p7, 24);
    lv_obj_set_height(ui_cmf_hl_p7, 28);
    lv_obj_set_pos(ui_cmf_hl_p7, 240, 170);
    ui_cmf_hl_hr_sub = lv_label_create(ui_cmf_hl_hr_card);
    lv_obj_clear_flag(ui_cmf_hl_hr_sub, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_hl_hr_sub, "Normal - 2m ago");
    lv_obj_set_style_text_color(ui_cmf_hl_hr_sub, lv_color_hex(0x8E8E93), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_hl_hr_sub, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_hl_hr_sub, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_hl_hr_sub, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_hl_hr_sub, 320);
    lv_obj_set_height(ui_cmf_hl_hr_sub, 28);
    lv_obj_set_pos(ui_cmf_hl_hr_sub, 18, 132);
    ui_cmf_hl_spo2_card = lv_obj_create(parent);
    lv_obj_clear_flag(ui_cmf_hl_spo2_card, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(ui_cmf_hl_spo2_card, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_bg_color(ui_cmf_hl_spo2_card, lv_color_hex(0x141416), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_hl_spo2_card, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_hl_spo2_card, 0, LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_cmf_hl_spo2_card, lv_color_hex(0x2C2C30), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_cmf_hl_spo2_card, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_hl_spo2_card, 8, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_hl_spo2_card, 378);
    lv_obj_set_height(ui_cmf_hl_spo2_card, 94);
    lv_obj_set_pos(ui_cmf_hl_spo2_card, 16, 266);
    ui_cmf_hl_spo2_lbl = lv_label_create(ui_cmf_hl_spo2_card);
    lv_obj_clear_flag(ui_cmf_hl_spo2_lbl, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_hl_spo2_lbl, "SpO2");
    lv_obj_set_style_text_color(ui_cmf_hl_spo2_lbl, lv_color_hex(0x8E8E93), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_hl_spo2_lbl, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_hl_spo2_lbl, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_hl_spo2_lbl, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_hl_spo2_lbl, 86);
    lv_obj_set_height(ui_cmf_hl_spo2_lbl, 30);
    lv_obj_set_pos(ui_cmf_hl_spo2_lbl, 18, 32);
    ui_cmf_hl_spo2_val = lv_label_create(ui_cmf_hl_spo2_card);
    lv_obj_clear_flag(ui_cmf_hl_spo2_val, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_hl_spo2_val, "98%");
    lv_obj_set_style_text_color(ui_cmf_hl_spo2_val, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_hl_spo2_val, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_hl_spo2_val, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_hl_spo2_val, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_hl_spo2_val, 110);
    lv_obj_set_height(ui_cmf_hl_spo2_val, 38);
    lv_obj_set_pos(ui_cmf_hl_spo2_val, 110, 26);
    ui_cmf_hl_spo2_dot = lv_obj_create(parent);
    lv_obj_clear_flag(ui_cmf_hl_spo2_dot, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(ui_cmf_hl_spo2_dot, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_bg_color(ui_cmf_hl_spo2_dot, lv_color_hex(0x30D158), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_hl_spo2_dot, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_hl_spo2_dot, 0, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_cmf_hl_spo2_dot, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_hl_spo2_dot, 0, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_hl_spo2_dot, 14);
    lv_obj_set_height(ui_cmf_hl_spo2_dot, 14);
    lv_obj_set_pos(ui_cmf_hl_spo2_dot, 268, 306);
    ui_cmf_hl_spo2_st = lv_label_create(ui_cmf_hl_spo2_card);
    lv_obj_clear_flag(ui_cmf_hl_spo2_st, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_hl_spo2_st, "Good");
    lv_obj_set_style_text_color(ui_cmf_hl_spo2_st, lv_color_hex(0x30D158), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_hl_spo2_st, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_hl_spo2_st, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_hl_spo2_st, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_hl_spo2_st, 84);
    lv_obj_set_height(ui_cmf_hl_spo2_st, 30);
    lv_obj_set_pos(ui_cmf_hl_spo2_st, 276, 32);
    ui_cmf_hl_measure = lv_btn_create(parent);
    lv_obj_add_flag(ui_cmf_hl_measure, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_cmf_hl_measure, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_cmf_hl_measure, lv_color_hex(0xFF4F00), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_hl_measure, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_hl_measure, 999, LV_PART_MAIN);
    lv_obj_t *ui_cmf_hl_measure_label = lv_label_create(ui_cmf_hl_measure);
    lv_obj_add_flag(ui_cmf_hl_measure_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_cmf_hl_measure_label, "Measure");
    lv_obj_set_style_text_color(ui_cmf_hl_measure_label, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_center(ui_cmf_hl_measure_label);
    lv_obj_set_width(ui_cmf_hl_measure, 378);
    lv_obj_set_height(ui_cmf_hl_measure, 86);
    lv_obj_set_pos(ui_cmf_hl_measure, 16, 378);
    // Set initial focus tile to main page
    lv_obj_update_layout(ui_scr_cmfpro_main);
    lv_obj_set_tile_id(ui_scr_cmfpro_main_tileview, 1, 1, LV_ANIM_OFF);
    lv_obj_add_event_cb(ui_scr_cmfpro_main_tileview, ui_tileview_scroll_cb_scr_cmfpro_main, LV_EVENT_SCROLL_END, NULL);
    lv_obj_add_event_cb(ui_scr_cmfpro_main_tileview, ui_tileview_scroll_cb_scr_cmfpro_main, LV_EVENT_SCROLL_BEGIN, NULL);

    lv_obj_add_event_cb(ui_scr_cmfpro_main_tileview, ui_home_wallpaper_scroll_cb_scr_cmfpro_main, LV_EVENT_SCROLL, NULL);
    lv_obj_add_event_cb(ui_scr_cmfpro_main_tileview, ui_home_wallpaper_scroll_cb_scr_cmfpro_main, LV_EVENT_SCROLL_END, NULL);

}

lv_obj_t *ui_scr_cmfpro_settings = NULL;
lv_obj_t *ui_cmf_set_back;
lv_obj_t *ui_cmf_set_hdr;
lv_obj_t *ui_cmf_set_s1;
lv_obj_t *ui_cmf_set_wifi_row;
lv_obj_t *ui_cmf_set_wifi_ico;
lv_obj_t *ui_cmf_set_wifi_t;
lv_obj_t *ui_cmf_set_wifi_v;
lv_obj_t *ui_cmf_set_bt_row;
lv_obj_t *ui_cmf_set_bt_ico;
lv_obj_t *ui_cmf_set_bt_t;
lv_obj_t *ui_cmf_set_bt_v;
lv_obj_t *ui_cmf_set_s2;
lv_obj_t *ui_cmf_set_disp_row;
lv_obj_t *ui_cmf_set_disp_ico;
lv_obj_t *ui_cmf_set_disp_t;
lv_obj_t *ui_cmf_set_disp_v;
lv_obj_t *ui_cmf_set_alarm_row;
lv_obj_t *ui_cmf_set_alarm_ico;
lv_obj_t *ui_cmf_set_alarm_t;
lv_obj_t *ui_cmf_set_alarm_v;
lv_obj_t *ui_cmf_set_about_row;
lv_obj_t *ui_cmf_set_about_ico;
lv_obj_t *ui_cmf_set_about_t;
lv_obj_t *ui_cmf_set_about_v;

void ui_scr_cmfpro_settings_screen_init(void) {
    ui_scr_cmfpro_settings = lv_obj_create(NULL);
    lv_obj_add_flag(ui_scr_cmfpro_settings, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_scroll_dir(ui_scr_cmfpro_settings, LV_DIR_VER);
    lv_obj_set_scrollbar_mode(ui_scr_cmfpro_settings, LV_SCROLLBAR_MODE_AUTO);
    lv_obj_clear_flag(ui_scr_cmfpro_settings, LV_OBJ_FLAG_SCROLL_ELASTIC);
    lv_obj_set_scroll_snap_y(ui_scr_cmfpro_settings, LV_SCROLL_SNAP_NONE);
    lv_obj_set_style_bg_color(ui_scr_cmfpro_settings, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_scr_cmfpro_settings, 255, LV_PART_MAIN);

    lv_obj_add_event_cb(ui_scr_cmfpro_settings, ui_event_scr_cmfpro_settings_screen, LV_EVENT_ALL, NULL);

    lv_obj_t *parent = ui_scr_cmfpro_settings;

    ui_cmf_set_back = lv_btn_create(parent);
    lv_obj_add_flag(ui_cmf_set_back, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_cmf_set_back, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_cmf_set_back, lv_color_hex(0x1E1E22), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_set_back, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_set_back, 999, LV_PART_MAIN);
    lv_obj_t *ui_cmf_set_back_label = lv_label_create(ui_cmf_set_back);
    lv_obj_add_flag(ui_cmf_set_back_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_cmf_set_back_label, "<-");
    lv_obj_set_style_text_color(ui_cmf_set_back_label, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_center(ui_cmf_set_back_label);
    lv_obj_set_width(ui_cmf_set_back, 80);
    lv_obj_set_height(ui_cmf_set_back, 64);
    lv_obj_set_pos(ui_cmf_set_back, 16, 24);
    lv_obj_add_flag(ui_cmf_set_back, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(ui_cmf_set_back, ui_event_cmf_set_back, LV_EVENT_CLICKED, NULL);
    ui_cmf_set_hdr = lv_label_create(parent);
    lv_obj_clear_flag(ui_cmf_set_hdr, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_set_hdr, "SETTINGS");
    lv_obj_set_style_text_color(ui_cmf_set_hdr, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_set_hdr, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_set_hdr, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_set_hdr, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_set_hdr, 280);
    lv_obj_set_height(ui_cmf_set_hdr, 36);
    lv_obj_set_pos(ui_cmf_set_hdr, 112, 38);
    ui_cmf_set_s1 = lv_label_create(parent);
    lv_obj_clear_flag(ui_cmf_set_s1, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_set_s1, "CONNECTIVITY");
    lv_obj_set_style_text_color(ui_cmf_set_s1, lv_color_hex(0x8E8E93), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_set_s1, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_set_s1, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_set_s1, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_set_s1, 370);
    lv_obj_set_height(ui_cmf_set_s1, 28);
    lv_obj_set_pos(ui_cmf_set_s1, 20, 102);
    ui_cmf_set_wifi_row = lv_obj_create(parent);
    lv_obj_clear_flag(ui_cmf_set_wifi_row, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_flag(ui_cmf_set_wifi_row, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_opa(ui_cmf_set_wifi_row, 200, LV_STATE_PRESSED);
    lv_obj_set_style_bg_color(ui_cmf_set_wifi_row, lv_color_hex(0x141416), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_set_wifi_row, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_set_wifi_row, 0, LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_cmf_set_wifi_row, lv_color_hex(0x2C2C30), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_cmf_set_wifi_row, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_set_wifi_row, 8, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_set_wifi_row, 378);
    lv_obj_set_height(ui_cmf_set_wifi_row, 88);
    lv_obj_set_pos(ui_cmf_set_wifi_row, 16, 138);
    lv_obj_add_flag(ui_cmf_set_wifi_row, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(ui_cmf_set_wifi_row, ui_event_cmf_set_wifi_row, LV_EVENT_CLICKED, NULL);
    ui_cmf_set_wifi_ico = lv_img_create(parent);
    lv_img_set_src(ui_cmf_set_wifi_ico, &ui_img_cmf_set_wifi_ico);
    lv_obj_set_width(ui_cmf_set_wifi_ico, 32);
    lv_obj_set_height(ui_cmf_set_wifi_ico, 32);
    lv_obj_set_pos(ui_cmf_set_wifi_ico, 34, 166);
    ui_cmf_set_wifi_t = lv_label_create(ui_cmf_set_wifi_row);
    lv_obj_clear_flag(ui_cmf_set_wifi_t, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_set_wifi_t, "Wi-Fi");
    lv_obj_set_style_text_color(ui_cmf_set_wifi_t, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_set_wifi_t, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_set_wifi_t, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_set_wifi_t, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_set_wifi_t, 260);
    lv_obj_set_height(ui_cmf_set_wifi_t, 34);
    lv_obj_set_pos(ui_cmf_set_wifi_t, 64, 10);
    ui_cmf_set_wifi_v = lv_label_create(ui_cmf_set_wifi_row);
    lv_obj_clear_flag(ui_cmf_set_wifi_v, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_set_wifi_v, "Home_5G");
    lv_obj_set_style_text_color(ui_cmf_set_wifi_v, lv_color_hex(0xFF4F00), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_set_wifi_v, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_set_wifi_v, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_set_wifi_v, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_set_wifi_v, 260);
    lv_obj_set_height(ui_cmf_set_wifi_v, 28);
    lv_obj_set_pos(ui_cmf_set_wifi_v, 64, 46);
    ui_cmf_set_bt_row = lv_obj_create(parent);
    lv_obj_clear_flag(ui_cmf_set_bt_row, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(ui_cmf_set_bt_row, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_bg_color(ui_cmf_set_bt_row, lv_color_hex(0x141416), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_set_bt_row, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_set_bt_row, 0, LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_cmf_set_bt_row, lv_color_hex(0x2C2C30), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_cmf_set_bt_row, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_set_bt_row, 8, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_set_bt_row, 378);
    lv_obj_set_height(ui_cmf_set_bt_row, 88);
    lv_obj_set_pos(ui_cmf_set_bt_row, 16, 236);
    ui_cmf_set_bt_ico = lv_img_create(parent);
    lv_img_set_src(ui_cmf_set_bt_ico, &ui_img_cmf_set_bt_ico);
    lv_obj_set_width(ui_cmf_set_bt_ico, 32);
    lv_obj_set_height(ui_cmf_set_bt_ico, 32);
    lv_obj_set_pos(ui_cmf_set_bt_ico, 34, 264);
    ui_cmf_set_bt_t = lv_label_create(ui_cmf_set_bt_row);
    lv_obj_clear_flag(ui_cmf_set_bt_t, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_set_bt_t, "Bluetooth");
    lv_obj_set_style_text_color(ui_cmf_set_bt_t, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_set_bt_t, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_set_bt_t, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_set_bt_t, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_set_bt_t, 260);
    lv_obj_set_height(ui_cmf_set_bt_t, 34);
    lv_obj_set_pos(ui_cmf_set_bt_t, 64, 10);
    ui_cmf_set_bt_v = lv_label_create(ui_cmf_set_bt_row);
    lv_obj_clear_flag(ui_cmf_set_bt_v, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_set_bt_v, "Connected");
    lv_obj_set_style_text_color(ui_cmf_set_bt_v, lv_color_hex(0x30D158), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_set_bt_v, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_set_bt_v, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_set_bt_v, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_set_bt_v, 260);
    lv_obj_set_height(ui_cmf_set_bt_v, 28);
    lv_obj_set_pos(ui_cmf_set_bt_v, 64, 46);
    ui_cmf_set_s2 = lv_label_create(parent);
    lv_obj_clear_flag(ui_cmf_set_s2, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_set_s2, "DISPLAY & SOUND");
    lv_obj_set_style_text_color(ui_cmf_set_s2, lv_color_hex(0x8E8E93), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_set_s2, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_set_s2, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_set_s2, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_set_s2, 370);
    lv_obj_set_height(ui_cmf_set_s2, 28);
    lv_obj_set_pos(ui_cmf_set_s2, 20, 340);
    ui_cmf_set_disp_row = lv_obj_create(parent);
    lv_obj_clear_flag(ui_cmf_set_disp_row, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(ui_cmf_set_disp_row, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_bg_color(ui_cmf_set_disp_row, lv_color_hex(0x141416), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_set_disp_row, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_set_disp_row, 0, LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_cmf_set_disp_row, lv_color_hex(0x2C2C30), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_cmf_set_disp_row, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_set_disp_row, 8, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_set_disp_row, 378);
    lv_obj_set_height(ui_cmf_set_disp_row, 88);
    lv_obj_set_pos(ui_cmf_set_disp_row, 16, 376);
    ui_cmf_set_disp_ico = lv_img_create(parent);
    lv_img_set_src(ui_cmf_set_disp_ico, &ui_img_cmf_set_disp_ico);
    lv_obj_set_width(ui_cmf_set_disp_ico, 32);
    lv_obj_set_height(ui_cmf_set_disp_ico, 32);
    lv_obj_set_pos(ui_cmf_set_disp_ico, 34, 404);
    ui_cmf_set_disp_t = lv_label_create(ui_cmf_set_disp_row);
    lv_obj_clear_flag(ui_cmf_set_disp_t, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_set_disp_t, "Brightness");
    lv_obj_set_style_text_color(ui_cmf_set_disp_t, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_set_disp_t, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_set_disp_t, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_set_disp_t, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_set_disp_t, 260);
    lv_obj_set_height(ui_cmf_set_disp_t, 34);
    lv_obj_set_pos(ui_cmf_set_disp_t, 64, 10);
    ui_cmf_set_disp_v = lv_label_create(ui_cmf_set_disp_row);
    lv_obj_clear_flag(ui_cmf_set_disp_v, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_set_disp_v, "80% - 15s timeout");
    lv_obj_set_style_text_color(ui_cmf_set_disp_v, lv_color_hex(0x8E8E93), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_set_disp_v, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_set_disp_v, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_set_disp_v, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_set_disp_v, 260);
    lv_obj_set_height(ui_cmf_set_disp_v, 28);
    lv_obj_set_pos(ui_cmf_set_disp_v, 64, 46);
    ui_cmf_set_alarm_row = lv_obj_create(parent);
    lv_obj_clear_flag(ui_cmf_set_alarm_row, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_flag(ui_cmf_set_alarm_row, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_opa(ui_cmf_set_alarm_row, 200, LV_STATE_PRESSED);
    lv_obj_set_style_bg_color(ui_cmf_set_alarm_row, lv_color_hex(0x141416), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_set_alarm_row, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_set_alarm_row, 0, LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_cmf_set_alarm_row, lv_color_hex(0x2C2C30), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_cmf_set_alarm_row, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_set_alarm_row, 8, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_set_alarm_row, 378);
    lv_obj_set_height(ui_cmf_set_alarm_row, 88);
    lv_obj_set_pos(ui_cmf_set_alarm_row, 16, 474);
    lv_obj_add_flag(ui_cmf_set_alarm_row, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(ui_cmf_set_alarm_row, ui_event_cmf_set_alarm_row, LV_EVENT_CLICKED, NULL);
    ui_cmf_set_alarm_ico = lv_img_create(parent);
    lv_img_set_src(ui_cmf_set_alarm_ico, &ui_img_cmf_set_alarm_ico);
    lv_obj_set_width(ui_cmf_set_alarm_ico, 32);
    lv_obj_set_height(ui_cmf_set_alarm_ico, 32);
    lv_obj_set_pos(ui_cmf_set_alarm_ico, 34, 502);
    ui_cmf_set_alarm_t = lv_label_create(ui_cmf_set_alarm_row);
    lv_obj_clear_flag(ui_cmf_set_alarm_t, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_set_alarm_t, "Alarm");
    lv_obj_set_style_text_color(ui_cmf_set_alarm_t, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_set_alarm_t, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_set_alarm_t, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_set_alarm_t, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_set_alarm_t, 260);
    lv_obj_set_height(ui_cmf_set_alarm_t, 34);
    lv_obj_set_pos(ui_cmf_set_alarm_t, 64, 10);
    ui_cmf_set_alarm_v = lv_label_create(ui_cmf_set_alarm_row);
    lv_obj_clear_flag(ui_cmf_set_alarm_v, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_set_alarm_v, "06:30 Active");
    lv_obj_set_style_text_color(ui_cmf_set_alarm_v, lv_color_hex(0x8E8E93), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_set_alarm_v, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_set_alarm_v, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_set_alarm_v, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_set_alarm_v, 260);
    lv_obj_set_height(ui_cmf_set_alarm_v, 28);
    lv_obj_set_pos(ui_cmf_set_alarm_v, 64, 46);
    ui_cmf_set_about_row = lv_obj_create(parent);
    lv_obj_clear_flag(ui_cmf_set_about_row, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_flag(ui_cmf_set_about_row, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_opa(ui_cmf_set_about_row, 200, LV_STATE_PRESSED);
    lv_obj_set_style_bg_color(ui_cmf_set_about_row, lv_color_hex(0x141416), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_set_about_row, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_set_about_row, 0, LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_cmf_set_about_row, lv_color_hex(0x2C2C30), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_cmf_set_about_row, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_set_about_row, 8, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_set_about_row, 378);
    lv_obj_set_height(ui_cmf_set_about_row, 88);
    lv_obj_set_pos(ui_cmf_set_about_row, 16, 572);
    lv_obj_add_flag(ui_cmf_set_about_row, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(ui_cmf_set_about_row, ui_event_cmf_set_about_row, LV_EVENT_CLICKED, NULL);
    ui_cmf_set_about_ico = lv_img_create(parent);
    lv_img_set_src(ui_cmf_set_about_ico, &ui_img_cmf_set_about_ico);
    lv_obj_set_width(ui_cmf_set_about_ico, 32);
    lv_obj_set_height(ui_cmf_set_about_ico, 32);
    lv_obj_set_pos(ui_cmf_set_about_ico, 34, 600);
    ui_cmf_set_about_t = lv_label_create(ui_cmf_set_about_row);
    lv_obj_clear_flag(ui_cmf_set_about_t, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_set_about_t, "About & Power");
    lv_obj_set_style_text_color(ui_cmf_set_about_t, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_set_about_t, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_set_about_t, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_set_about_t, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_set_about_t, 260);
    lv_obj_set_height(ui_cmf_set_about_t, 34);
    lv_obj_set_pos(ui_cmf_set_about_t, 64, 10);
    ui_cmf_set_about_v = lv_label_create(ui_cmf_set_about_row);
    lv_obj_clear_flag(ui_cmf_set_about_v, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_set_about_v, "v1.0.0 - Built by HK");
    lv_obj_set_style_text_color(ui_cmf_set_about_v, lv_color_hex(0x8E8E93), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_set_about_v, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_set_about_v, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_set_about_v, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_set_about_v, 260);
    lv_obj_set_height(ui_cmf_set_about_v, 28);
    lv_obj_set_pos(ui_cmf_set_about_v, 64, 46);
}

lv_obj_t *ui_scr_cmfpro_about = NULL;
lv_obj_t *ui_cmf_abt_back;
lv_obj_t *ui_cmf_abt_hdr;
lv_obj_t *ui_cmf_abt_hero;
lv_obj_t *ui_cmf_abt_os;
lv_obj_t *ui_cmf_abt_ver;
lv_obj_t *ui_cmf_abt_hk;
lv_obj_t *ui_cmf_abt_specs;
lv_obj_t *ui_cmf_abt_mcu_k;
lv_obj_t *ui_cmf_abt_mcu_v;
lv_obj_t *ui_cmf_abt_mem_k;
lv_obj_t *ui_cmf_abt_mem_v;
lv_obj_t *ui_cmf_abt_ram_k;
lv_obj_t *ui_cmf_abt_ram_v;
lv_obj_t *ui_cmf_abt_reboot;
lv_obj_t *ui_cmf_abt_sleep;

void ui_scr_cmfpro_about_screen_init(void) {
    ui_scr_cmfpro_about = lv_obj_create(NULL);
    lv_obj_clear_flag(ui_scr_cmfpro_about, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_scr_cmfpro_about, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_scr_cmfpro_about, 255, LV_PART_MAIN);

    lv_obj_add_event_cb(ui_scr_cmfpro_about, ui_event_scr_cmfpro_about_screen, LV_EVENT_ALL, NULL);

    lv_obj_t *parent = ui_scr_cmfpro_about;

    ui_cmf_abt_back = lv_btn_create(parent);
    lv_obj_add_flag(ui_cmf_abt_back, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_cmf_abt_back, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_cmf_abt_back, lv_color_hex(0x1E1E22), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_abt_back, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_abt_back, 999, LV_PART_MAIN);
    lv_obj_t *ui_cmf_abt_back_label = lv_label_create(ui_cmf_abt_back);
    lv_obj_add_flag(ui_cmf_abt_back_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_cmf_abt_back_label, "<-");
    lv_obj_set_style_text_color(ui_cmf_abt_back_label, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_center(ui_cmf_abt_back_label);
    lv_obj_set_width(ui_cmf_abt_back, 80);
    lv_obj_set_height(ui_cmf_abt_back, 64);
    lv_obj_set_pos(ui_cmf_abt_back, 16, 24);
    lv_obj_add_flag(ui_cmf_abt_back, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(ui_cmf_abt_back, ui_event_cmf_abt_back, LV_EVENT_CLICKED, NULL);
    ui_cmf_abt_hdr = lv_label_create(parent);
    lv_obj_clear_flag(ui_cmf_abt_hdr, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_abt_hdr, "ABOUT");
    lv_obj_set_style_text_color(ui_cmf_abt_hdr, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_abt_hdr, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_abt_hdr, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_abt_hdr, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_abt_hdr, 280);
    lv_obj_set_height(ui_cmf_abt_hdr, 36);
    lv_obj_set_pos(ui_cmf_abt_hdr, 112, 38);
    ui_cmf_abt_hero = lv_obj_create(parent);
    lv_obj_clear_flag(ui_cmf_abt_hero, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(ui_cmf_abt_hero, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_bg_color(ui_cmf_abt_hero, lv_color_hex(0x141416), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_abt_hero, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_abt_hero, 0, LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_cmf_abt_hero, lv_color_hex(0x2C2C30), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_cmf_abt_hero, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_abt_hero, 8, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_abt_hero, 378);
    lv_obj_set_height(ui_cmf_abt_hero, 108);
    lv_obj_set_pos(ui_cmf_abt_hero, 16, 102);
    ui_cmf_abt_os = lv_label_create(ui_cmf_abt_hero);
    lv_obj_clear_flag(ui_cmf_abt_os, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_abt_os, "CMF Watch OS");
    lv_obj_set_style_text_color(ui_cmf_abt_os, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_abt_os, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_abt_os, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_abt_os, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_abt_os, 280);
    lv_obj_set_height(ui_cmf_abt_os, 34);
    lv_obj_set_pos(ui_cmf_abt_os, 18, 16);
    ui_cmf_abt_ver = lv_label_create(ui_cmf_abt_hero);
    lv_obj_clear_flag(ui_cmf_abt_ver, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_abt_ver, "v1.0.0");
    lv_obj_set_style_text_color(ui_cmf_abt_ver, lv_color_hex(0xFF4F00), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_abt_ver, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_abt_ver, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_abt_ver, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_abt_ver, 110);
    lv_obj_set_height(ui_cmf_abt_ver, 28);
    lv_obj_set_pos(ui_cmf_abt_ver, 18, 60);
    ui_cmf_abt_hk = lv_label_create(ui_cmf_abt_hero);
    lv_obj_clear_flag(ui_cmf_abt_hk, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_abt_hk, "Built by HK");
    lv_obj_set_style_text_color(ui_cmf_abt_hk, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_abt_hk, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_abt_hk, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_abt_hk, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_abt_hk, 186);
    lv_obj_set_height(ui_cmf_abt_hk, 28);
    lv_obj_set_pos(ui_cmf_abt_hk, 174, 60);
    ui_cmf_abt_specs = lv_obj_create(parent);
    lv_obj_clear_flag(ui_cmf_abt_specs, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(ui_cmf_abt_specs, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_bg_color(ui_cmf_abt_specs, lv_color_hex(0x141416), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_abt_specs, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_abt_specs, 0, LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_cmf_abt_specs, lv_color_hex(0x2C2C30), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_cmf_abt_specs, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_abt_specs, 8, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_abt_specs, 378);
    lv_obj_set_height(ui_cmf_abt_specs, 148);
    lv_obj_set_pos(ui_cmf_abt_specs, 16, 222);
    ui_cmf_abt_mcu_k = lv_label_create(ui_cmf_abt_specs);
    lv_obj_clear_flag(ui_cmf_abt_mcu_k, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_abt_mcu_k, "MCU");
    lv_obj_set_style_text_color(ui_cmf_abt_mcu_k, lv_color_hex(0x8E8E93), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_abt_mcu_k, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_abt_mcu_k, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_abt_mcu_k, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_abt_mcu_k, 120);
    lv_obj_set_height(ui_cmf_abt_mcu_k, 28);
    lv_obj_set_pos(ui_cmf_abt_mcu_k, 18, 16);
    ui_cmf_abt_mcu_v = lv_label_create(ui_cmf_abt_specs);
    lv_obj_clear_flag(ui_cmf_abt_mcu_v, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_abt_mcu_v, "ESP32-S3");
    lv_obj_set_style_text_color(ui_cmf_abt_mcu_v, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_abt_mcu_v, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_abt_mcu_v, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_abt_mcu_v, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_abt_mcu_v, 196);
    lv_obj_set_height(ui_cmf_abt_mcu_v, 28);
    lv_obj_set_pos(ui_cmf_abt_mcu_v, 164, 16);
    ui_cmf_abt_mem_k = lv_label_create(ui_cmf_abt_specs);
    lv_obj_clear_flag(ui_cmf_abt_mem_k, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_abt_mem_k, "Memory");
    lv_obj_set_style_text_color(ui_cmf_abt_mem_k, lv_color_hex(0x8E8E93), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_abt_mem_k, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_abt_mem_k, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_abt_mem_k, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_abt_mem_k, 120);
    lv_obj_set_height(ui_cmf_abt_mem_k, 28);
    lv_obj_set_pos(ui_cmf_abt_mem_k, 18, 60);
    ui_cmf_abt_mem_v = lv_label_create(ui_cmf_abt_specs);
    lv_obj_clear_flag(ui_cmf_abt_mem_v, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_abt_mem_v, "16MB / 8MB");
    lv_obj_set_style_text_color(ui_cmf_abt_mem_v, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_abt_mem_v, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_abt_mem_v, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_abt_mem_v, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_abt_mem_v, 196);
    lv_obj_set_height(ui_cmf_abt_mem_v, 28);
    lv_obj_set_pos(ui_cmf_abt_mem_v, 164, 60);
    ui_cmf_abt_ram_k = lv_label_create(ui_cmf_abt_specs);
    lv_obj_clear_flag(ui_cmf_abt_ram_k, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_abt_ram_k, "Free RAM");
    lv_obj_set_style_text_color(ui_cmf_abt_ram_k, lv_color_hex(0x8E8E93), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_abt_ram_k, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_abt_ram_k, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_abt_ram_k, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_abt_ram_k, 130);
    lv_obj_set_height(ui_cmf_abt_ram_k, 28);
    lv_obj_set_pos(ui_cmf_abt_ram_k, 18, 104);
    ui_cmf_abt_ram_v = lv_label_create(ui_cmf_abt_specs);
    lv_obj_clear_flag(ui_cmf_abt_ram_v, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_abt_ram_v, "214 KB");
    lv_obj_set_style_text_color(ui_cmf_abt_ram_v, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_abt_ram_v, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_abt_ram_v, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_abt_ram_v, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_abt_ram_v, 196);
    lv_obj_set_height(ui_cmf_abt_ram_v, 28);
    lv_obj_set_pos(ui_cmf_abt_ram_v, 164, 104);
    ui_cmf_abt_reboot = lv_btn_create(parent);
    lv_obj_add_flag(ui_cmf_abt_reboot, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_cmf_abt_reboot, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_cmf_abt_reboot, lv_color_hex(0x1E1E22), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_abt_reboot, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_abt_reboot, 999, LV_PART_MAIN);
    lv_obj_t *ui_cmf_abt_reboot_label = lv_label_create(ui_cmf_abt_reboot);
    lv_obj_add_flag(ui_cmf_abt_reboot_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_cmf_abt_reboot_label, "Reboot");
    lv_obj_set_style_text_color(ui_cmf_abt_reboot_label, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_center(ui_cmf_abt_reboot_label);
    lv_obj_set_width(ui_cmf_abt_reboot, 184);
    lv_obj_set_height(ui_cmf_abt_reboot, 82);
    lv_obj_set_pos(ui_cmf_abt_reboot, 16, 386);
    ui_cmf_abt_sleep = lv_btn_create(parent);
    lv_obj_add_flag(ui_cmf_abt_sleep, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_cmf_abt_sleep, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_cmf_abt_sleep, lv_color_hex(0x1E1E22), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_abt_sleep, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_abt_sleep, 999, LV_PART_MAIN);
    lv_obj_t *ui_cmf_abt_sleep_label = lv_label_create(ui_cmf_abt_sleep);
    lv_obj_add_flag(ui_cmf_abt_sleep_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_cmf_abt_sleep_label, "Sleep");
    lv_obj_set_style_text_color(ui_cmf_abt_sleep_label, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_center(ui_cmf_abt_sleep_label);
    lv_obj_set_width(ui_cmf_abt_sleep, 184);
    lv_obj_set_height(ui_cmf_abt_sleep, 82);
    lv_obj_set_pos(ui_cmf_abt_sleep, 210, 386);
}

lv_obj_t *ui_scr_cmfpro_alarm = NULL;
lv_obj_t *ui_cmf_alm_back;
lv_obj_t *ui_cmf_alm_hdr;
lv_obj_t *ui_cmf_alm_c1;
lv_obj_t *ui_cmf_alm_t1;
lv_obj_t *ui_cmf_alm_d1;
lv_obj_t *ui_cmf_alm_sw1;
lv_obj_t *ui_cmf_alm_c2;
lv_obj_t *ui_cmf_alm_t2;
lv_obj_t *ui_cmf_alm_d2;
lv_obj_t *ui_cmf_alm_sw2;
lv_obj_t *ui_cmf_alm_add;

void ui_scr_cmfpro_alarm_screen_init(void) {
    ui_scr_cmfpro_alarm = lv_obj_create(NULL);
    lv_obj_clear_flag(ui_scr_cmfpro_alarm, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_scr_cmfpro_alarm, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_scr_cmfpro_alarm, 255, LV_PART_MAIN);

    lv_obj_add_event_cb(ui_scr_cmfpro_alarm, ui_event_scr_cmfpro_alarm_screen, LV_EVENT_ALL, NULL);

    lv_obj_t *parent = ui_scr_cmfpro_alarm;

    ui_cmf_alm_back = lv_btn_create(parent);
    lv_obj_add_flag(ui_cmf_alm_back, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_cmf_alm_back, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_cmf_alm_back, lv_color_hex(0x1E1E22), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_alm_back, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_alm_back, 999, LV_PART_MAIN);
    lv_obj_t *ui_cmf_alm_back_label = lv_label_create(ui_cmf_alm_back);
    lv_obj_add_flag(ui_cmf_alm_back_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_cmf_alm_back_label, "<-");
    lv_obj_set_style_text_color(ui_cmf_alm_back_label, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_center(ui_cmf_alm_back_label);
    lv_obj_set_width(ui_cmf_alm_back, 80);
    lv_obj_set_height(ui_cmf_alm_back, 64);
    lv_obj_set_pos(ui_cmf_alm_back, 16, 24);
    lv_obj_add_flag(ui_cmf_alm_back, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(ui_cmf_alm_back, ui_event_cmf_alm_back, LV_EVENT_CLICKED, NULL);
    ui_cmf_alm_hdr = lv_label_create(parent);
    lv_obj_clear_flag(ui_cmf_alm_hdr, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_alm_hdr, "ALARM");
    lv_obj_set_style_text_color(ui_cmf_alm_hdr, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_alm_hdr, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_alm_hdr, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_alm_hdr, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_alm_hdr, 280);
    lv_obj_set_height(ui_cmf_alm_hdr, 36);
    lv_obj_set_pos(ui_cmf_alm_hdr, 112, 38);
    ui_cmf_alm_c1 = lv_obj_create(parent);
    lv_obj_clear_flag(ui_cmf_alm_c1, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(ui_cmf_alm_c1, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_bg_color(ui_cmf_alm_c1, lv_color_hex(0x141416), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_alm_c1, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_alm_c1, 0, LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_cmf_alm_c1, lv_color_hex(0x2C2C30), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_cmf_alm_c1, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_alm_c1, 8, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_alm_c1, 378);
    lv_obj_set_height(ui_cmf_alm_c1, 118);
    lv_obj_set_pos(ui_cmf_alm_c1, 16, 108);
    ui_cmf_alm_t1 = lv_label_create(ui_cmf_alm_c1);
    lv_obj_clear_flag(ui_cmf_alm_t1, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_alm_t1, "06:30");
    lv_obj_set_style_text_color(ui_cmf_alm_t1, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_alm_t1, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_alm_t1, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_alm_t1, &ui_font_montserrat_48, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_alm_t1, 160);
    lv_obj_set_height(ui_cmf_alm_t1, 42);
    lv_obj_set_pos(ui_cmf_alm_t1, 18, 16);
    ui_cmf_alm_d1 = lv_label_create(ui_cmf_alm_c1);
    lv_obj_clear_flag(ui_cmf_alm_d1, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_alm_d1, "Mon - Fri");
    lv_obj_set_style_text_color(ui_cmf_alm_d1, lv_color_hex(0x8E8E93), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_alm_d1, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_alm_d1, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_alm_d1, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_alm_d1, 180);
    lv_obj_set_height(ui_cmf_alm_d1, 28);
    lv_obj_set_pos(ui_cmf_alm_d1, 18, 66);
    ui_cmf_alm_sw1 = lv_switch_create(parent);
    lv_obj_add_state(ui_cmf_alm_sw1, LV_STATE_CHECKED);
    lv_obj_set_style_bg_color(ui_cmf_alm_sw1, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_bg_color(ui_cmf_alm_sw1, lv_color_hex(0xFF4F00), LV_PART_INDICATOR | LV_STATE_CHECKED);
    lv_obj_set_style_bg_color(ui_cmf_alm_sw1, lv_color_hex(0xFFFFFF), LV_PART_KNOB);
    lv_obj_set_width(ui_cmf_alm_sw1, 96);
    lv_obj_set_height(ui_cmf_alm_sw1, 48);
    lv_obj_set_pos(ui_cmf_alm_sw1, 274, 144);
    ui_cmf_alm_c2 = lv_obj_create(parent);
    lv_obj_clear_flag(ui_cmf_alm_c2, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(ui_cmf_alm_c2, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_bg_color(ui_cmf_alm_c2, lv_color_hex(0x141416), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_alm_c2, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_alm_c2, 0, LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_cmf_alm_c2, lv_color_hex(0x2C2C30), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_cmf_alm_c2, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_alm_c2, 8, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_alm_c2, 378);
    lv_obj_set_height(ui_cmf_alm_c2, 118);
    lv_obj_set_pos(ui_cmf_alm_c2, 16, 238);
    ui_cmf_alm_t2 = lv_label_create(ui_cmf_alm_c2);
    lv_obj_clear_flag(ui_cmf_alm_t2, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_alm_t2, "08:00");
    lv_obj_set_style_text_color(ui_cmf_alm_t2, lv_color_hex(0x8E8E93), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_alm_t2, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_alm_t2, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_alm_t2, &ui_font_montserrat_48, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_alm_t2, 160);
    lv_obj_set_height(ui_cmf_alm_t2, 42);
    lv_obj_set_pos(ui_cmf_alm_t2, 18, 16);
    ui_cmf_alm_d2 = lv_label_create(ui_cmf_alm_c2);
    lv_obj_clear_flag(ui_cmf_alm_d2, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_alm_d2, "Sat, Sun");
    lv_obj_set_style_text_color(ui_cmf_alm_d2, lv_color_hex(0x525258), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_alm_d2, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_alm_d2, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_alm_d2, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_alm_d2, 180);
    lv_obj_set_height(ui_cmf_alm_d2, 28);
    lv_obj_set_pos(ui_cmf_alm_d2, 18, 66);
    ui_cmf_alm_sw2 = lv_switch_create(parent);
    lv_obj_set_style_bg_color(ui_cmf_alm_sw2, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_bg_color(ui_cmf_alm_sw2, lv_color_hex(0xFF4F00), LV_PART_INDICATOR | LV_STATE_CHECKED);
    lv_obj_set_style_bg_color(ui_cmf_alm_sw2, lv_color_hex(0xFFFFFF), LV_PART_KNOB);
    lv_obj_set_width(ui_cmf_alm_sw2, 96);
    lv_obj_set_height(ui_cmf_alm_sw2, 48);
    lv_obj_set_pos(ui_cmf_alm_sw2, 274, 274);
    ui_cmf_alm_add = lv_btn_create(parent);
    lv_obj_add_flag(ui_cmf_alm_add, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_cmf_alm_add, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_cmf_alm_add, lv_color_hex(0xFF4F00), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_alm_add, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_alm_add, 999, LV_PART_MAIN);
    lv_obj_t *ui_cmf_alm_add_label = lv_label_create(ui_cmf_alm_add);
    lv_obj_add_flag(ui_cmf_alm_add_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_cmf_alm_add_label, "+ Add Alarm");
    lv_obj_set_style_text_color(ui_cmf_alm_add_label, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_center(ui_cmf_alm_add_label);
    lv_obj_set_width(ui_cmf_alm_add, 378);
    lv_obj_set_height(ui_cmf_alm_add, 84);
    lv_obj_set_pos(ui_cmf_alm_add, 16, 382);
}

lv_obj_t *ui_scr_cmfpro_keyboard = NULL;
lv_obj_t *ui_cmf_kb_back;
lv_obj_t *ui_cmf_kb_hdr;
lv_obj_t *ui_cmf_kb_textarea;
lv_obj_t *ui_cmf_kb_widget;

void ui_scr_cmfpro_keyboard_screen_init(void) {
    ui_scr_cmfpro_keyboard = lv_obj_create(NULL);
    lv_obj_clear_flag(ui_scr_cmfpro_keyboard, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_scr_cmfpro_keyboard, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_scr_cmfpro_keyboard, 255, LV_PART_MAIN);

    lv_obj_add_event_cb(ui_scr_cmfpro_keyboard, ui_event_scr_cmfpro_keyboard_screen, LV_EVENT_ALL, NULL);

    lv_obj_t *parent = ui_scr_cmfpro_keyboard;

    ui_cmf_kb_back = lv_btn_create(parent);
    lv_obj_add_flag(ui_cmf_kb_back, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_cmf_kb_back, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_cmf_kb_back, lv_color_hex(0x1E1E22), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_cmf_kb_back, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_kb_back, 999, LV_PART_MAIN);
    lv_obj_t *ui_cmf_kb_back_label = lv_label_create(ui_cmf_kb_back);
    lv_obj_add_flag(ui_cmf_kb_back_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_cmf_kb_back_label, "<-");
    lv_obj_set_style_text_color(ui_cmf_kb_back_label, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_center(ui_cmf_kb_back_label);
    lv_obj_set_width(ui_cmf_kb_back, 80);
    lv_obj_set_height(ui_cmf_kb_back, 60);
    lv_obj_set_pos(ui_cmf_kb_back, 16, 24);
    lv_obj_add_flag(ui_cmf_kb_back, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(ui_cmf_kb_back, ui_event_cmf_kb_back, LV_EVENT_CLICKED, NULL);
    ui_cmf_kb_hdr = lv_label_create(parent);
    lv_obj_clear_flag(ui_cmf_kb_hdr, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_cmf_kb_hdr, "PASSWORD");
    lv_obj_set_style_text_color(ui_cmf_kb_hdr, lv_color_hex(0x8E8E93), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_cmf_kb_hdr, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_cmf_kb_hdr, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_cmf_kb_hdr, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_kb_hdr, 280);
    lv_obj_set_height(ui_cmf_kb_hdr, 30);
    lv_obj_set_pos(ui_cmf_kb_hdr, 112, 38);
    ui_cmf_kb_textarea = lv_textarea_create(parent);
    lv_textarea_set_placeholder_text(ui_cmf_kb_textarea, "Enter password...");
    lv_textarea_set_text(ui_cmf_kb_textarea, "Home_5G");
    lv_obj_set_style_bg_color(ui_cmf_kb_textarea, lv_color_hex(0x141416), LV_PART_MAIN);
    lv_obj_set_style_text_color(ui_cmf_kb_textarea, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_radius(ui_cmf_kb_textarea, 18, LV_PART_MAIN);
    lv_obj_set_width(ui_cmf_kb_textarea, 378);
    lv_obj_set_height(ui_cmf_kb_textarea, 76);
    lv_obj_set_pos(ui_cmf_kb_textarea, 16, 96);
    lv_obj_add_event_cb(ui_cmf_kb_textarea, ui_event_focus_cmf_kb_textarea, LV_EVENT_ALL, NULL);
    ui_cmf_kb_widget = lv_keyboard_create(parent);
    lv_obj_add_flag(ui_cmf_kb_widget, LV_OBJ_FLAG_HIDDEN);
    lv_obj_set_width(ui_cmf_kb_widget, 386);
    lv_obj_set_height(ui_cmf_kb_widget, 288);
    lv_obj_set_pos(ui_cmf_kb_widget, 12, 190);
}




// Transition animation helpers
void _ui_screen_change(lv_obj_t ** target, lv_scr_load_anim_t fademode, int spd, int delay, void (*target_init)(void)) {
    if(*target == NULL) {
        target_init();
    }
    lv_scr_load_anim(*target, fademode, spd, delay, false);
}

void _ui_screen_delete(lv_obj_t ** target) {
    if(*target != NULL) {
        lv_obj_del(*target);
        *target = NULL;
    }
}

// Event callbacks
void ui_event_cmf_cc_settings(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    if (event_code == LV_EVENT_CLICKED) {
        _ui_screen_change(&ui_scr_cmfpro_settings, LV_SCR_LOAD_ANIM_MOVE_LEFT, 300, 0, &ui_scr_cmfpro_settings_screen_init);
    }
}

void ui_tileview_control_gesture_cb_scr_cmfpro_main(lv_event_t * e) {
    if (lv_event_get_code(e) == LV_EVENT_GESTURE) {
        lv_dir_t dir = lv_indev_get_gesture_dir(lv_indev_get_act());
        if (dir == LV_DIR_BOTTOM) {
            lv_obj_t *tv = (lv_obj_t *)lv_event_get_user_data(e);
            if (tv) {
                lv_obj_set_tile_id(tv, 1, 0, LV_ANIM_ON);
            }
        }
    }
}

void ui_tileview_control_dismiss_cb_scr_cmfpro_main(lv_event_t * e) {
    if (lv_event_get_code(e) == LV_EVENT_GESTURE) {
        lv_dir_t dir = lv_indev_get_gesture_dir(lv_indev_get_act());
        if (dir == LV_DIR_TOP || dir == LV_DIR_BOTTOM) {
            lv_obj_t *tv = (lv_obj_t *)lv_event_get_user_data(e);
            if (tv) {
                lv_obj_set_tile_id(tv, 1, 1, LV_ANIM_ON);
            }
        }
    }
}

void ui_home_wallpaper_scroll_cb_scr_cmfpro_main(lv_event_t * e) {
    if (!ui_scr_cmfpro_main_home_wallpaper) return;
    lv_obj_t *tv = lv_event_get_target(e);
    lv_coord_t tv_w = lv_obj_get_width(tv);
    lv_coord_t tv_h = lv_obj_get_height(tv);
    if (tv_w <= 0 || tv_h <= 0) return;
    lv_coord_t sx = lv_obj_get_scroll_x(tv);
    lv_coord_t sy = lv_obj_get_scroll_y(tv);
    lv_coord_t dx = abs(sx - (1 * tv_w));
    lv_coord_t dy = abs(sy - (1 * tv_h));
    int32_t dist_pct = (dx * 100) / tv_w + (dy * 100) / tv_h;
    if (dist_pct >= 100 || (lv_event_get_code(e) == LV_EVENT_SCROLL_END && dist_pct > 10)) {
        lv_obj_add_flag(ui_scr_cmfpro_main_home_wallpaper, LV_OBJ_FLAG_HIDDEN);
        lv_obj_set_style_img_opa(ui_scr_cmfpro_main_home_wallpaper, 0, LV_PART_MAIN);
    } else {
        int32_t opa = 255 - ((dist_pct * 255) / 100);
        if (opa < 0) opa = 0;
        if (opa > 255) opa = 255;
        lv_obj_clear_flag(ui_scr_cmfpro_main_home_wallpaper, LV_OBJ_FLAG_HIDDEN);
        lv_obj_set_style_img_opa(ui_scr_cmfpro_main_home_wallpaper, (lv_opa_t)opa, LV_PART_MAIN);
    }
}

void ui_tileview_scroll_cb_scr_cmfpro_main(lv_event_t * e) {
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t *tv = lv_event_get_target(e);
    if (code == LV_EVENT_SCROLL_BEGIN) {
        lv_obj_clear_flag(ui_scr_cmfpro_main_tile_1_1, LV_OBJ_FLAG_HIDDEN);
        lv_obj_clear_flag(ui_scr_cmfpro_main_tile_1_0, LV_OBJ_FLAG_HIDDEN);
        lv_obj_clear_flag(ui_scr_cmfpro_main_tile_1_2, LV_OBJ_FLAG_HIDDEN);
        lv_obj_clear_flag(ui_scr_cmfpro_main_tile_0_1, LV_OBJ_FLAG_HIDDEN);
        lv_obj_clear_flag(ui_scr_cmfpro_main_tile_2_1, LV_OBJ_FLAG_HIDDEN);
        lv_obj_clear_flag(ui_scr_cmfpro_main_tile_3_1, LV_OBJ_FLAG_HIDDEN);
        lv_obj_clear_flag(ui_scr_cmfpro_main_tile_4_1, LV_OBJ_FLAG_HIDDEN);
        return;
    }
    // LV_EVENT_SCROLL_END: hide all non-adjacent tiles
    lv_obj_t *act_tile = lv_tileview_get_tile_act(tv);
    int32_t cur_col = -1, cur_row = -1;
    if (act_tile == ui_scr_cmfpro_main_tile_1_1) { cur_col = 1; cur_row = 1; }
    if (act_tile == ui_scr_cmfpro_main_tile_1_0) { cur_col = 1; cur_row = 0; }
    if (act_tile == ui_scr_cmfpro_main_tile_1_2) { cur_col = 1; cur_row = 2; }
    if (act_tile == ui_scr_cmfpro_main_tile_0_1) { cur_col = 0; cur_row = 1; }
    if (act_tile == ui_scr_cmfpro_main_tile_2_1) { cur_col = 2; cur_row = 1; }
    if (act_tile == ui_scr_cmfpro_main_tile_3_1) { cur_col = 3; cur_row = 1; }
    if (act_tile == ui_scr_cmfpro_main_tile_4_1) { cur_col = 4; cur_row = 1; }
    if (cur_col < 0) return; // safety: unknown tile
    if (!(cur_col == 1 && cur_row == 1) && !(abs(cur_col - 1) <= 1 && cur_row == 1) && !(abs(cur_row - 1) <= 1 && cur_col == 1)) {
        lv_obj_add_flag(ui_scr_cmfpro_main_tile_1_1, LV_OBJ_FLAG_HIDDEN);
    } else {
        lv_obj_clear_flag(ui_scr_cmfpro_main_tile_1_1, LV_OBJ_FLAG_HIDDEN);
    }
    if (!(cur_col == 1 && cur_row == 0) && !(abs(cur_col - 1) <= 1 && cur_row == 0) && !(abs(cur_row - 0) <= 1 && cur_col == 1)) {
        lv_obj_add_flag(ui_scr_cmfpro_main_tile_1_0, LV_OBJ_FLAG_HIDDEN);
    } else {
        lv_obj_clear_flag(ui_scr_cmfpro_main_tile_1_0, LV_OBJ_FLAG_HIDDEN);
    }
    if (!(cur_col == 1 && cur_row == 2) && !(abs(cur_col - 1) <= 1 && cur_row == 2) && !(abs(cur_row - 2) <= 1 && cur_col == 1)) {
        lv_obj_add_flag(ui_scr_cmfpro_main_tile_1_2, LV_OBJ_FLAG_HIDDEN);
    } else {
        lv_obj_clear_flag(ui_scr_cmfpro_main_tile_1_2, LV_OBJ_FLAG_HIDDEN);
    }
    if (!(cur_col == 0 && cur_row == 1) && !(abs(cur_col - 0) <= 1 && cur_row == 1) && !(abs(cur_row - 1) <= 1 && cur_col == 0)) {
        lv_obj_add_flag(ui_scr_cmfpro_main_tile_0_1, LV_OBJ_FLAG_HIDDEN);
    } else {
        lv_obj_clear_flag(ui_scr_cmfpro_main_tile_0_1, LV_OBJ_FLAG_HIDDEN);
    }
    if (!(cur_col == 2 && cur_row == 1) && !(abs(cur_col - 2) <= 1 && cur_row == 1) && !(abs(cur_row - 1) <= 1 && cur_col == 2)) {
        lv_obj_add_flag(ui_scr_cmfpro_main_tile_2_1, LV_OBJ_FLAG_HIDDEN);
    } else {
        lv_obj_clear_flag(ui_scr_cmfpro_main_tile_2_1, LV_OBJ_FLAG_HIDDEN);
    }
    if (!(cur_col == 3 && cur_row == 1) && !(abs(cur_col - 3) <= 1 && cur_row == 1) && !(abs(cur_row - 1) <= 1 && cur_col == 3)) {
        lv_obj_add_flag(ui_scr_cmfpro_main_tile_3_1, LV_OBJ_FLAG_HIDDEN);
    } else {
        lv_obj_clear_flag(ui_scr_cmfpro_main_tile_3_1, LV_OBJ_FLAG_HIDDEN);
    }
    if (!(cur_col == 4 && cur_row == 1) && !(abs(cur_col - 4) <= 1 && cur_row == 1) && !(abs(cur_row - 1) <= 1 && cur_col == 4)) {
        lv_obj_add_flag(ui_scr_cmfpro_main_tile_4_1, LV_OBJ_FLAG_HIDDEN);
    } else {
        lv_obj_clear_flag(ui_scr_cmfpro_main_tile_4_1, LV_OBJ_FLAG_HIDDEN);
    }
}

void ui_event_cmf_set_back(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    if (event_code == LV_EVENT_CLICKED) {
        _ui_screen_change(&ui_scr_cmfpro_main, LV_SCR_LOAD_ANIM_MOVE_RIGHT, 300, 0, &ui_scr_cmfpro_main_screen_init);
    }
}

void ui_event_cmf_set_wifi_row(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    if (event_code == LV_EVENT_CLICKED) {
        _ui_screen_change(&ui_scr_cmfpro_keyboard, LV_SCR_LOAD_ANIM_MOVE_LEFT, 300, 0, &ui_scr_cmfpro_keyboard_screen_init);
    }
}

void ui_event_cmf_set_alarm_row(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    if (event_code == LV_EVENT_CLICKED) {
        _ui_screen_change(&ui_scr_cmfpro_alarm, LV_SCR_LOAD_ANIM_MOVE_LEFT, 300, 0, &ui_scr_cmfpro_alarm_screen_init);
    }
}

void ui_event_cmf_set_about_row(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    if (event_code == LV_EVENT_CLICKED) {
        _ui_screen_change(&ui_scr_cmfpro_about, LV_SCR_LOAD_ANIM_MOVE_LEFT, 300, 0, &ui_scr_cmfpro_about_screen_init);
    }
}

void ui_event_scr_cmfpro_settings_screen(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    if (event_code == LV_EVENT_GESTURE && lv_indev_get_gesture_dir(lv_indev_get_act()) == LV_DIR_RIGHT) {
        _ui_screen_change(&ui_scr_cmfpro_main, LV_SCR_LOAD_ANIM_MOVE_RIGHT, 250, 0, &ui_scr_cmfpro_main_screen_init);
    }
}

void ui_event_cmf_abt_back(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    if (event_code == LV_EVENT_CLICKED) {
        _ui_screen_change(&ui_scr_cmfpro_settings, LV_SCR_LOAD_ANIM_MOVE_RIGHT, 300, 0, &ui_scr_cmfpro_settings_screen_init);
    }
}

void ui_event_scr_cmfpro_about_screen(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    if (event_code == LV_EVENT_GESTURE && lv_indev_get_gesture_dir(lv_indev_get_act()) == LV_DIR_RIGHT) {
        _ui_screen_change(&ui_scr_cmfpro_settings, LV_SCR_LOAD_ANIM_MOVE_RIGHT, 250, 0, &ui_scr_cmfpro_settings_screen_init);
    }
}

void ui_event_cmf_alm_back(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    if (event_code == LV_EVENT_CLICKED) {
        _ui_screen_change(&ui_scr_cmfpro_settings, LV_SCR_LOAD_ANIM_MOVE_RIGHT, 300, 0, &ui_scr_cmfpro_settings_screen_init);
    }
}

void ui_event_scr_cmfpro_alarm_screen(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    if (event_code == LV_EVENT_GESTURE && lv_indev_get_gesture_dir(lv_indev_get_act()) == LV_DIR_RIGHT) {
        _ui_screen_change(&ui_scr_cmfpro_settings, LV_SCR_LOAD_ANIM_MOVE_RIGHT, 250, 0, &ui_scr_cmfpro_settings_screen_init);
    }
}

void ui_event_cmf_kb_back(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    if (event_code == LV_EVENT_CLICKED) {
        _ui_screen_change(&ui_scr_cmfpro_settings, LV_SCR_LOAD_ANIM_MOVE_RIGHT, 300, 0, &ui_scr_cmfpro_settings_screen_init);
    }
}

void ui_event_focus_cmf_kb_textarea(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t * target = lv_event_get_target(e);
    if (event_code == LV_EVENT_FOCUSED) {
        lv_keyboard_set_textarea(ui_cmf_kb_widget, target);
        lv_obj_clear_flag(ui_cmf_kb_widget, LV_OBJ_FLAG_HIDDEN);
    }
    if (event_code == LV_EVENT_DEFOCUSED) {
        lv_obj_add_flag(ui_cmf_kb_widget, LV_OBJ_FLAG_HIDDEN);
    }
}

void ui_event_scr_cmfpro_keyboard_screen(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    if (event_code == LV_EVENT_GESTURE && lv_indev_get_gesture_dir(lv_indev_get_act()) == LV_DIR_RIGHT) {
        _ui_screen_change(&ui_scr_cmfpro_settings, LV_SCR_LOAD_ANIM_MOVE_RIGHT, 250, 0, &ui_scr_cmfpro_settings_screen_init);
    }
}



// Main initializer
void ui_init(void) {
    // Initialize first screen
    if (ui_scr_cmfpro_main == NULL) {
        ui_scr_cmfpro_main_screen_init();
    }
    lv_disp_load_scr(ui_scr_cmfpro_main);
    lv_obj_update_layout(ui_scr_cmfpro_main);
    if (ui_scr_cmfpro_main_tileview) {
        lv_obj_set_tile_id(ui_scr_cmfpro_main_tileview, 1, 1, LV_ANIM_OFF);
    }
}