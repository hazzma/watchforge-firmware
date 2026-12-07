#include "ui_core.h"
#include "ui_helpers.h"
#include "ui_watchfaces.h"
#include "ui_apps.h"
#include "ui.h"
#include "data_model.h"
#include "pwr_manager.h"
#include <stdio.h>

lv_obj_t *ui_scr_main = NULL;
lv_obj_t *ui_main_tileview = NULL;
lv_obj_t *ui_tile_home_obj = NULL;
lv_obj_t *ui_cc_bright_slider = NULL;

static lv_obj_t *s_notif_badge_lbl = NULL;
static lv_obj_t *s_notif_c1_app = NULL, *s_notif_c1_time = NULL, *s_notif_c1_t = NULL, *s_notif_c1_p = NULL;
static lv_obj_t *s_notif_c2_app = NULL, *s_notif_c2_time = NULL, *s_notif_c2_t = NULL, *s_notif_c2_p = NULL;
static lv_obj_t *s_cc_batt_lbl = NULL, *s_cc_bt_ico = NULL, *s_cc_t1_ico = NULL;
static lv_obj_t *s_cc_dnd_rect = NULL, *s_cc_rtw_rect = NULL, *s_cc_bright_lbl = NULL;
static lv_obj_t *s_w_steps_lbl = NULL, *s_w_steps_goal_lbl = NULL, *s_w_steps_bar = NULL, *s_w_hr_lbl = NULL;
static uint8_t s_selected_notif_idx = 0;

uint8_t ui_core_get_selected_notif_idx(void) { return s_selected_notif_idx; }

static void notif_card_event_cb(lv_event_t *e) {
    s_selected_notif_idx = (uint8_t)(uintptr_t)lv_event_get_user_data(e);
    if (dm_notif_count() == 0) ui_apps_open("notif_empty");
    else ui_apps_open("notif_detail");
}

static void notif_clear_event_cb(lv_event_t *e) {
    (void)e;
    dm_notif_clear_all();
    ui_core_refresh_live();
}

static void cc_dnd_event_cb(lv_event_t *e) {
    (void)e;
    dm_set_dnd_en(!dm_get_dnd_en());
    ui_core_refresh_live();
}

static void cc_rtw_event_cb(lv_event_t *e) {
    (void)e;
    dm_set_raise_to_wake_en(!dm_get_raise_to_wake_en());
    ui_core_refresh_live();
}

void ui_core_refresh_live(void) {
    char buf[32];
    if (s_notif_badge_lbl) {
        snprintf(buf, sizeof(buf), "%u", (unsigned)dm_notif_count());
        lv_label_set_text(s_notif_badge_lbl, buf);
    }
    dm_notif_t n0, n1;
    if (s_notif_c1_app) {
        if (dm_notif_get(0, &n0)) {
            lv_label_set_text(s_notif_c1_app, n0.app);
            lv_label_set_text(s_notif_c1_time, n0.time_str);
            lv_label_set_text(s_notif_c1_t, n0.title);
            lv_label_set_text(s_notif_c1_p, n0.body);
        } else {
            lv_label_set_text(s_notif_c1_app, "NOTIFICATIONS");
            lv_label_set_text(s_notif_c1_time, "--");
            lv_label_set_text(s_notif_c1_t, "No notifications");
            lv_label_set_text(s_notif_c1_p, "Connect phone via BLE");
        }
    }
    if (s_notif_c2_app) {
        if (dm_notif_get(1, &n1)) {
            lv_label_set_text(s_notif_c2_app, n1.app);
            lv_label_set_text(s_notif_c2_time, n1.time_str);
            lv_label_set_text(s_notif_c2_t, n1.title);
            lv_label_set_text(s_notif_c2_p, n1.body);
        } else {
            lv_label_set_text(s_notif_c2_app, "--");
            lv_label_set_text(s_notif_c2_time, "--");
            lv_label_set_text(s_notif_c2_t, "--");
            lv_label_set_text(s_notif_c2_p, "");
        }
    }
    if (s_cc_batt_lbl) {
        float soc = dm_get_soc_pct();
        if (soc > 0.0f) snprintf(buf, sizeof(buf), "%u%%", (unsigned)(soc + 0.5f));
        else snprintf(buf, sizeof(buf), "--%%");
        lv_label_set_text(s_cc_batt_lbl, buf);
    }
    bool ble = dm_get_ble_connected();
    if (s_cc_bt_ico) {
        lv_img_set_src(s_cc_bt_ico, ble ? &ui_ic_bt : &ui_ic_bt_off);
        lv_obj_set_style_img_recolor(s_cc_bt_ico, lv_color_hex(ble ? 0x30D158 : 0xFF453A), LV_PART_MAIN);
    }
    if (s_cc_t1_ico) {
        lv_img_set_src(s_cc_t1_ico, ble ? &ui_ic_bt : &ui_ic_bt_off);
        lv_obj_set_style_img_recolor(s_cc_t1_ico, lv_color_hex(ble ? 0x30D158 : 0xFF453A), LV_PART_MAIN);
    }
    if (s_cc_dnd_rect) {
        lv_obj_set_style_bg_color(s_cc_dnd_rect, lv_color_hex(dm_get_dnd_en() ? 0xFF4F00 : 0x1E1E22), LV_PART_MAIN);
    }
    if (s_cc_rtw_rect) {
        lv_obj_set_style_bg_color(s_cc_rtw_rect, lv_color_hex(dm_get_raise_to_wake_en() ? 0xFF4F00 : 0x1E1E22), LV_PART_MAIN);
    }
    if (s_cc_bright_lbl) {
        snprintf(buf, sizeof(buf), "%u%%", (unsigned)dm_get_brightness_pct());
        lv_label_set_text(s_cc_bright_lbl, buf);
    }
    if (s_w_steps_lbl) {
        uint32_t st = dm_get_steps();
        uint32_t gl = dm_get_steps_goal();
        snprintf(buf, sizeof(buf), "%lu", (unsigned long)st);
        lv_label_set_text(s_w_steps_lbl, buf);
        if (s_w_steps_goal_lbl) {
            snprintf(buf, sizeof(buf), "Goal %luk", (unsigned long)(gl / 1000));
            lv_label_set_text(s_w_steps_goal_lbl, buf);
        }
        if (s_w_steps_bar && gl > 0) {
            uint32_t pct = (st >= gl) ? 100 : (st * 100 / gl);
            lv_bar_set_value(s_w_steps_bar, (int32_t)pct, LV_ANIM_OFF);
        }
    }
    if (s_w_hr_lbl) {
        uint16_t hr = dm_get_hr_bpm();
        if (hr > 0) snprintf(buf, sizeof(buf), "%u", (unsigned)hr);
        else snprintf(buf, sizeof(buf), "--");
        lv_label_set_text(s_w_hr_lbl, buf);
    }
}

