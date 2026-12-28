#include "ui_watchfaces.h"
#include "ui_helpers.h"
#include "ui.h"
#include "data_model.h"
#include <stdio.h>
#include <string.h>
#include <math.h>

static lv_obj_t *s_wf_container = NULL;
static uint8_t s_active_wf = 0;

// Dynamic widget pointers across the 6 watchfaces (only active face pointers non-NULL)
static lv_obj_t *s_lbl_hh = NULL;
static lv_obj_t *s_lbl_mm = NULL;
static lv_obj_t *s_lbl_ampm = NULL;
static lv_obj_t *s_lbl_sec = NULL;
static lv_obj_t *s_lbl_time = NULL;
static lv_obj_t *s_lbl_date = NULL;
static lv_obj_t *s_lbl_steps = NULL;
static lv_obj_t *s_lbl_hr = NULL;
static lv_obj_t *s_lbl_batt = NULL;
static lv_obj_t *s_fill_rect = NULL;
static lv_obj_t *s_dot_sec = NULL;
static lv_obj_t *s_cmf_steps_arc = NULL;
static lv_obj_t *s_cmf_batt_arc = NULL;
static lv_obj_t *s_analog_h_line = NULL;
static lv_obj_t *s_analog_m_line = NULL;
static lv_point_t s_analog_h_pts[2] = {{205, 251}, {205, 175}};
static lv_point_t s_analog_m_pts[2] = {{205, 251}, {205, 125}};
static lv_obj_t *s_eye_l_pupil = NULL;
static lv_obj_t *s_eye_r_pupil = NULL;
static int16_t s_eye_l_cx = 122, s_eye_l_cy = 200;
static int16_t s_eye_r_cx = 264, s_eye_r_cy = 200;

static void reset_wf_ptrs(void) {
    s_lbl_hh = s_lbl_mm = s_lbl_ampm = s_lbl_sec = s_lbl_time = s_lbl_date = NULL;
    s_lbl_steps = s_lbl_hr = s_lbl_batt = NULL;
    s_fill_rect = s_dot_sec = s_cmf_steps_arc = s_cmf_batt_arc = NULL;
    s_analog_h_line = s_analog_m_line = NULL;
    s_eye_l_pupil = s_eye_r_pupil = NULL;
}

static void wf_long_press_cb(lv_event_t *e) {
    (void)e;
    ui_wf_open_picker();
}

static void build_wf_duo(lv_obj_t *parent) {
    lv_obj_t *wf_duo_du_blk_h_0 = ui_mk_rect(parent, 16, 40, 180, 180, 0x141416, 14, false);
    (void)wf_duo_du_blk_h_0;
    lv_obj_t *wf_duo_du_blk_m_1 = ui_mk_rect(parent, 214, 70, 180, 180, 0xFF4F00, 14, false);
    (void)wf_duo_du_blk_m_1;
    lv_obj_t *wf_duo_du_hh_2 = ui_mk_label(parent, 16, 40, 180, 180, "10", &ui_font_doto_112, 0xFFFFFF, LV_TEXT_ALIGN_CENTER);
    (void)wf_duo_du_hh_2;
    s_lbl_hh = wf_duo_du_hh_2;
    lv_obj_t *wf_duo_du_mm_3 = ui_mk_label(parent, 214, 70, 180, 180, "38", &ui_font_doto_112, 0x000000, LV_TEXT_ALIGN_CENTER);
    (void)wf_duo_du_mm_3;
    s_lbl_mm = wf_duo_du_mm_3;
    lv_obj_t *wf_duo_du_pill_4 = ui_mk_rect(parent, 16, 270, 180, 56, 0x141416, 14, false);
    (void)wf_duo_du_pill_4;
    lv_obj_t *wf_duo_du_date_5 = ui_mk_label(parent, 16, 285, 180, 26, "TUE 06 DEC", &ui_font_inter_sb_22, 0xFFFFFF, LV_TEXT_ALIGN_CENTER);
    (void)wf_duo_du_date_5;
    s_lbl_date = wf_duo_du_date_5;
    lv_obj_t *wf_duo_du_c1_6 = ui_mk_rect(parent, 206, 266, 88, 88, 0x141416, 14, false);
    (void)wf_duo_du_c1_6;
    lv_obj_t *wf_duo_du_c1_i_7 = ui_mk_img(parent, 234, 278, &ui_ic_steps, 0xFFFFFF, true);
    (void)wf_duo_du_c1_i_7;
    lv_obj_t *wf_duo_du_c1_v_8 = ui_mk_label(parent, 206, 314, 88, 26, "0", &ui_font_inter_med_22, 0xFFFFFF, LV_TEXT_ALIGN_CENTER);
    (void)wf_duo_du_c1_v_8;
    s_lbl_steps = wf_duo_du_c1_v_8;
    lv_obj_t *wf_duo_du_c2_9 = ui_mk_rect(parent, 306, 266, 88, 88, 0x141416, 14, false);
    (void)wf_duo_du_c2_9;
    lv_obj_t *wf_duo_du_c2_i_10 = ui_mk_img(parent, 334, 278, &ui_ic_battery, 0xFFFFFF, true);
    (void)wf_duo_du_c2_i_10;
    lv_obj_t *wf_duo_du_c2_v_11 = ui_mk_label(parent, 306, 314, 88, 26, "86%", &ui_font_inter_med_22, 0xFFFFFF, LV_TEXT_ALIGN_CENTER);
    (void)wf_duo_du_c2_v_11;
    s_lbl_batt = wf_duo_du_c2_v_11;
    lv_obj_t *wf_duo_du_bt_12 = ui_mk_img(parent, 370, 20, &ui_ic_bt, 0xFFFFFF, true);
    (void)wf_duo_du_bt_12;
}