static void app_open_event_cb(lv_event_t *e) {
    const char *app_id = (const char *)lv_event_get_user_data(e);
    if (app_id) ui_apps_open(app_id);
}

void ui_core_init(void) {
    ui_scr_main = lv_obj_create(NULL);
    lv_obj_set_style_bg_color(ui_scr_main, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_scr_main, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_clear_flag(ui_scr_main, LV_OBJ_FLAG_SCROLLABLE);

    ui_main_tileview = lv_tileview_create(ui_scr_main);
    lv_obj_set_size(ui_main_tileview, 410, 502);
    lv_obj_set_style_bg_opa(ui_main_tileview, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_scrollbar_mode(ui_main_tileview, LV_SCROLLBAR_MODE_OFF);
    lv_obj_clear_flag(ui_main_tileview, LV_OBJ_FLAG_GESTURE_BUBBLE);

    // Center (1,1): Active Watchface
    ui_tile_home_obj = lv_tileview_add_tile(ui_main_tileview, 1, 1, LV_DIR_ALL);
    lv_obj_clear_flag(ui_tile_home_obj, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_opa(ui_tile_home_obj, LV_OPA_TRANSP, LV_PART_MAIN);

    lv_obj_t *tile_notif = lv_tileview_add_tile(ui_main_tileview, 1, 0, LV_DIR_VER);
    lv_obj_set_style_bg_opa(tile_notif, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_clear_flag(tile_notif, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_t *tile_notif_n2_title_0 = ui_mk_label(tile_notif, 24, 16, 282, 38, "NOTIFICATIONS", &ui_font_inter_sb_32, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)tile_notif_n2_title_0;
    lv_obj_t *tile_notif_n2_badge_1 = ui_mk_rect(tile_notif, 324, 20, 70, 32, 0xFF4F00, 14, false);
    (void)tile_notif_n2_badge_1;
    lv_obj_t *tile_notif_n2_badge_v_2 = ui_mk_label(tile_notif, 324, 24, 70, 26, "0", &ui_font_inter_med_22, 0xFFFFFF, LV_TEXT_ALIGN_CENTER);
    s_notif_badge_lbl = tile_notif_n2_badge_v_2;
    lv_obj_t *tile_notif_n2_c1_c_3 = ui_mk_rect(tile_notif, 16, 70, 378, 120, 0x141416, 14, true);
    lv_obj_add_event_cb(tile_notif_n2_c1_c_3, notif_card_event_cb, LV_EVENT_CLICKED, (void *)0);
    lv_obj_t *tile_notif_n2_c1_i_4 = ui_mk_img(tile_notif, 28, 86, &ui_ic_bell, 0xFFFFFF, true);
    (void)tile_notif_n2_c1_i_4;
    lv_obj_t *tile_notif_n2_c1_app_5 = ui_mk_label(tile_notif, 88, 84, 200, 26, "NOTIFICATIONS", &ui_font_inter_med_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    s_notif_c1_app = tile_notif_n2_c1_app_5;
    lv_obj_t *tile_notif_n2_c1_time_6 = ui_mk_label(tile_notif, 290, 84, 88, 26, "--", &ui_font_inter_med_22, 0x8E8E93, LV_TEXT_ALIGN_RIGHT);
    s_notif_c1_time = tile_notif_n2_c1_time_6;
    lv_obj_t *tile_notif_n2_c1_t_7 = ui_mk_label(tile_notif, 88, 114, 290, 32, "No notifications", &ui_font_inter_med_28, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    s_notif_c1_t = tile_notif_n2_c1_t_7;
    lv_obj_t *tile_notif_n2_c1_p_8 = ui_mk_label(tile_notif, 88, 150, 290, 30, "Connect phone via BLE", &ui_font_inter_med_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    s_notif_c1_p = tile_notif_n2_c1_p_8;
    lv_obj_t *tile_notif_n2_c2_c_9 = ui_mk_rect(tile_notif, 16, 200, 378, 120, 0x141416, 14, true);
    lv_obj_add_event_cb(tile_notif_n2_c2_c_9, notif_card_event_cb, LV_EVENT_CLICKED, (void *)1);
    lv_obj_t *tile_notif_n2_c2_i_10 = ui_mk_img(tile_notif, 28, 216, &ui_ic_mic, 0xFFFFFF, true);
    (void)tile_notif_n2_c2_i_10;
    lv_obj_t *tile_notif_n2_c2_app_11 = ui_mk_label(tile_notif, 88, 214, 200, 26, "--", &ui_font_inter_med_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    s_notif_c2_app = tile_notif_n2_c2_app_11;
    lv_obj_t *tile_notif_n2_c2_time_12 = ui_mk_label(tile_notif, 290, 214, 88, 26, "--", &ui_font_inter_med_22, 0x8E8E93, LV_TEXT_ALIGN_RIGHT);
    s_notif_c2_time = tile_notif_n2_c2_time_12;
    lv_obj_t *tile_notif_n2_c2_t_13 = ui_mk_label(tile_notif, 88, 244, 290, 32, "--", &ui_font_inter_med_28, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    s_notif_c2_t = tile_notif_n2_c2_t_13;
    lv_obj_t *tile_notif_n2_c2_p_14 = ui_mk_label(tile_notif, 88, 280, 290, 30, "", &ui_font_inter_med_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    s_notif_c2_p = tile_notif_n2_c2_p_14;
    lv_obj_t *tile_notif_n2_clear_15 = ui_mk_rect(tile_notif, 16, 340, 378, 80, 0x1E1E22, 14, true);
    lv_obj_add_event_cb(tile_notif_n2_clear_15, notif_clear_event_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_t *tile_notif_n2_clear_t_16 = ui_mk_label(tile_notif, 16, 366, 378, 28, "CLEAR ALL", &ui_font_inter_med_28, 0xFFFFFF, LV_TEXT_ALIGN_CENTER);
    (void)tile_notif_n2_clear_t_16;

    lv_obj_t *tile_cc = lv_tileview_add_tile(ui_main_tileview, 1, 2, LV_DIR_VER);
    lv_obj_set_style_bg_opa(tile_cc, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_clear_flag(tile_cc, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_t *tile_cc_cc_batt_i_0 = ui_mk_img(tile_cc, 16, 18, &ui_ic_battery, 0xFFFFFF, true);
    (void)tile_cc_cc_batt_i_0;
    lv_obj_t *tile_cc_cc_batt_v_1 = ui_mk_label(tile_cc, 72, 26, 74, 32, "--%", &ui_font_inter_med_28, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    s_cc_batt_lbl = tile_cc_cc_batt_v_1;
    lv_obj_t *tile_cc_cc_bt_i_2 = ui_mk_img(tile_cc, 346, 18, &ui_ic_bt_off, 0xFF453A, true);
    s_cc_bt_ico = tile_cc_cc_bt_i_2;
    lv_obj_t *tile_cc_cc_t1_t_3 = ui_mk_rect(tile_cc, 16, 128, 184, 110, 0x1E1E22, 14, true);
    lv_obj_add_event_cb(tile_cc_cc_t1_t_3, app_open_event_cb, LV_EVENT_CLICKED, "set_connection");
    lv_obj_t *tile_cc_cc_t1_i_4 = ui_mk_img(tile_cc, 84, 144, &ui_ic_bt_off, 0xFF453A, true);
    s_cc_t1_ico = tile_cc_cc_t1_i_4;
    lv_obj_t *tile_cc_cc_t1_l_5 = ui_mk_label(tile_cc, 16, 198, 184, 26, "CONNECTION", &ui_font_inter_sb_22, 0x8E8E93, LV_TEXT_ALIGN_CENTER);
    (void)tile_cc_cc_t1_l_5;
    lv_obj_t *tile_cc_cc_t2_t_6 = ui_mk_rect(tile_cc, 210, 128, 184, 110, 0x1E1E22, 14, true);
    s_cc_dnd_rect = tile_cc_cc_t2_t_6;
    lv_obj_add_event_cb(tile_cc_cc_t2_t_6, cc_dnd_event_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_t *tile_cc_cc_t2_i_7 = ui_mk_img(tile_cc, 278, 144, &ui_ic_bell, 0xFFFFFF, true);
    (void)tile_cc_cc_t2_i_7;
    lv_obj_t *tile_cc_cc_t2_l_8 = ui_mk_label(tile_cc, 210, 198, 184, 26, "DND", &ui_font_inter_sb_22, 0x8E8E93, LV_TEXT_ALIGN_CENTER);
    (void)tile_cc_cc_t2_l_8;
    lv_obj_t *tile_cc_cc_t3_t_9 = ui_mk_rect(tile_cc, 16, 248, 184, 110, 0xFF4F00, 14, true);
    s_cc_rtw_rect = tile_cc_cc_t3_t_9;
    lv_obj_add_event_cb(tile_cc_cc_t3_t_9, cc_rtw_event_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_t *tile_cc_cc_t3_i_10 = ui_mk_img(tile_cc, 84, 264, &ui_ic_raise_wake, 0xFFFFFF, true);
    (void)tile_cc_cc_t3_i_10;
    lv_obj_t *tile_cc_cc_t3_l_11 = ui_mk_label(tile_cc, 16, 318, 184, 26, "RAISE WAKE", &ui_font_inter_sb_22, 0xFFFFFF, LV_TEXT_ALIGN_CENTER);
    (void)tile_cc_cc_t3_l_11;
    lv_obj_t *tile_cc_cc_t4_t_12 = ui_mk_rect(tile_cc, 210, 248, 184, 110, 0x1E1E22, 14, true);
    (void)tile_cc_cc_t4_t_12;
    lv_obj_add_event_cb(tile_cc_cc_t4_t_12, app_open_event_cb, LV_EVENT_CLICKED, "flashlight_on");
    lv_obj_t *tile_cc_cc_t4_i_13 = ui_mk_img(tile_cc, 278, 264, &ui_ic_flashlight, 0xFFFFFF, true);
    (void)tile_cc_cc_t4_i_13;
    lv_obj_t *tile_cc_cc_t4_l_14 = ui_mk_label(tile_cc, 210, 318, 184, 26, "FLASHLIGHT", &ui_font_inter_sb_22, 0x8E8E93, LV_TEXT_ALIGN_CENTER);
    (void)tile_cc_cc_t4_l_14;
    lv_obj_t *tile_cc_cc_t5_t_15 = ui_mk_rect(tile_cc, 16, 368, 184, 110, 0x1E1E22, 14, true);
    (void)tile_cc_cc_t5_t_15;
    lv_obj_add_event_cb(tile_cc_cc_t5_t_15, app_open_event_cb, LV_EVENT_CLICKED, "find_phone_idle");
    lv_obj_t *tile_cc_cc_t5_i_16 = ui_mk_img(tile_cc, 84, 384, &ui_ic_phone_find, 0xFFFFFF, true);
    (void)tile_cc_cc_t5_i_16;
    lv_obj_t *tile_cc_cc_t5_l_17 = ui_mk_label(tile_cc, 16, 438, 184, 26, "FIND PHONE", &ui_font_inter_sb_22, 0x8E8E93, LV_TEXT_ALIGN_CENTER);
    (void)tile_cc_cc_t5_l_17;
    lv_obj_t *tile_cc_cc_t6_t_18 = ui_mk_rect(tile_cc, 210, 368, 184, 110, 0x1E1E22, 14, true);
    (void)tile_cc_cc_t6_t_18;
    lv_obj_add_event_cb(tile_cc_cc_t6_t_18, app_open_event_cb, LV_EVENT_CLICKED, "settings_main");
    lv_obj_t *tile_cc_cc_t6_i_19 = ui_mk_img(tile_cc, 278, 384, &ui_ic_settings, 0xFFFFFF, true);
    (void)tile_cc_cc_t6_i_19;
    lv_obj_t *tile_cc_cc_t6_l_20 = ui_mk_label(tile_cc, 210, 438, 184, 26, "SETTINGS", &ui_font_inter_sb_22, 0x8E8E93, LV_TEXT_ALIGN_CENTER);
    (void)tile_cc_cc_t6_l_20;
    lv_obj_t *tile_cc_cc_bright_21 = ui_mk_slider(tile_cc, 16, 72, 300, 12, 80, 0xFF4F00, 0x141416);
    ui_cc_bright_slider = tile_cc_cc_bright_21;
    lv_obj_t *tile_cc_cc_bright_v_22 = ui_mk_label(tile_cc, 330, 68, 64, 32, "80%", &ui_font_inter_med_28, 0xFFFFFF, LV_TEXT_ALIGN_RIGHT);
    s_cc_bright_lbl = tile_cc_cc_bright_v_22;

    lv_obj_t *tile_widgets = lv_tileview_add_tile(ui_main_tileview, 2, 1, LV_DIR_HOR);
    lv_obj_set_style_bg_opa(tile_widgets, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_add_flag(tile_widgets, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_scroll_dir(tile_widgets, LV_DIR_VER);
    lv_obj_set_scrollbar_mode(tile_widgets, LV_SCROLLBAR_MODE_AUTO);
    lv_obj_t *tile_widgets_w1_c_0 = ui_mk_rect(tile_widgets, 16, 16, 378, 150, 0x141416, 14, false);
    (void)tile_widgets_w1_c_0;
    lv_obj_t *tile_widgets_w1_cap_1 = ui_mk_label(tile_widgets, 36, 32, 140, 26, "STEPS", &ui_font_inter_sb_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    (void)tile_widgets_w1_cap_1;
    lv_obj_t *tile_widgets_w1_goal_2 = ui_mk_label(tile_widgets, 234, 32, 140, 26, "Goal 10k", &ui_font_inter_med_22, 0x8E8E93, LV_TEXT_ALIGN_RIGHT);
    s_w_steps_goal_lbl = tile_widgets_w1_goal_2;
    lv_obj_t *tile_widgets_w1_v_3 = ui_mk_label(tile_widgets, 36, 62, 240, 62, "0", &ui_font_doto_56, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    s_w_steps_lbl = tile_widgets_w1_v_3;
    lv_obj_t *tile_widgets_w1_bar_4 = ui_mk_bar(tile_widgets, 36, 132, 338, 20, 0, 0x141416, 0xFF4F00, 10);
    s_w_steps_bar = tile_widgets_w1_bar_4;
    lv_obj_t *tile_widgets_w2_c_5 = ui_mk_rect(tile_widgets, 16, 176, 378, 150, 0x141416, 14, false);
    (void)tile_widgets_w2_c_5;
    lv_obj_t *tile_widgets_w2_cap_6 = ui_mk_label(tile_widgets, 36, 192, 200, 26, "HEART RATE", &ui_font_inter_sb_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    (void)tile_widgets_w2_cap_6;
    lv_obj_t *tile_widgets_w2_v_7 = ui_mk_label(tile_widgets, 36, 222, 80, 62, "--", &ui_font_doto_56, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    s_w_hr_lbl = tile_widgets_w2_v_7;
    lv_obj_t *tile_widgets_w2_unit_8 = ui_mk_label(tile_widgets, 120, 244, 80, 26, "bpm", &ui_font_inter_med_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    (void)tile_widgets_w2_unit_8;
    lv_obj_t *tile_widgets_w2_bar0_9 = ui_mk_rect(tile_widgets, 36, 282, 20, 24, 0x4D1800, 4, false);
    (void)tile_widgets_w2_bar0_9;
    lv_obj_t *tile_widgets_w2_bar1_10 = ui_mk_rect(tile_widgets, 64, 276, 20, 30, 0x4D1800, 4, false);
    (void)tile_widgets_w2_bar1_10;
    lv_obj_t *tile_widgets_w2_bar2_11 = ui_mk_rect(tile_widgets, 92, 288, 20, 18, 0x4D1800, 4, false);
    (void)tile_widgets_w2_bar2_11;
    lv_obj_t *tile_widgets_w2_bar3_12 = ui_mk_rect(tile_widgets, 120, 270, 20, 36, 0x4D1800, 4, false);
    (void)tile_widgets_w2_bar3_12;
    lv_obj_t *tile_widgets_w2_bar4_13 = ui_mk_rect(tile_widgets, 148, 278, 20, 28, 0x4D1800, 4, false);
    (void)tile_widgets_w2_bar4_13;
    lv_obj_t *tile_widgets_w2_bar5_14 = ui_mk_rect(tile_widgets, 176, 284, 20, 22, 0x4D1800, 4, false);
    (void)tile_widgets_w2_bar5_14;
    lv_obj_t *tile_widgets_w2_bar6_15 = ui_mk_rect(tile_widgets, 204, 274, 20, 32, 0x4D1800, 4, false);
    (void)tile_widgets_w2_bar6_15;
    lv_obj_t *tile_widgets_w2_bar7_16 = ui_mk_rect(tile_widgets, 232, 280, 20, 26, 0x4D1800, 4, false);
    (void)tile_widgets_w2_bar7_16;
    lv_obj_t *tile_widgets_w2_bar8_17 = ui_mk_rect(tile_widgets, 260, 286, 20, 20, 0x4D1800, 4, false);
    (void)tile_widgets_w2_bar8_17;
    lv_obj_t *tile_widgets_w2_bar9_18 = ui_mk_rect(tile_widgets, 288, 272, 20, 34, 0x4D1800, 4, false);
    (void)tile_widgets_w2_bar9_18;
    lv_obj_t *tile_widgets_w2_bar10_19 = ui_mk_rect(tile_widgets, 316, 282, 20, 24, 0x4D1800, 4, false);
    (void)tile_widgets_w2_bar10_19;
    lv_obj_t *tile_widgets_w2_bar11_20 = ui_mk_rect(tile_widgets, 344, 278, 20, 28, 0xFF4F00, 4, false);
    (void)tile_widgets_w2_bar11_20;
    lv_obj_t *tile_widgets_w3_c_21 = ui_mk_rect(tile_widgets, 16, 336, 378, 140, 0x141416, 14, false);
    (void)tile_widgets_w3_c_21;
    lv_obj_t *tile_widgets_w3_cap_22 = ui_mk_label(tile_widgets, 36, 352, 200, 26, "WEATHER", &ui_font_inter_sb_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    (void)tile_widgets_w3_cap_22;
    lv_obj_t *tile_widgets_w3_i_23 = ui_mk_img(tile_widgets, 314, 352, &ui_ic_moon, 0x8E8E93, true);
    (void)tile_widgets_w3_i_23;
    lv_obj_t *tile_widgets_w3_v_24 = ui_mk_label(tile_widgets, 36, 384, 150, 36, "28", &ui_font_inter_sb_32, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)tile_widgets_w3_v_24;
    lv_obj_t *tile_widgets_w3_cond_25 = ui_mk_label(tile_widgets, 36, 426, 200, 26, "No data", &ui_font_inter_med_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    (void)tile_widgets_w3_cond_25;
    lv_obj_t *tile_widgets_b_w4_c_0 = ui_mk_rect(tile_widgets, 16, 518, 378, 150, 0x141416, 14, false);
    (void)tile_widgets_b_w4_c_0;
    lv_obj_t *tile_widgets_b_w4_title_1 = ui_mk_label(tile_widgets, 36, 526, 306, 34, "Nothing playing", &ui_font_inter_med_28, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)tile_widgets_b_w4_title_1;
    lv_obj_t *tile_widgets_b_w4_artist_2 = ui_mk_label(tile_widgets, 36, 562, 306, 26, "No device", &ui_font_inter_med_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    (void)tile_widgets_b_w4_artist_2;
    lv_obj_t *tile_widgets_b_w4_b1_3 = ui_mk_rect(tile_widgets, 36, 588, 80, 80, 0x1E1E22, 14, false);
    (void)tile_widgets_b_w4_b1_3;
    lv_obj_t *tile_widgets_b_w4_b1_i_4 = ui_mk_img(tile_widgets, 52, 604, &ui_ic_prev, 0xFFFFFF, true);
    (void)tile_widgets_b_w4_b1_i_4;
    lv_obj_t *tile_widgets_b_w4_b2_5 = ui_mk_rect(tile_widgets, 126, 588, 80, 80, 0xFF4F00, 14, false);
    (void)tile_widgets_b_w4_b2_5;
    lv_obj_t *tile_widgets_b_w4_b2_i_6 = ui_mk_img(tile_widgets, 142, 604, &ui_ic_play, 0xFFFFFF, true);
    (void)tile_widgets_b_w4_b2_i_6;
    lv_obj_t *tile_widgets_b_w4_b3_7 = ui_mk_rect(tile_widgets, 216, 588, 80, 80, 0x1E1E22, 14, false);
    (void)tile_widgets_b_w4_b3_7;
    lv_obj_t *tile_widgets_b_w4_b3_i_8 = ui_mk_img(tile_widgets, 232, 604, &ui_ic_next, 0xFFFFFF, true);
    (void)tile_widgets_b_w4_b3_i_8;
    lv_obj_t *tile_widgets_b_w4_b4_9 = ui_mk_rect(tile_widgets, 306, 588, 80, 80, 0x1E1E22, 14, false);
    (void)tile_widgets_b_w4_b4_9;
    lv_obj_t *tile_widgets_b_w4_b4_i_10 = ui_mk_img(tile_widgets, 322, 604, &ui_ic_stop, 0xFFFFFF, true);
    (void)tile_widgets_b_w4_b4_i_10;
    lv_obj_t *tile_widgets_b_w4_sbtrack_11 = ui_mk_rect(tile_widgets, 400, 526, 4, 404, 0x2C2C30, 2, false);
    (void)tile_widgets_b_w4_sbtrack_11;
    lv_obj_t *tile_widgets_b_w4_sb_12 = ui_mk_rect(tile_widgets, 400, 730, 4, 200, 0xFF4F00, 2, false);
    (void)tile_widgets_b_w4_sb_12;

    lv_obj_t *tile_launcher = lv_tileview_add_tile(ui_main_tileview, 0, 1, LV_DIR_HOR);
    lv_obj_set_style_bg_opa(tile_launcher, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_add_flag(tile_launcher, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_scroll_dir(tile_launcher, LV_DIR_VER);
    lv_obj_set_scrollbar_mode(tile_launcher, LV_SCROLLBAR_MODE_AUTO);
    lv_obj_t *tile_launcher_la_Activity_t_0 = ui_mk_rect(tile_launcher, 16, 24, 179, 128, 0x141416, 14, true);
    (void)tile_launcher_la_Activity_t_0;
    lv_obj_add_event_cb(tile_launcher_la_Activity_t_0, app_open_event_cb, LV_EVENT_CLICKED, "activity_main");
    lv_obj_t *tile_launcher_la_Activity_i_1 = ui_mk_img(tile_launcher, 81, 48, &ui_ic_flame, 0xFFFFFF, true);
    (void)tile_launcher_la_Activity_i_1;
    lv_obj_t *tile_launcher_la_Activity_l_2 = ui_mk_label(tile_launcher, 16, 108, 179, 26, "Activity", &ui_font_inter_med_22, 0xFFFFFF, LV_TEXT_ALIGN_CENTER);
    (void)tile_launcher_la_Activity_l_2;
    lv_obj_t *tile_launcher_la_Health_t_3 = ui_mk_rect(tile_launcher, 205, 24, 179, 128, 0x141416, 14, true);
    (void)tile_launcher_la_Health_t_3;
    lv_obj_add_event_cb(tile_launcher_la_Health_t_3, app_open_event_cb, LV_EVENT_CLICKED, "health_hr_idle");
    lv_obj_t *tile_launcher_la_Health_i_4 = ui_mk_img(tile_launcher, 270, 48, &ui_ic_heart, 0xFFFFFF, true);
    (void)tile_launcher_la_Health_i_4;
    lv_obj_t *tile_launcher_la_Health_l_5 = ui_mk_label(tile_launcher, 205, 108, 179, 26, "Health", &ui_font_inter_med_22, 0xFFFFFF, LV_TEXT_ALIGN_CENTER);
    (void)tile_launcher_la_Health_l_5;
    lv_obj_t *tile_launcher_la_Clock_t_6 = ui_mk_rect(tile_launcher, 16, 162, 179, 128, 0x141416, 14, true);
    (void)tile_launcher_la_Clock_t_6;
    lv_obj_add_event_cb(tile_launcher_la_Clock_t_6, app_open_event_cb, LV_EVENT_CLICKED, "clock_alarm");
    lv_obj_t *tile_launcher_la_Clock_i_7 = ui_mk_img(tile_launcher, 81, 186, &ui_ic_alarm, 0xFFFFFF, true);
    (void)tile_launcher_la_Clock_i_7;
    lv_obj_t *tile_launcher_la_Clock_l_8 = ui_mk_label(tile_launcher, 16, 246, 179, 26, "Clock", &ui_font_inter_med_22, 0xFFFFFF, LV_TEXT_ALIGN_CENTER);
    (void)tile_launcher_la_Clock_l_8;
    lv_obj_t *tile_launcher_la_Calculator_t_9 = ui_mk_rect(tile_launcher, 205, 162, 179, 128, 0x141416, 14, true);
    (void)tile_launcher_la_Calculator_t_9;
    lv_obj_add_event_cb(tile_launcher_la_Calculator_t_9, app_open_event_cb, LV_EVENT_CLICKED, "calc_basic");
    lv_obj_t *tile_launcher_la_Calculator_i_10 = ui_mk_img(tile_launcher, 270, 186, &ui_ic_calculator, 0xFFFFFF, true);
    (void)tile_launcher_la_Calculator_i_10;
    lv_obj_t *tile_launcher_la_Calculator_l_11 = ui_mk_label(tile_launcher, 205, 246, 179, 26, "Calculator", &ui_font_inter_med_22, 0xFFFFFF, LV_TEXT_ALIGN_CENTER);
    (void)tile_launcher_la_Calculator_l_11;
    lv_obj_t *tile_launcher_la_Voice_Memo_t_12 = ui_mk_rect(tile_launcher, 16, 300, 179, 128, 0x141416, 14, true);
    (void)tile_launcher_la_Voice_Memo_t_12;
    lv_obj_add_event_cb(tile_launcher_la_Voice_Memo_t_12, app_open_event_cb, LV_EVENT_CLICKED, "memo_idle");
    lv_obj_t *tile_launcher_la_Voice_Memo_i_13 = ui_mk_img(tile_launcher, 81, 324, &ui_ic_mic, 0xFFFFFF, true);
    (void)tile_launcher_la_Voice_Memo_i_13;
    lv_obj_t *tile_launcher_la_Voice_Memo_l_14 = ui_mk_label(tile_launcher, 16, 384, 179, 26, "Voice Memo", &ui_font_inter_med_22, 0xFFFFFF, LV_TEXT_ALIGN_CENTER);
    (void)tile_launcher_la_Voice_Memo_l_14;
    lv_obj_t *tile_launcher_la_Music_t_15 = ui_mk_rect(tile_launcher, 205, 300, 179, 128, 0x141416, 14, true);
    (void)tile_launcher_la_Music_t_15;
    lv_obj_add_event_cb(tile_launcher_la_Music_t_15, app_open_event_cb, LV_EVENT_CLICKED, "music_player");
    lv_obj_t *tile_launcher_la_Music_i_16 = ui_mk_img(tile_launcher, 270, 324, &ui_ic_play, 0xFFFFFF, true);
    (void)tile_launcher_la_Music_i_16;
    lv_obj_t *tile_launcher_la_Music_l_17 = ui_mk_label(tile_launcher, 205, 384, 179, 26, "Music", &ui_font_inter_med_22, 0xFFFFFF, LV_TEXT_ALIGN_CENTER);
    (void)tile_launcher_la_Music_l_17;
    lv_obj_t *tile_launcher_la_sbtrack_18 = ui_mk_rect(tile_launcher, 400, 24, 4, 404, 0x2C2C30, 2, false);
    (void)tile_launcher_la_sbtrack_18;
    lv_obj_t *tile_launcher_la_sb_19 = ui_mk_rect(tile_launcher, 400, 24, 4, 200, 0xFF4F00, 2, false);
    (void)tile_launcher_la_sb_19;
    lv_obj_t *tile_launcher_b_lb_Find_Phone_t_0 = ui_mk_rect(tile_launcher, 16, 526, 179, 128, 0x141416, 14, true);
    (void)tile_launcher_b_lb_Find_Phone_t_0;
    lv_obj_add_event_cb(tile_launcher_b_lb_Find_Phone_t_0, app_open_event_cb, LV_EVENT_CLICKED, "find_phone_idle");
    lv_obj_t *tile_launcher_b_lb_Find_Phone_i_1 = ui_mk_img(tile_launcher, 81, 550, &ui_ic_phone_find, 0xFFFFFF, true);
    (void)tile_launcher_b_lb_Find_Phone_i_1;
    lv_obj_t *tile_launcher_b_lb_Find_Phone_l_2 = ui_mk_label(tile_launcher, 16, 610, 179, 26, "Find Phone", &ui_font_inter_med_22, 0xFFFFFF, LV_TEXT_ALIGN_CENTER);
    (void)tile_launcher_b_lb_Find_Phone_l_2;
    lv_obj_t *tile_launcher_b_lb_Flashlight_t_3 = ui_mk_rect(tile_launcher, 205, 526, 179, 128, 0x141416, 14, true);
    (void)tile_launcher_b_lb_Flashlight_t_3;
    lv_obj_add_event_cb(tile_launcher_b_lb_Flashlight_t_3, app_open_event_cb, LV_EVENT_CLICKED, "flashlight_on");
    lv_obj_t *tile_launcher_b_lb_Flashlight_i_4 = ui_mk_img(tile_launcher, 270, 550, &ui_ic_flashlight, 0xFFFFFF, true);
    (void)tile_launcher_b_lb_Flashlight_i_4;
    lv_obj_t *tile_launcher_b_lb_Flashlight_l_5 = ui_mk_label(tile_launcher, 205, 610, 179, 26, "Flashlight", &ui_font_inter_med_22, 0xFFFFFF, LV_TEXT_ALIGN_CENTER);
    (void)tile_launcher_b_lb_Flashlight_l_5;
    lv_obj_t *tile_launcher_b_lb_Settings_t_6 = ui_mk_rect(tile_launcher, 16, 664, 179, 128, 0x141416, 14, true);
    (void)tile_launcher_b_lb_Settings_t_6;
    lv_obj_add_event_cb(tile_launcher_b_lb_Settings_t_6, app_open_event_cb, LV_EVENT_CLICKED, "settings_main");
    lv_obj_t *tile_launcher_b_lb_Settings_i_7 = ui_mk_img(tile_launcher, 81, 688, &ui_ic_settings, 0xFFFFFF, true);
    (void)tile_launcher_b_lb_Settings_i_7;
    lv_obj_t *tile_launcher_b_lb_Settings_l_8 = ui_mk_label(tile_launcher, 16, 748, 179, 26, "Settings", &ui_font_inter_med_22, 0xFFFFFF, LV_TEXT_ALIGN_CENTER);
    (void)tile_launcher_b_lb_Settings_l_8;
    lv_obj_t *tile_launcher_b_lb_About_t_9 = ui_mk_rect(tile_launcher, 205, 664, 179, 128, 0x141416, 14, true);
    (void)tile_launcher_b_lb_About_t_9;
    lv_obj_add_event_cb(tile_launcher_b_lb_About_t_9, app_open_event_cb, LV_EVENT_CLICKED, "set_about");
    lv_obj_t *tile_launcher_b_lb_About_i_10 = ui_mk_img(tile_launcher, 270, 688, &ui_ic_info, 0xFFFFFF, true);
    (void)tile_launcher_b_lb_About_i_10;
    lv_obj_t *tile_launcher_b_lb_About_l_11 = ui_mk_label(tile_launcher, 205, 748, 179, 26, "About", &ui_font_inter_med_22, 0xFFFFFF, LV_TEXT_ALIGN_CENTER);
    (void)tile_launcher_b_lb_About_l_11;
    lv_obj_t *tile_launcher_b_lb_sbtrack_12 = ui_mk_rect(tile_launcher, 400, 526, 4, 404, 0x2C2C30, 2, false);
    (void)tile_launcher_b_lb_sbtrack_12;
    lv_obj_t *tile_launcher_b_lb_sb_13 = ui_mk_rect(tile_launcher, 400, 730, 4, 200, 0xFF4F00, 2, false);
    (void)tile_launcher_b_lb_sb_13;

    lv_obj_update_layout(ui_scr_main);
    lv_obj_set_tile_id(ui_main_tileview, 1, 1, LV_ANIM_OFF);
}