static void build_wf_fill(lv_obj_t *parent) {
    lv_obj_t *wf_fill_fl_fill_0 = ui_mk_rect(parent, 0, 330, 410, 172, 0xFF4F00, 0, false);
    (void)wf_fill_fl_fill_0;
    s_fill_rect = wf_fill_fl_fill_0;
    lv_obj_t *wf_fill_fl_hh_1 = ui_mk_label(parent, 16, 56, 220, 160, "10", &ui_font_doto_160, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)wf_fill_fl_hh_1;
    s_lbl_hh = wf_fill_fl_hh_1;
    lv_obj_t *wf_fill_fl_mm_2 = ui_mk_label(parent, 16, 216, 220, 160, "38", &ui_font_doto_160, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)wf_fill_fl_mm_2;
    s_lbl_mm = wf_fill_fl_mm_2;
    lv_obj_t *wf_fill_fl_date_3 = ui_mk_label(parent, 16, 26, 200, 26, "TUE 06 DEC", &ui_font_inter_sb_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    (void)wf_fill_fl_date_3;
    s_lbl_date = wf_fill_fl_date_3;
    lv_obj_t *wf_fill_fl_bt_4 = ui_mk_img(parent, 308, 26, &ui_ic_bt, 0xFFFFFF, true);
    (void)wf_fill_fl_bt_4;
    lv_obj_t *wf_fill_fl_batt_i_5 = ui_mk_img(parent, 352, 26, &ui_ic_battery, 0xFFFFFF, true);
    (void)wf_fill_fl_batt_i_5;
    lv_obj_t *wf_fill_fl_batt_v_6 = ui_mk_label(parent, 258, 28, 44, 26, "86%", &ui_font_inter_med_22, 0xFFFFFF, LV_TEXT_ALIGN_RIGHT);
    (void)wf_fill_fl_batt_v_6;
    s_lbl_batt = wf_fill_fl_batt_v_6;
    lv_obj_t *wf_fill_fl_sc_7 = ui_mk_label(parent, 16, 408, 200, 26, "STEPS", &ui_font_inter_sb_22, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)wf_fill_fl_sc_7;
    lv_obj_t *wf_fill_fl_sv_8 = ui_mk_label(parent, 16, 436, 150, 26, "0", &ui_font_inter_med_22, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)wf_fill_fl_sv_8;
    s_lbl_steps = wf_fill_fl_sv_8;
}

static void build_wf_dots(lv_obj_t *parent) {
    lv_obj_t *wf_dots_pd_ring_0 = ui_mk_img(parent, 0, 0, &ui_wf_dots_face, 0xFFFFFF, false);
    (void)wf_dots_pd_ring_0;
    lv_obj_t *wf_dots_pd_dot_1 = ui_mk_rect(parent, 200, 12, 10, 10, 0xFF4F00, 5, false);
    (void)wf_dots_pd_dot_1;
    s_dot_sec = wf_dots_pd_dot_1;
    lv_obj_t *wf_dots_pd_t_s0_2 = ui_mk_label(parent, 37, 170, 136, 116, "10", &ui_font_doto_112, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)wf_dots_pd_t_s0_2;
    s_lbl_time = wf_dots_pd_t_s0_2;
    lv_obj_t *wf_dots_pd_t_c0a_3 = ui_mk_rect(parent, 200, 208, 10, 10, 0xFFFFFF, 2, false);
    (void)wf_dots_pd_t_c0a_3;
    lv_obj_t *wf_dots_pd_t_c0b_4 = ui_mk_rect(parent, 200, 240, 10, 10, 0xFFFFFF, 2, false);
    (void)wf_dots_pd_t_c0b_4;
    lv_obj_t *wf_dots_pd_t_s1_5 = ui_mk_label(parent, 239, 170, 136, 116, "38", &ui_font_doto_112, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)wf_dots_pd_t_s1_5;
    lv_obj_t *wf_dots_pd_date_6 = ui_mk_label(parent, 105, 300, 200, 26, "TUE 06 DEC", &ui_font_inter_sb_22, 0x8E8E93, LV_TEXT_ALIGN_CENTER);
    (void)wf_dots_pd_date_6;
    s_lbl_date = wf_dots_pd_date_6;
    lv_obj_t *wf_dots_pd_sc_7 = ui_mk_label(parent, 105, 330, 200, 26, "STEPS", &ui_font_inter_sb_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    (void)wf_dots_pd_sc_7;
    lv_obj_t *wf_dots_pd_sv_8 = ui_mk_label(parent, 105, 358, 200, 26, "0", &ui_font_inter_med_22, 0xFFFFFF, LV_TEXT_ALIGN_CENTER);
    (void)wf_dots_pd_sv_8;
    s_lbl_steps = wf_dots_pd_sv_8;
    lv_obj_t *wf_dots_pd_bt_9 = ui_mk_img(parent, 191, 24, &ui_ic_bt, 0xFFFFFF, true);
    (void)wf_dots_pd_bt_9;
    lv_obj_t *wf_dots_pd_batt_i_10 = ui_mk_img(parent, 332, 446, &ui_ic_battery, 0xFFFFFF, true);
    (void)wf_dots_pd_batt_i_10;
    lv_obj_t *wf_dots_pd_batt_v_11 = ui_mk_label(parent, 270, 450, 56, 24, "86%", &ui_font_inter_med_22, 0xFFFFFF, LV_TEXT_ALIGN_RIGHT);
    (void)wf_dots_pd_batt_v_11;
    s_lbl_batt = wf_dots_pd_batt_v_11;
}

static void build_wf_analog(lv_obj_t *parent) {
    lv_obj_t *wf_analog_an_dial_0 = ui_mk_img(parent, 0, 0, &ui_wf_analog_dial, 0xFFFFFF, false);
    (void)wf_analog_an_dial_0;
    lv_obj_t *wf_an_h_1 = lv_line_create(parent);
    lv_obj_set_style_line_color(wf_an_h_1, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_line_width(wf_an_h_1, 8, LV_PART_MAIN);
    lv_obj_set_style_line_rounded(wf_an_h_1, true, LV_PART_MAIN);
    lv_line_set_points(wf_an_h_1, s_analog_h_pts, 2);
    s_analog_h_line = wf_an_h_1;
    lv_obj_t *wf_an_m_2 = lv_line_create(parent);
    lv_obj_set_style_line_color(wf_an_m_2, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_line_width(wf_an_m_2, 5, LV_PART_MAIN);
    lv_obj_set_style_line_rounded(wf_an_m_2, true, LV_PART_MAIN);
    lv_line_set_points(wf_an_m_2, s_analog_m_pts, 2);
    s_analog_m_line = wf_an_m_2;
    lv_obj_t *wf_analog_an_c_3 = ui_mk_rect(parent, 193, 239, 24, 24, 0xFF4F00, 12, false);
    (void)wf_analog_an_c_3;
    lv_obj_t *wf_analog_an_s_4 = ui_mk_rect(parent, 200, 96, 10, 10, 0xFF4F00, 5, false);
    (void)wf_analog_an_s_4;
    s_dot_sec = wf_analog_an_s_4;
    lv_obj_t *wf_analog_an_dw_5 = ui_mk_rect(parent, 330, 231, 60, 40, 0x141416, 10, false);
    (void)wf_analog_an_dw_5;
    lv_obj_t *wf_analog_an_dv_6 = ui_mk_label(parent, 330, 237, 60, 28, "06", &ui_font_inter_med_22, 0xFFFFFF, LV_TEXT_ALIGN_CENTER);
    (void)wf_analog_an_dv_6;
    s_lbl_date = wf_analog_an_dv_6;
    lv_obj_t *wf_analog_an_st_i_7 = ui_mk_img(parent, 30, 440, &ui_ic_steps, 0xFFFFFF, true);
    (void)wf_analog_an_st_i_7;
    lv_obj_t *wf_analog_an_st_v_8 = ui_mk_label(parent, 70, 444, 100, 26, "0", &ui_font_inter_med_22, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)wf_analog_an_st_v_8;
    s_lbl_steps = wf_analog_an_st_v_8;
    lv_obj_t *wf_analog_an_ba_i_9 = ui_mk_img(parent, 200, 440, &ui_ic_battery, 0xFFFFFF, true);
    (void)wf_analog_an_ba_i_9;
    lv_obj_t *wf_analog_an_ba_v_10 = ui_mk_label(parent, 240, 444, 60, 26, "86%", &ui_font_inter_med_22, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)wf_analog_an_ba_v_10;
    s_lbl_batt = wf_analog_an_ba_v_10;
    lv_obj_t *wf_analog_an_bt_11 = ui_mk_img(parent, 330, 440, &ui_ic_bt, 0xFFFFFF, true);
    (void)wf_analog_an_bt_11;
}

static void build_wf_eyes(lv_obj_t *parent) {
    lv_obj_t *wf_eyes_ey_l_0 = ui_mk_rect(parent, 36, 60, 150, 180, 0xFFFFFF, 14, false);
    (void)wf_eyes_ey_l_0;
    lv_obj_t *wf_eyes_ey_r_1 = ui_mk_rect(parent, 224, 60, 150, 180, 0xFFFFFF, 14, false);
    (void)wf_eyes_ey_r_1;
    lv_obj_t *wf_eyes_ey_pl_2 = ui_mk_rect(parent, 81, 130, 60, 60, 0x000000, 14, false);
    (void)wf_eyes_ey_pl_2;
    s_eye_l_pupil = wf_eyes_ey_pl_2;
    s_eye_l_cx = 81; s_eye_l_cy = 130;
    lv_obj_t *wf_eyes_ey_pr_3 = ui_mk_rect(parent, 269, 130, 60, 60, 0x000000, 14, false);
    (void)wf_eyes_ey_pr_3;
    s_eye_r_pupil = wf_eyes_ey_pr_3;
    s_eye_r_cx = 269; s_eye_r_cy = 130;
    lv_obj_t *wf_eyes_ey_lid_l_4 = ui_mk_rect(parent, 36, 60, 150, 90, 0x000000, 14, false);
    (void)wf_eyes_ey_lid_l_4;
    lv_obj_t *wf_eyes_ey_lid_r_5 = ui_mk_rect(parent, 224, 60, 150, 90, 0x000000, 14, false);
    (void)wf_eyes_ey_lid_r_5;
    lv_obj_t *wf_eyes_ey_t_s0_6 = ui_mk_label(parent, 157, 270, 40, 38, "10", &ui_font_inter_sb_32, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)wf_eyes_ey_t_s0_6;
    lv_obj_t *wf_eyes_ey_t_c0a_7 = ui_mk_rect(parent, 202, 283, 6, 6, 0xFFFFFF, 2, false);
    (void)wf_eyes_ey_t_c0a_7;
    lv_obj_t *wf_eyes_ey_t_c0b_8 = ui_mk_rect(parent, 202, 293, 6, 6, 0xFFFFFF, 2, false);
    (void)wf_eyes_ey_t_c0b_8;
    lv_obj_t *wf_eyes_ey_t_s1_9 = ui_mk_label(parent, 215, 270, 40, 38, "38", &ui_font_inter_sb_32, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)wf_eyes_ey_t_s1_9;
    lv_obj_t *wf_eyes_ey_date_10 = ui_mk_label(parent, 16, 316, 378, 26, "TUE 06 DEC", &ui_font_inter_sb_22, 0x8E8E93, LV_TEXT_ALIGN_CENTER);
    (void)wf_eyes_ey_date_10;
    s_lbl_date = wf_eyes_ey_date_10;
    lv_obj_t *wf_eyes_ey_st_i_11 = ui_mk_img(parent, 60, 364, &ui_ic_steps, 0xFFFFFF, true);
    (void)wf_eyes_ey_st_i_11;
    lv_obj_t *wf_eyes_ey_st_v_12 = ui_mk_label(parent, 100, 368, 110, 26, "0", &ui_font_inter_med_22, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)wf_eyes_ey_st_v_12;
    s_lbl_steps = wf_eyes_ey_st_v_12;
    lv_obj_t *wf_eyes_ey_ba_i_13 = ui_mk_img(parent, 230, 364, &ui_ic_battery, 0xFFFFFF, true);
    (void)wf_eyes_ey_ba_i_13;
    lv_obj_t *wf_eyes_ey_ba_v_14 = ui_mk_label(parent, 270, 368, 64, 26, "86%", &ui_font_inter_med_22, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)wf_eyes_ey_ba_v_14;
    s_lbl_batt = wf_eyes_ey_ba_v_14;
    lv_obj_t *wf_eyes_ey_bt_15 = ui_mk_img(parent, 344, 364, &ui_ic_bt, 0xFFFFFF, true);
    (void)wf_eyes_ey_bt_15;
}

static void build_wf_bento(lv_obj_t *parent) {
    lv_obj_t *wf_bento_be_t_0 = ui_mk_label(parent, 24, 20, 240, 60, "10:38", &ui_font_inter_sb_56, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)wf_bento_be_t_0;
    s_lbl_time = wf_bento_be_t_0;
    lv_obj_t *wf_bento_be_st_c_1 = ui_mk_rect(parent, 16, 100, 184, 150, 0x141416, 14, false);
    (void)wf_bento_be_st_c_1;
    lv_obj_t *wf_bento_be_st_i_2 = ui_mk_img(parent, 32, 112, &ui_ic_steps, 0xFFFFFF, true);
    (void)wf_bento_be_st_i_2;
    lv_obj_t *wf_bento_be_st_cap_3 = ui_mk_label(parent, 32, 148, 152, 26, "STEPS", &ui_font_inter_sb_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    (void)wf_bento_be_st_cap_3;
    lv_obj_t *wf_bento_be_st_v_4 = ui_mk_label(parent, 32, 180, 152, 60, "--", &ui_font_inter_sb_56, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)wf_bento_be_st_v_4;
    s_lbl_steps = wf_bento_be_st_v_4;
    lv_obj_t *wf_bento_be_hr_c_5 = ui_mk_rect(parent, 210, 100, 184, 150, 0x141416, 14, false);
    (void)wf_bento_be_hr_c_5;
    lv_obj_t *wf_bento_be_hr_i_6 = ui_mk_img(parent, 226, 112, &ui_ic_heart, 0xFFFFFF, true);
    (void)wf_bento_be_hr_i_6;
    lv_obj_t *wf_bento_be_hr_cap_7 = ui_mk_label(parent, 226, 148, 152, 26, "BPM", &ui_font_inter_sb_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    (void)wf_bento_be_hr_cap_7;
    lv_obj_t *wf_bento_be_hr_v_8 = ui_mk_label(parent, 226, 180, 152, 60, "--", &ui_font_inter_sb_56, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)wf_bento_be_hr_v_8;
    s_lbl_hr = wf_bento_be_hr_v_8;
    lv_obj_t *wf_bento_be_ba_c_9 = ui_mk_rect(parent, 16, 260, 184, 150, 0x141416, 14, false);
    (void)wf_bento_be_ba_c_9;
    lv_obj_t *wf_bento_be_ba_i_10 = ui_mk_img(parent, 32, 272, &ui_ic_battery, 0xFFFFFF, true);
    (void)wf_bento_be_ba_i_10;
    lv_obj_t *wf_bento_be_ba_cap_11 = ui_mk_label(parent, 32, 308, 152, 26, "BATTERY", &ui_font_inter_sb_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    (void)wf_bento_be_ba_cap_11;
    lv_obj_t *wf_bento_be_ba_v_12 = ui_mk_label(parent, 32, 340, 152, 60, "--%", &ui_font_inter_sb_56, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)wf_bento_be_ba_v_12;
    s_lbl_batt = wf_bento_be_ba_v_12;
    lv_obj_t *wf_bento_be_wx_c_13 = ui_mk_rect(parent, 210, 260, 184, 150, 0x141416, 14, false);
    (void)wf_bento_be_wx_c_13;
    lv_obj_t *wf_bento_be_wx_i_14 = ui_mk_img(parent, 226, 272, &ui_ic_moon, 0xFFFFFF, true);
    (void)wf_bento_be_wx_i_14;
    lv_obj_t *wf_bento_be_wx_cap_15 = ui_mk_label(parent, 226, 308, 152, 26, "TEMP", &ui_font_inter_sb_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    (void)wf_bento_be_wx_cap_15;
    lv_obj_t *wf_bento_be_wx_v_16 = ui_mk_label(parent, 226, 340, 152, 60, "27", &ui_font_inter_sb_56, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)wf_bento_be_wx_v_16;
    lv_obj_t *wf_bento_be_date_17 = ui_mk_label(parent, 16, 436, 200, 26, "TUE 06 DEC", &ui_font_inter_sb_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    (void)wf_bento_be_date_17;
    s_lbl_date = wf_bento_be_date_17;
    lv_obj_t *wf_bento_be_bt_18 = ui_mk_img(parent, 352, 436, &ui_ic_bt, 0xFFFFFF, true);
    (void)wf_bento_be_bt_18;
}

static void build_wf_cmf_dot(lv_obj_t *parent) {
    // Top Row: Orange dot + Date (left), Phone pill (right)
    ui_mk_rect(parent, 20, 38, 10, 10, 0xFF4F00, 5, false);
    s_lbl_date = ui_mk_label(parent, 38, 28, 180, 30, "WED 15 JUL", &ui_font_inter_sb_22, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    ui_mk_rect(parent, 252, 24, 138, 38, 0x141416, 14, false);
    ui_mk_rect(parent, 266, 38, 10, 10, 0x30D158, 5, false);
    ui_mk_label(parent, 284, 30, 96, 28, "PHONE", &ui_font_inter_sb_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    // Left Column: Exact v1 5x7 Circular Dot-Matrix 96px Clock + AM/SEC
    s_lbl_hh = ui_mk_label(parent, 18, 112, 132, 98, "10", &ui_font_montserrat_96, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    s_lbl_ampm = ui_mk_label(parent, 152, 122, 50, 28, "AM", &ui_font_inter_sb_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    s_lbl_mm = ui_mk_label(parent, 18, 222, 132, 98, "09", &ui_font_montserrat_96, 0xFF4F00, LV_TEXT_ALIGN_LEFT);
    s_lbl_sec = ui_mk_label(parent, 152, 248, 50, 30, "34", &ui_font_inter_sb_22, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    ui_mk_label(parent, 152, 278, 50, 26, "SEC", &ui_font_inter_med_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    // Right Column: 2 Stacked Cards with exact v1 24x24 CMF icons
    ui_mk_rect(parent, 206, 118, 184, 104, 0x141416, 14, false);
    s_cmf_steps_arc = ui_mk_arc(parent, 214, 142, 56, 56, 84, 5, 0x2C2C30, 0xFF4F00);
    ui_mk_img(parent, 230, 158, &ui_img_cmf_pill_steps_ico, 0xFFFFFF, true);
    s_lbl_steps = ui_mk_label(parent, 278, 144, 104, 28, "--", &ui_font_inter_sb_22, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    ui_mk_label(parent, 278, 176, 104, 26, "STEPS", &ui_font_inter_med_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    ui_mk_rect(parent, 206, 236, 184, 104, 0x141416, 14, false);
    s_cmf_batt_arc = ui_mk_arc(parent, 214, 260, 56, 56, 0, 5, 0x2C2C30, 0xFFFFFF);
    ui_mk_img(parent, 230, 276, &ui_img_cmf_pill_batt_ico, 0xFF4F00, true);
    s_lbl_batt = ui_mk_label(parent, 278, 262, 104, 28, "--%", &ui_font_inter_sb_22, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    ui_mk_label(parent, 278, 294, 104, 26, "POWER", &ui_font_inter_med_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    // Bottom Horizon Pill: exact v1 Heart & Sun 24x24 icons
    ui_mk_rect(parent, 40, 392, 330, 66, 0x141416, 14, false);
    ui_mk_img(parent, 66, 413, &ui_img_cmf_home_hr_ico, 0xFF4F00, true);
    s_lbl_hr = ui_mk_label(parent, 100, 412, 104, 28, "-- BPM", &ui_font_inter_sb_22, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    ui_mk_rect(parent, 210, 413, 2, 24, 0x2C2C30, 0, false);
    ui_mk_img(parent, 228, 413, &ui_img_cmf_home_wx_ico, 0xFFFFFF, true);
    ui_mk_label(parent, 262, 412, 80, 28, "--C", &ui_font_inter_sb_22, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
}

void ui_wf_build(lv_obj_t *home_tile, uint8_t wf_idx) {
    if (!home_tile) return;
    if (wf_idx >= UI_WF_COUNT) wf_idx = 0;
    s_active_wf = wf_idx;
    reset_wf_ptrs();
    if (s_wf_container) {
        lv_obj_del(s_wf_container);
        s_wf_container = NULL;
    }
    s_wf_container = ui_mk_rect(home_tile, 0, 0, 410, 502, 0x000000, 0, true);
    lv_obj_add_event_cb(s_wf_container, wf_long_press_cb, LV_EVENT_LONG_PRESSED, NULL);
    switch (wf_idx) {
        case 0: build_wf_duo(s_wf_container); break;
        case 1: build_wf_fill(s_wf_container); break;
        case 2: build_wf_dots(s_wf_container); break;
        case 3: build_wf_analog(s_wf_container); break;
        case 4: build_wf_eyes(s_wf_container); break;
        case 5: build_wf_bento(s_wf_container); break;
        case 6: build_wf_cmf_dot(s_wf_container); break;
        default: build_wf_duo(s_wf_container); break;
    }
    ui_wf_update_metrics(dm_get_steps(), dm_get_hr_bpm(), (uint8_t)(dm_get_soc_pct() + 0.5f), dm_get_ble_connected());
}

uint8_t ui_wf_get_active(void) { return s_active_wf; }

// ── Galaxy Watch style Watchface Picker ────────────────────────────────────
static const char *s_wf_names[UI_WF_COUNT] = {
    "DUO BLOCKS", "FILL LEVEL", "PERIMETER DOTS", "ANALOG SKELETON", "EYES", "BENTO", "CMF NOTHING"
};
static const lv_img_dsc_t *s_wf_thumbs[UI_WF_COUNT] = {
    &ui_thumb_wf_duo, &ui_thumb_wf_fill, &ui_thumb_wf_dots,
    &ui_thumb_wf_analog, &ui_thumb_wf_eyes, &ui_thumb_wf_bento, &ui_thumb_wf_cmf_dot
};
static lv_obj_t *s_picker_scr = NULL;
static lv_obj_t *s_picker_thumb = NULL;
static lv_obj_t *s_picker_name = NULL;
static uint8_t s_picker_idx = 0;

static void picker_refresh(void) {
    if (s_picker_thumb) lv_img_set_src(s_picker_thumb, s_wf_thumbs[s_picker_idx]);
    if (s_picker_name) lv_label_set_text(s_picker_name, s_wf_names[s_picker_idx]);
}

static void picker_prev_cb(lv_event_t *e) {
    (void)e;
    s_picker_idx = (s_picker_idx == 0) ? (UI_WF_COUNT - 1) : (s_picker_idx - 1);
    picker_refresh();
}

static void picker_next_cb(lv_event_t *e) {
    (void)e;
    s_picker_idx = (s_picker_idx + 1) % UI_WF_COUNT;
    picker_refresh();
}

static void picker_select_cb(lv_event_t *e) {
    (void)e;
    ui_set_watchface(s_picker_idx);
    ui_return_home_screen();
}

void ui_wf_open_picker(void) {
    s_picker_idx = s_active_wf;
    s_picker_scr = lv_obj_create(NULL);
    lv_obj_set_style_bg_color(s_picker_scr, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(s_picker_scr, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_clear_flag(s_picker_scr, LV_OBJ_FLAG_SCROLLABLE);

    ui_mk_label(s_picker_scr, 16, 20, 378, 34, "WATCHFACE", &ui_font_inter_sb_22, 0x8E8E93, LV_TEXT_ALIGN_CENTER);
    s_picker_thumb = ui_mk_img(s_picker_scr, 125, 76, s_wf_thumbs[s_picker_idx], 0xFFFFFF, false);
    s_picker_name = ui_mk_label(s_picker_scr, 16, 294, 378, 38, s_wf_names[s_picker_idx], &ui_font_inter_sb_32, 0xFFFFFF, LV_TEXT_ALIGN_CENTER);

    lv_obj_t *btn_prev = ui_mk_btn(s_picker_scr, 20, 140, 80, 80, "<", 0x1E1E22, 0xFFFFFF, &ui_font_inter_sb_32, 14);
    lv_obj_add_event_cb(btn_prev, picker_prev_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_t *btn_next = ui_mk_btn(s_picker_scr, 310, 140, 80, 80, ">", 0x1E1E22, 0xFFFFFF, &ui_font_inter_sb_32, 14);
    lv_obj_add_event_cb(btn_next, picker_next_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_t *btn_sel = ui_mk_btn(s_picker_scr, 75, 366, 260, 82, "SELECT", 0xFF4F00, 0xFFFFFF, &ui_font_inter_sb_32, 14);
    lv_obj_add_event_cb(btn_sel, picker_select_cb, LV_EVENT_CLICKED, NULL);

    lv_scr_load_anim(s_picker_scr, LV_SCR_LOAD_ANIM_FADE_IN, 160, 0, false);
}

bool ui_wf_shows_seconds(void) {
    if (s_active_wf == 6 && s_lbl_sec) return true;
    if ((s_active_wf == 2 || s_active_wf == 3) && s_dot_sec) return true;
    return false;
}

bool ui_wf_get_sec_bounds(lv_area_t *out) {
    if (!out) return false;
    lv_obj_t *obj = (s_active_wf == 6) ? s_lbl_sec : ((s_active_wf == 2 || s_active_wf == 3) ? s_dot_sec : NULL);
    if (!obj) return false;
    lv_obj_get_coords(obj, out);
    return true;
}

void ui_wf_update_time(uint8_t h, uint8_t m, uint8_t s, const char *date_str) {
    char buf[16];
    if (s_lbl_hh) {
        snprintf(buf, sizeof(buf), "%02u", (unsigned)h);
        if (strcmp(lv_label_get_text(s_lbl_hh), buf) != 0) lv_label_set_text(s_lbl_hh, buf);
    }
    if (s_lbl_mm) {
        snprintf(buf, sizeof(buf), "%02u", (unsigned)m);
        if (strcmp(lv_label_get_text(s_lbl_mm), buf) != 0) lv_label_set_text(s_lbl_mm, buf);
    }
    if (s_lbl_ampm) {
        const char *ap = (h >= 12) ? "PM" : "AM";
        if (strcmp(lv_label_get_text(s_lbl_ampm), ap) != 0) lv_label_set_text(s_lbl_ampm, ap);
    }
    if (s_lbl_sec) {
        snprintf(buf, sizeof(buf), "%02u", (unsigned)s);
        if (strcmp(lv_label_get_text(s_lbl_sec), buf) != 0) lv_label_set_text(s_lbl_sec, buf);
    }
    if (s_lbl_time) {
        snprintf(buf, sizeof(buf), "%02u:%02u", (unsigned)h, (unsigned)m);
        if (strcmp(lv_label_get_text(s_lbl_time), buf) != 0) lv_label_set_text(s_lbl_time, buf);
    }
    if (s_lbl_date && date_str) {
        if (strcmp(lv_label_get_text(s_lbl_date), date_str) != 0) lv_label_set_text(s_lbl_date, date_str);
    }
    if (s_active_wf == 2 && s_dot_sec) {
        // Perimeter dot around ellipse (center 205, 251, rx=176, ry=206)
        float ang = ((float)s * 6.0f - 90.0f) * 0.01745329f;
        lv_coord_t dx = (lv_coord_t)(205.0f + 176.0f * cosf(ang) - 6.0f);
        lv_coord_t dy = (lv_coord_t)(251.0f + 206.0f * sinf(ang) - 6.0f);
        lv_obj_set_pos(s_dot_sec, dx, dy);
    }
    if (s_active_wf == 3 && s_analog_h_line && s_analog_m_line) {
        float h_ang = (((float)(h % 12) + (float)m / 60.0f) * 30.0f - 90.0f) * 0.01745329f;
        float m_ang = ((float)m * 6.0f - 90.0f) * 0.01745329f;
        s_analog_h_pts[1].x = (lv_coord_t)(205.0f + 85.0f * cosf(h_ang));
        s_analog_h_pts[1].y = (lv_coord_t)(251.0f + 85.0f * sinf(h_ang));
        s_analog_m_pts[1].x = (lv_coord_t)(205.0f + 130.0f * cosf(m_ang));
        s_analog_m_pts[1].y = (lv_coord_t)(251.0f + 130.0f * sinf(m_ang));
        lv_line_set_points(s_analog_h_line, s_analog_h_pts, 2);
        lv_line_set_points(s_analog_m_line, s_analog_m_pts, 2);
        if (s_dot_sec) {
            float s_ang = ((float)s * 6.0f - 90.0f) * 0.01745329f;
            lv_obj_set_pos(s_dot_sec, (lv_coord_t)(205.0f + 150.0f * cosf(s_ang) - 5.0f),
                           (lv_coord_t)(251.0f + 150.0f * sinf(s_ang) - 5.0f));
        }
    }
}

void ui_wf_update_metrics(uint32_t steps, uint16_t bpm, uint8_t batt_pct, bool ble_conn) {
    (void)ble_conn;
    char buf[24];
    if (s_lbl_steps) {
        snprintf(buf, sizeof(buf), "%lu", (unsigned long)steps);
        lv_label_set_text(s_lbl_steps, buf);
    }
    if (s_lbl_hr) {
        if (bpm == 0) {
            lv_label_set_text(s_lbl_hr, (s_active_wf == 6) ? "-- BPM" : "--");
        } else {
            if (s_active_wf == 6) snprintf(buf, sizeof(buf), "%u BPM", (unsigned)bpm);
            else snprintf(buf, sizeof(buf), "%u", (unsigned)bpm);
            lv_label_set_text(s_lbl_hr, buf);
        }
    }
    if (s_lbl_batt) {
        if (batt_pct == 0) {
            lv_label_set_text(s_lbl_batt, "--%");
        } else {
            snprintf(buf, sizeof(buf), "%u%%", (unsigned)batt_pct);
            lv_label_set_text(s_lbl_batt, buf);
        }
    }
    if (s_cmf_steps_arc) {
        uint32_t pct = (steps >= 10000) ? 100 : (steps * 100 / 10000);
        lv_arc_set_value(s_cmf_steps_arc, (int16_t)pct);
    }
    if (s_cmf_batt_arc) {
        lv_arc_set_value(s_cmf_batt_arc, (int16_t)batt_pct);
    }
    if (s_active_wf == 1 && s_fill_rect) {
        uint32_t pct = (steps >= 10000) ? 100 : (steps * 100 / 10000);
        lv_coord_t h = (lv_coord_t)(502 * pct / 100);
        if (h < 40) h = 40;
        lv_obj_set_pos(s_fill_rect, 0, 502 - h);
        lv_obj_set_size(s_fill_rect, 410, h);
    }
}

void ui_wf_update_imu_eyes(float ax_g, float ay_g) {
    if (s_active_wf != 4 || !s_eye_l_pupil || !s_eye_r_pupil) return;
    int16_t dx = (int16_t)(ax_g * 22.0f);
    int16_t dy = (int16_t)(ay_g * 22.0f);
    if (dx > 18) dx = 18;
    if (dx < -18) dx = -18;
    if (dy > 18) dy = 18;
    if (dy < -18) dy = -18;
    lv_obj_set_pos(s_eye_l_pupil, s_eye_l_cx + dx, s_eye_l_cy + dy);
    lv_obj_set_pos(s_eye_r_pupil, s_eye_r_cx + dx, s_eye_r_cy + dy);
}
