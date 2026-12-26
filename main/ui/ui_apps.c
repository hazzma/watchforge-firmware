#include "ui_apps.h"
#include "ui_helpers.h"
#include "ui.h"
#include "ui_gesture.h"
#include "ui_music.h"
#include "ui_camera.h"
#include "ui_notif.h"
#include "ui_reply.h"
#include "ui_integration.h"
#include "data_model.h"
#include "app_clock.h"
#include "app_util.h"
#include "app_memo.h"
#include "max30103.h"
#include "pwr_manager.h"
#include "ble_manager.h"
#include "wifi_manager.h"
#include "display_co5300.h"
#include "esp_system.h"
#include "esp_app_desc.h"
#include "esp_mac.h"
#include "esp_heap_caps.h"
#include "nvs_flash.h"
#include "driver/gpio.h"
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <sys/time.h>

static lv_obj_t *s_app_scr = NULL;

#define UI_NAV_STACK_MAX 8
static const char *s_nav_stack[UI_NAV_STACK_MAX];
static uint8_t s_nav_depth = 0;
static const char *s_cur_app_id = NULL;

static void ui_apps_open_internal(const char *app_id, lv_scr_load_anim_t anim, bool push_prev);

static bool is_transient_app(const char *id) {
    if (!id) return true;
    return (strcmp(id, "health_hr_measuring") == 0 ||
            strcmp(id, "health_spo2_measuring") == 0 ||
            strcmp(id, "clock_timer_run") == 0 ||
            strcmp(id, "clock_timer_done") == 0 ||
            strcmp(id, "memo_recording") == 0 ||
            strcmp(id, "find_phone_ringing") == 0 ||
            strcmp(id, "sys_confirm") == 0 ||
            strcmp(id, "sys_pairing") == 0);
}

static void ui_apps_open_instant(const char *app_id) {
    ui_apps_open_internal(app_id, LV_SCR_LOAD_ANIM_NONE, true);
}

static void nav_app_cb(lv_event_t *e) {
    const char *tgt = (const char *)lv_event_get_user_data(e);
    if (tgt) ui_apps_open(tgt);
}

static void nav_app_instant_cb(lv_event_t *e) {
    const char *tgt = (const char *)lv_event_get_user_data(e);
    if (tgt) ui_apps_open_instant(tgt);
}

static void back_home_cb(lv_event_t *e) {
    (void)e;
    ui_apps_close_to_home();
}

static void power_off_confirm_cb(lv_event_t *e) {
    (void)e;
    ui_power_off_now();
}

static uint32_t s_detail_notif_id = 0;

static void notif_detail_dismiss_cb(lv_event_t *e) {
    (void)e;
    if (s_detail_notif_id != 0) {
        dm_notif_remove_by_id(s_detail_notif_id);
    } else {
        dm_notif_clear_all();
    }
    ui_core_refresh_live();
    ui_apps_go_back();
}

static void notif_detail_reply_cb(lv_event_t *e) {
    (void)e;
    dm_notif_t n;
    if (s_detail_notif_id != 0 && dm_notif_get_by_id(s_detail_notif_id, &n)) {
        ui_reply_open(n.id, n.title);
    }
}

static void build_app_notif_detail(lv_obj_t *scr) {
    dm_notif_t n = {0};
    uint32_t sel_id = ui_notif_get_selected_id();
    bool has_n = (sel_id != 0) ? dm_notif_get_by_id(sel_id, &n) : false;
    if (!has_n) has_n = dm_notif_get(0, &n);
    s_detail_notif_id = has_n ? n.id : 0;

    lv_obj_t *notif_detail_n3_icon_0 = ui_mk_img(scr, 16, 16, &ui_ic_bell, 0xFFFFFF, true);
    (void)notif_detail_n3_icon_0;
    lv_obj_t *notif_detail_n3_app_1 = ui_mk_label(scr, 76, 24, 200, 26, has_n ? n.app : "NOTIFICATIONS", &ui_font_inter_med_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    (void)notif_detail_n3_app_1;
    lv_obj_t *notif_detail_n3_time_2 = ui_mk_label(scr, 300, 24, 94, 26, has_n ? n.time_str : "--", &ui_font_inter_med_22, 0x8E8E93, LV_TEXT_ALIGN_RIGHT);
    (void)notif_detail_n3_time_2;
    lv_obj_t *notif_detail_n3_title_3 = ui_mk_label(scr, 16, 72, 378, 38, has_n ? n.title : "No notification", &ui_font_inter_sb_32, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    lv_label_set_long_mode(notif_detail_n3_title_3, LV_LABEL_LONG_DOT);
    lv_obj_t *notif_detail_n3_body_4 = ui_mk_label(scr, 16, 120, 378, 250, has_n ? n.body : "", &ui_font_inter_med_28, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    lv_label_set_long_mode(notif_detail_n3_body_4, LV_LABEL_LONG_WRAP);

    if (has_n && n.can_reply) {
        lv_obj_t *rep_btn = ui_mk_btn(scr, 16, 392, 184, 76, "REPLY", 0xFF4F00, 0xFFFFFF, &ui_font_inter_med_28, 14);
        lv_obj_add_event_cb(rep_btn, notif_detail_reply_cb, LV_EVENT_CLICKED, NULL);
        lv_obj_t *dis_btn = ui_mk_btn(scr, 210, 392, 184, 76, "DISMISS", 0x1E1E22, 0xFFFFFF, &ui_font_inter_med_28, 14);
        lv_obj_add_event_cb(dis_btn, notif_detail_dismiss_cb, LV_EVENT_CLICKED, NULL);
    } else {
        lv_obj_t *dis_btn = ui_mk_btn(scr, 16, 392, 378, 76, "DISMISS", 0xFF4F00, 0xFFFFFF, &ui_font_inter_med_28, 14);
        lv_obj_add_event_cb(dis_btn, notif_detail_dismiss_cb, LV_EVENT_CLICKED, NULL);
    }
}

static void build_app_notif_empty(lv_obj_t *scr) {
    lv_obj_t *notif_empty_n4_title_0 = ui_mk_label(scr, 24, 16, 282, 38, "NOTIFICATIONS", &ui_font_inter_sb_32, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)notif_empty_n4_title_0;
    lv_obj_t *notif_empty_n4_badge_1 = ui_mk_rect(scr, 324, 20, 70, 32, 0x141416, 14, false);
    (void)notif_empty_n4_badge_1;
    lv_obj_t *notif_empty_n4_badge_v_2 = ui_mk_label(scr, 324, 24, 70, 26, "0", &ui_font_inter_med_22, 0x8E8E93, LV_TEXT_ALIGN_CENTER);
    (void)notif_empty_n4_badge_v_2;
    lv_obj_t *notif_empty_n4_icon_3 = ui_mk_img(scr, 181, 170, &ui_ic_bell_off, 0x8E8E93, true);
    (void)notif_empty_n4_icon_3;
    lv_obj_t *notif_empty_n4_text_4 = ui_mk_label(scr, 16, 240, 378, 38, "NOTHING NEW", &ui_font_inter_sb_32, 0x8E8E93, LV_TEXT_ALIGN_CENTER);
    (void)notif_empty_n4_text_4;
}

static void build_app_activity_main(lv_obj_t *scr) {
    uint32_t steps = dm_get_steps();
    uint32_t goal = dm_get_steps_goal();
    uint32_t pct = (goal > 0) ? ((steps * 100U) / goal) : 0;
    if (pct > 100U) pct = 100U;
    float dist_km = (float)steps * 0.00072f;
    uint32_t kcal = (steps * 4U) / 100U;

    dm_step_day_t hist[DM_STEP_HIST_DAYS];
    dm_get_step_history(hist);

    uint32_t vals[7];
    uint32_t max_val = (goal > 0) ? goal : 10000U;
    uint32_t sum_hist = steps;
    uint8_t valid_days = 1;
    for (int i = 0; i < 6; i++) {
        vals[i] = hist[i + 1].steps;
        if (vals[i] > max_val) max_val = vals[i];
        if (hist[i + 1].date_yyyymmdd > 0) {
            sum_hist += vals[i];
            valid_days++;
        }
    }
    vals[6] = steps;
    if (vals[6] > max_val) max_val = vals[6];

    char bsteps[16], bdist[16], bcal[16], bpct[8], bavg[28];
    snprintf(bsteps, sizeof(bsteps), "%lu", (unsigned long)steps);
    snprintf(bdist, sizeof(bdist), "%.1f KM", dist_km);
    snprintf(bcal, sizeof(bcal), "%lu KCAL", (unsigned long)kcal);
    snprintf(bpct, sizeof(bpct), "%lu%%", (unsigned long)pct);
    snprintf(bavg, sizeof(bavg), "7D AVG: %lu", (unsigned long)(sum_hist / valid_days));

    ui_mk_label(scr, 24, 16, 300, 38, "Activity", &ui_font_inter_sb_32, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    ui_mk_arc(scr, 16, 60, 190, 190, (int32_t)pct, 14, 0x2C2C30, 0xFF4F00);
    ui_mk_label(scr, 26, 134, 170, 60, bsteps, &ui_font_doto_56, 0xFFFFFF, LV_TEXT_ALIGN_CENTER);

    ui_mk_rect(scr, 216, 60, 178, 70, 0x141416, 14, false);
    ui_mk_label(scr, 232, 66, 152, 26, "DISTANCE", &ui_font_inter_sb_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    ui_mk_label(scr, 232, 92, 152, 38, bdist, &ui_font_inter_sb_32, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);

    ui_mk_rect(scr, 216, 140, 178, 70, 0x141416, 14, false);
    ui_mk_label(scr, 232, 146, 152, 26, "CALORIES", &ui_font_inter_sb_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    ui_mk_label(scr, 232, 172, 152, 38, bcal, &ui_font_inter_sb_32, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);

    ui_mk_rect(scr, 216, 220, 178, 70, 0x141416, 14, false);
    ui_mk_label(scr, 232, 226, 152, 26, "TARGET", &ui_font_inter_sb_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    ui_mk_label(scr, 232, 252, 152, 38, bpct, &ui_font_inter_sb_32, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);

    ui_mk_label(scr, 20, 300, 180, 26, "7-DAY HISTORY", &ui_font_inter_sb_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    ui_mk_label(scr, 200, 300, 190, 26, bavg, &ui_font_inter_med_22, 0xFF4F00, LV_TEXT_ALIGN_RIGHT);

    ui_mk_rect(scr, 16, 332, 378, 130, 0x141416, 14, false);

    struct timeval tv_now;
    gettimeofday(&tv_now, NULL);
    int today_wday = 0;
    if (tv_now.tv_sec > 1700000000LL) {
        struct tm ti;
        gmtime_r(&tv_now.tv_sec, &ti);
        today_wday = ti.tm_wday;
    }
    static const char *const k_wday_ch[7] = {"S", "M", "T", "W", "T", "F", "S"};

    for (int i = 0; i < 7; i++) {
        lv_coord_t bx = (lv_coord_t)(42 + i * 48);
        lv_coord_t bh = (lv_coord_t)(6 + (vals[i] * 72U) / max_val);
        if (bh > 78) bh = 78;
        lv_coord_t by = (lv_coord_t)(422 - bh);
        uint32_t col = (i == 6) ? 0xFF4F00 : (vals[i] >= goal ? 0x30D158 : 0x4D1800);
        ui_mk_rect(scr, bx, by, 32, bh, col, 6, false);

        int wd = (today_wday - (6 - i) + 7) % 7;
        ui_mk_label(scr, bx, 428, 32, 24, k_wday_ch[wd], &ui_font_inter_med_22,
                    (i == 6) ? 0xFFFFFF : 0x8E8E93, LV_TEXT_ALIGN_CENTER);
    }
}

static void build_app_activity_empty(lv_obj_t *scr) {
    lv_obj_t *activity_empty_ace_title_0 = ui_mk_label(scr, 24, 16, 300, 38, "Activity", &ui_font_inter_sb_32, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)activity_empty_ace_title_0;
    lv_obj_t *activity_empty_ace_icon_1 = ui_mk_img(scr, 181, 170, &ui_ic_steps, 0x8E8E93, true);
    (void)activity_empty_ace_icon_1;
    lv_obj_t *activity_empty_ace_t_2 = ui_mk_label(scr, 16, 240, 378, 38, "NO DATA YET", &ui_font_inter_sb_32, 0x8E8E93, LV_TEXT_ALIGN_CENTER);
    (void)activity_empty_ace_t_2;
    lv_obj_t *activity_empty_ace_s_3 = ui_mk_label(scr, 16, 284, 378, 26, "SYNC FROM APP", &ui_font_inter_med_22, 0x8E8E93, LV_TEXT_ALIGN_CENTER);
    (void)activity_empty_ace_s_3;
}

static lv_timer_t *s_hlt_meas_t = NULL;
static lv_obj_t *s_hm_bar = NULL;
static lv_obj_t *s_hm_sec = NULL;
static lv_obj_t *s_hm_bpm_lbl = NULL;
static lv_obj_t *s_hm_spo2_lbl = NULL;
static lv_obj_t *s_hm_qual_lbl = NULL;
static lv_obj_t *s_hm_chart = NULL;
static lv_chart_series_t *s_hm_ser = NULL;
static uint32_t s_hm_last_seq = 0;
static bool s_hm_is_spo2 = false;

static void hlt_meas_clear_ptrs(void) {
    s_hm_bar = NULL;
    s_hm_sec = NULL;
    s_hm_bpm_lbl = NULL;
    s_hm_spo2_lbl = NULL;
    s_hm_qual_lbl = NULL;
    s_hm_chart = NULL;
    s_hm_ser = NULL;
    s_hm_last_seq = 0;
}

static void hlt_meas_tick_cb(lv_timer_t *t) {
    (void)t;
    max30103_live_t live;
    if (!max30103_get_live(&live)) return;

    if (s_hm_bar) lv_bar_set_value(s_hm_bar, live.progress_pct, LV_ANIM_OFF);
    if (s_hm_sec) {
        char b[16];
        snprintf(b, sizeof(b), "%us", (unsigned)live.rem_sec);
        lv_label_set_text(s_hm_sec, b);
    }
    if (s_hm_bpm_lbl) {
        char b[12];
        if (live.bpm > 0) snprintf(b, sizeof(b), "%u", (unsigned)live.bpm);
        else snprintf(b, sizeof(b), "--");
        lv_label_set_text(s_hm_bpm_lbl, b);
    }
    if (s_hm_spo2_lbl) {
        char b[12];
        if (live.spo2 > 0) snprintf(b, sizeof(b), "%u%%", (unsigned)live.spo2);
        else snprintf(b, sizeof(b), "--%%");
        lv_label_set_text(s_hm_spo2_lbl, b);
    }
    if (s_hm_qual_lbl) {
        if (live.sig_qual == MAX30103_SIG_GOOD) {
            lv_label_set_text(s_hm_qual_lbl, "GOOD SIGNAL");
            lv_obj_set_style_text_color(s_hm_qual_lbl, lv_color_hex(0x30D158), LV_PART_MAIN);
        } else if (live.sig_qual == MAX30103_SIG_WEAK) {
            lv_label_set_text(s_hm_qual_lbl, "HOLD STILL");
            lv_obj_set_style_text_color(s_hm_qual_lbl, lv_color_hex(0xFF9F0A), LV_PART_MAIN);
        } else {
            lv_label_set_text(s_hm_qual_lbl, "PLACE FINGER");
            lv_obj_set_style_text_color(s_hm_qual_lbl, lv_color_hex(0xFF453A), LV_PART_MAIN);
        }
    }
    if (s_hm_chart && s_hm_ser && live.ppg_seq > s_hm_last_seq && live.ppg_count > 0) {
        uint32_t diff = live.ppg_seq - s_hm_last_seq;
        uint8_t push_n = (diff < live.ppg_count) ? (uint8_t)diff : live.ppg_count;
        uint8_t start_idx = (uint8_t)(live.ppg_count - push_n);
        for (uint8_t i = start_idx; i < live.ppg_count; i++) {
            lv_chart_set_next_value(s_hm_chart, s_hm_ser, (lv_coord_t)live.ppg_samples[i]);
        }
        s_hm_last_seq = live.ppg_seq;
    }

    if (live.state == MAX30103_MEAS_DONE) {
        if (s_hlt_meas_t) { lv_timer_del(s_hlt_meas_t); s_hlt_meas_t = NULL; }
        hlt_meas_clear_ptrs();
        max30103_meas_stop();
        pwr_keep_awake_set(PWR_KA_HEALTH_MEAS, false);
        if (live.spo2 > 0) dm_set_spo2_pct(live.spo2);
        if (live.bpm > 0) dm_set_hr_bpm(live.bpm);
        ble_manager_send_telemetry(dm_get_hr_bpm(), dm_get_spo2_pct(), dm_get_steps(), dm_get_soc_pct());
        ui_core_refresh_live();
        ui_apps_open(s_hm_is_spo2 ? "health_spo2_result" : "health_hr_result");
    } else if (live.state == MAX30103_MEAS_NO_FINGER || live.state == MAX30103_MEAS_NO_SENSOR) {
        if (s_hlt_meas_t) { lv_timer_del(s_hlt_meas_t); s_hlt_meas_t = NULL; }
        hlt_meas_clear_ptrs();
        max30103_meas_stop();
        pwr_keep_awake_set(PWR_KA_HEALTH_MEAS, false);
        ui_apps_open(s_hm_is_spo2 ? "health_spo2_error" : "health_hr_error");
    }
}

static void hlt_meas_cancel_cb(lv_event_t *e) {
    (void)e;
    max30103_meas_stop();
    pwr_keep_awake_set(PWR_KA_HEALTH_MEAS, false);
    ui_apps_open(s_hm_is_spo2 ? "health_spo2_idle" : "health_hr_idle");
}

static void hlt_meas_del_cb(lv_event_t *e) {
    (void)e;
    if (s_hlt_meas_t) { lv_timer_del(s_hlt_meas_t); s_hlt_meas_t = NULL; }
    hlt_meas_clear_ptrs();
    max30103_meas_stop();
    pwr_keep_awake_set(PWR_KA_HEALTH_MEAS, false);
}

static void build_app_health_hr_idle(lv_obj_t *scr) {
    uint16_t bpm = dm_get_hr_bpm();
    char bhr[12];
    if (bpm > 0) snprintf(bhr, sizeof(bhr), "%u", (unsigned)bpm);
    else snprintf(bhr, sizeof(bhr), "--");

    lv_obj_t *health_hr_idle_h_title_0 = ui_mk_label(scr, 24, 16, 300, 38, "Health", &ui_font_inter_sb_32, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)health_hr_idle_h_title_0;
    lv_obj_t *health_hr_idle_h_seg_s0_1 = ui_mk_btn(scr, 16, 60, 184, 80, "HR", 0xFF4F00, 0xFFFFFF, &ui_font_inter_sb_22, 14);
    (void)health_hr_idle_h_seg_s0_1;
    lv_obj_t *health_hr_idle_h_seg_s1_2 = ui_mk_btn(scr, 210, 60, 184, 80, "SPO2", 0x1E1E22, 0x8E8E93, &ui_font_inter_sb_22, 14);
    lv_obj_add_event_cb(health_hr_idle_h_seg_s1_2, nav_app_cb, LV_EVENT_CLICKED, (void *)"health_spo2_idle");
    lv_obj_t *health_hr_idle_hi_card_3 = ui_mk_rect(scr, 16, 150, 378, 130, 0x141416, 14, false);
    (void)health_hr_idle_hi_card_3;
    lv_obj_t *health_hr_idle_hi_cap_4 = ui_mk_label(scr, 36, 166, 200, 26, "LAST READ", &ui_font_inter_sb_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    (void)health_hr_idle_hi_cap_4;
    lv_obj_t *health_hr_idle_hi_v_5 = ui_mk_label(scr, 36, 196, 110, 60, bhr, &ui_font_doto_56, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)health_hr_idle_hi_v_5;
    lv_obj_t *health_hr_idle_hi_u_6 = ui_mk_label(scr, 150, 214, 100, 26, "BPM", &ui_font_inter_med_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    (void)health_hr_idle_hi_u_6;
    lv_obj_t *health_hr_idle_hi_time_7 = ui_mk_label(scr, 250, 166, 124, 26, bpm > 0 ? "SAVED" : "--", &ui_font_inter_med_22, 0x8E8E93, LV_TEXT_ALIGN_RIGHT);
    (void)health_hr_idle_hi_time_7;
    lv_obj_t *health_hr_idle_hi_measure_8 = ui_mk_btn(scr, 16, 290, 378, 80, "MEASURE", 0xFF4F00, 0xFFFFFF, &ui_font_inter_med_28, 14);
    lv_obj_add_event_cb(health_hr_idle_hi_measure_8, nav_app_cb, LV_EVENT_CLICKED, (void *)"health_hr_measuring");
    lv_obj_t *health_hr_idle_hi_cap24_9 = ui_mk_label(scr, 16, 380, 378, 26, "OPTICAL PPG (ESTIMATE)", &ui_font_inter_sb_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    (void)health_hr_idle_hi_cap24_9;
    for (int i = 0; i < 12; i++) {
        ui_mk_rect(scr, 16 + i * 30, 462, 18, 8, 0x4D1800, 4, false);
    }
}

static void build_app_health_vitals_live(lv_obj_t *scr, bool spo2_primary) {
    s_hm_is_spo2 = spo2_primary;
    s_hm_last_seq = 0;
    lv_obj_add_event_cb(scr, hlt_meas_del_cb, LV_EVENT_DELETE, NULL);
    pwr_keep_awake_set(PWR_KA_HEALTH_MEAS, true);
    max30103_meas_start(spo2_primary);

    ui_mk_label(scr, 20, 16, 190, 34, "Vital Signs", &ui_font_inter_sb_32, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    s_hm_qual_lbl = ui_mk_label(scr, 210, 22, 184, 24, "PLACE FINGER", &ui_font_inter_med_22, 0xFF9F0A, LV_TEXT_ALIGN_RIGHT);

    // Left Card: Live HR (BPM)
    ui_mk_rect(scr, 16, 62, 184, 112, 0x141416, 14, false);
    ui_mk_label(scr, 30, 72, 156, 24, "HEART RATE", &ui_font_inter_sb_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    s_hm_bpm_lbl = ui_mk_label(scr, 30, 102, 105, 58, "--", &ui_font_doto_56, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    ui_mk_label(scr, 138, 126, 54, 24, "BPM", &ui_font_inter_med_22, 0xFF4F00, LV_TEXT_ALIGN_LEFT);

    // Right Card: Live SpO2 (%)
    ui_mk_rect(scr, 210, 62, 184, 112, 0x141416, 14, false);
    ui_mk_label(scr, 224, 72, 156, 24, "SPO2", &ui_font_inter_sb_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    s_hm_spo2_lbl = ui_mk_label(scr, 224, 102, 156, 58, "--%", &ui_font_doto_56, 0x30D158, LV_TEXT_ALIGN_LEFT);

    // Live PPG Waveform Chart (40 samples, -100..100)
    s_hm_chart = lv_chart_create(scr);
    lv_obj_set_pos(s_hm_chart, 16, 184);
    lv_obj_set_size(s_hm_chart, 378, 164);
    lv_chart_set_type(s_hm_chart, LV_CHART_TYPE_LINE);
    lv_chart_set_update_mode(s_hm_chart, LV_CHART_UPDATE_MODE_SHIFT);
    lv_chart_set_point_count(s_hm_chart, MAX30103_PPG_BUF_LEN);
    lv_chart_set_range(s_hm_chart, LV_CHART_AXIS_PRIMARY_Y, -100, 100);
    lv_chart_set_div_line_count(s_hm_chart, 3, 5);
    lv_obj_set_style_bg_color(s_hm_chart, lv_color_hex(0x141416), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(s_hm_chart, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(s_hm_chart, 14, LV_PART_MAIN);
    lv_obj_set_style_border_width(s_hm_chart, 0, LV_PART_MAIN);
    lv_obj_set_style_line_color(s_hm_chart, lv_color_hex(0x242428), LV_PART_MAIN);
    lv_obj_set_style_line_width(s_hm_chart, 3, LV_PART_ITEMS);
    lv_obj_set_style_size(s_hm_chart, 0, LV_PART_INDICATOR);
    s_hm_ser = lv_chart_add_series(s_hm_chart, lv_color_hex(0xFF4F00), LV_CHART_AXIS_PRIMARY_Y);
    lv_chart_set_all_value(s_hm_chart, s_hm_ser, 0);

    // Progress Bar + Countdown + Stop
    s_hm_bar = ui_mk_bar(scr, 16, 360, 304, 14, 0, 0x141416, 0xFF4F00, 7);
    s_hm_sec = ui_mk_label(scr, 326, 354, 68, 26, "15s", &ui_font_inter_med_22, 0x8E8E93, LV_TEXT_ALIGN_RIGHT);

    lv_obj_t *cancel_btn = ui_mk_btn(scr, 16, 390, 378, 72, "STOP", 0x1E1E22, 0xFFFFFF, &ui_font_inter_med_28, 14);
    lv_obj_add_event_cb(cancel_btn, hlt_meas_cancel_cb, LV_EVENT_CLICKED, NULL);

    if (!s_hlt_meas_t) s_hlt_meas_t = lv_timer_create(hlt_meas_tick_cb, 80, NULL);
}

static void build_app_health_hr_measuring(lv_obj_t *scr) {
    build_app_health_vitals_live(scr, false);
}

static void build_app_health_hr_result(lv_obj_t *scr) {
    uint16_t bpm = dm_get_hr_bpm();
    char bhr[12];
    if (bpm > 0) snprintf(bhr, sizeof(bhr), "%u", (unsigned)bpm);
    else snprintf(bhr, sizeof(bhr), "--");
    const char *zone = (bpm == 0) ? "--" : (bpm < 60) ? "RESTING" : (bpm < 100) ? "NORMAL" : (bpm < 140) ? "CARDIO" : "PEAK";

    lv_obj_t *health_hr_result_h_title_0 = ui_mk_label(scr, 24, 16, 300, 38, "Health", &ui_font_inter_sb_32, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)health_hr_result_h_title_0;
    lv_obj_t *health_hr_result_hr_seg_s0_1 = ui_mk_btn(scr, 16, 60, 184, 80, "HR", 0xFF4F00, 0xFFFFFF, &ui_font_inter_sb_22, 14);
    (void)health_hr_result_hr_seg_s0_1;
    lv_obj_t *health_hr_result_hr_seg_s1_2 = ui_mk_btn(scr, 210, 60, 184, 80, "SPO2", 0x1E1E22, 0x8E8E93, &ui_font_inter_sb_22, 14);
    lv_obj_add_event_cb(health_hr_result_hr_seg_s1_2, nav_app_cb, LV_EVENT_CLICKED, (void *)"health_spo2_idle");
    lv_obj_t *health_hr_result_hr_v_3 = ui_mk_label(scr, 16, 160, 378, 62, bhr, &ui_font_doto_56, 0xFFFFFF, LV_TEXT_ALIGN_CENTER);
    (void)health_hr_result_hr_v_3;
    lv_obj_t *health_hr_result_hr_u_4 = ui_mk_label(scr, 16, 226, 378, 26, "BPM", &ui_font_inter_med_22, 0x8E8E93, LV_TEXT_ALIGN_CENTER);
    (void)health_hr_result_hr_u_4;
    lv_obj_t *health_hr_result_hr_zc_5 = ui_mk_label(scr, 16, 262, 378, 26, "ZONE", &ui_font_inter_sb_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    (void)health_hr_result_hr_zc_5;
    lv_obj_t *health_hr_result_hr_zone_6 = ui_mk_label(scr, 16, 292, 378, 30, zone, &ui_font_inter_sb_32, 0x30D158, LV_TEXT_ALIGN_CENTER);
    (void)health_hr_result_hr_zone_6;
    lv_obj_t *health_hr_result_hr_again_7 = ui_mk_btn(scr, 16, 380, 378, 80, "MEASURE AGAIN", 0xFF4F00, 0xFFFFFF, &ui_font_inter_med_28, 14);
    lv_obj_add_event_cb(health_hr_result_hr_again_7, nav_app_cb, LV_EVENT_CLICKED, (void *)"health_hr_measuring");
}

static void build_app_health_hr_error(lv_obj_t *scr) {
    bool present = max30103_is_present();
    lv_obj_t *health_hr_error_h_title_0 = ui_mk_label(scr, 24, 16, 300, 38, "Health", &ui_font_inter_sb_32, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)health_hr_error_h_title_0;
    lv_obj_t *health_hr_error_he_seg_s0_1 = ui_mk_btn(scr, 16, 60, 184, 80, "HR", 0xFF4F00, 0xFFFFFF, &ui_font_inter_sb_22, 14);
    (void)health_hr_error_he_seg_s0_1;
    lv_obj_t *health_hr_error_he_seg_s1_2 = ui_mk_btn(scr, 210, 60, 184, 80, "SPO2", 0x1E1E22, 0x8E8E93, &ui_font_inter_sb_22, 14);
    lv_obj_add_event_cb(health_hr_error_he_seg_s1_2, nav_app_cb, LV_EVENT_CLICKED, (void *)"health_spo2_idle");
    lv_obj_t *health_hr_error_he_icon_3 = ui_mk_img(scr, 181, 160, &ui_ic_heart, 0xFF453A, true);
    (void)health_hr_error_he_icon_3;
    lv_obj_t *health_hr_error_he_t_4 = ui_mk_label(scr, 16, 220, 378, 38, present ? "WEAR SNUGLY" : "NO SENSOR", &ui_font_inter_sb_32, 0xFF453A, LV_TEXT_ALIGN_CENTER);
    (void)health_hr_error_he_t_4;
    lv_obj_t *health_hr_error_he_s_5 = ui_mk_label(scr, 16, 266, 378, 26, present ? "Adjust strap" : "MAX30103 offline", &ui_font_inter_med_22, 0x8E8E93, LV_TEXT_ALIGN_CENTER);
    (void)health_hr_error_he_s_5;
    lv_obj_t *health_hr_error_he_retry_6 = ui_mk_btn(scr, 16, 380, 378, 80, "RETRY", 0xFF4F00, 0xFFFFFF, &ui_font_inter_med_28, 14);
    lv_obj_add_event_cb(health_hr_error_he_retry_6, nav_app_cb, LV_EVENT_CLICKED, (void *)"health_hr_measuring");
}

static void build_app_health_spo2_idle(lv_obj_t *scr) {
    uint8_t sp = dm_get_spo2_pct();
    char bsp[12];
    if (sp > 0) snprintf(bsp, sizeof(bsp), "%u%%", (unsigned)sp);
    else snprintf(bsp, sizeof(bsp), "--");

    lv_obj_t *health_spo2_idle_h_title_0 = ui_mk_label(scr, 24, 16, 300, 38, "Health", &ui_font_inter_sb_32, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)health_spo2_idle_h_title_0;
    lv_obj_t *health_spo2_idle_si_seg_s0_1 = ui_mk_btn(scr, 16, 60, 184, 80, "HR", 0x1E1E22, 0x8E8E93, &ui_font_inter_sb_22, 14);
    lv_obj_add_event_cb(health_spo2_idle_si_seg_s0_1, nav_app_cb, LV_EVENT_CLICKED, (void *)"health_hr_idle");
    lv_obj_t *health_spo2_idle_si_seg_s1_2 = ui_mk_btn(scr, 210, 60, 184, 80, "SPO2", 0xFF4F00, 0xFFFFFF, &ui_font_inter_sb_22, 14);
    (void)health_spo2_idle_si_seg_s1_2;
    lv_obj_t *health_spo2_idle_si_card_3 = ui_mk_rect(scr, 16, 150, 378, 130, 0x141416, 14, false);
    (void)health_spo2_idle_si_card_3;
    lv_obj_t *health_spo2_idle_si_cap_4 = ui_mk_label(scr, 36, 166, 200, 26, "LAST READ", &ui_font_inter_sb_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    (void)health_spo2_idle_si_cap_4;
    lv_obj_t *health_spo2_idle_si_v_5 = ui_mk_label(scr, 36, 196, 140, 60, bsp, &ui_font_doto_56, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)health_spo2_idle_si_v_5;
    lv_obj_t *health_spo2_idle_si_time_6 = ui_mk_label(scr, 250, 166, 124, 26, sp > 0 ? "SAVED" : "--", &ui_font_inter_med_22, 0x8E8E93, LV_TEXT_ALIGN_RIGHT);
    (void)health_spo2_idle_si_time_6;
    lv_obj_t *health_spo2_idle_si_measure_7 = ui_mk_btn(scr, 16, 290, 378, 80, "MEASURE", 0xFF4F00, 0xFFFFFF, &ui_font_inter_med_28, 14);
    lv_obj_add_event_cb(health_spo2_idle_si_measure_7, nav_app_cb, LV_EVENT_CLICKED, (void *)"health_spo2_measuring");
    lv_obj_t *health_spo2_idle_si_cap24_8 = ui_mk_label(scr, 16, 380, 378, 26, "OPTICAL PPG (ESTIMATE)", &ui_font_inter_sb_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    (void)health_spo2_idle_si_cap24_8;
    for (int i = 0; i < 12; i++) {
        ui_mk_rect(scr, 16 + i * 30, 462, 18, 8, 0x4D1800, 4, false);
    }
}

static void build_app_health_spo2_measuring(lv_obj_t *scr) {
    build_app_health_vitals_live(scr, true);
}

static void build_app_health_spo2_result(lv_obj_t *scr) {
    uint8_t sp = dm_get_spo2_pct();
    char bsp[12];
    if (sp > 0) snprintf(bsp, sizeof(bsp), "%u%%", (unsigned)sp);
    else snprintf(bsp, sizeof(bsp), "--");

    lv_obj_t *health_spo2_result_h_title_0 = ui_mk_label(scr, 24, 16, 300, 38, "Health", &ui_font_inter_sb_32, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)health_spo2_result_h_title_0;
    lv_obj_t *health_spo2_result_sr_seg_s0_1 = ui_mk_btn(scr, 16, 60, 184, 80, "HR", 0x1E1E22, 0x8E8E93, &ui_font_inter_sb_22, 14);
    lv_obj_add_event_cb(health_spo2_result_sr_seg_s0_1, nav_app_cb, LV_EVENT_CLICKED, (void *)"health_hr_idle");
    lv_obj_t *health_spo2_result_sr_seg_s1_2 = ui_mk_btn(scr, 210, 60, 184, 80, "SPO2", 0xFF4F00, 0xFFFFFF, &ui_font_inter_sb_22, 14);
    (void)health_spo2_result_sr_seg_s1_2;
    lv_obj_t *health_spo2_result_sr_v_3 = ui_mk_label(scr, 16, 160, 378, 62, bsp, &ui_font_doto_56, 0xFFFFFF, LV_TEXT_ALIGN_CENTER);
    (void)health_spo2_result_sr_v_3;
    lv_obj_t *health_spo2_result_sr_note_4 = ui_mk_label(scr, 16, 230, 378, 26, "ESTIMATE ONLY", &ui_font_inter_sb_22, 0x8E8E93, LV_TEXT_ALIGN_CENTER);
    (void)health_spo2_result_sr_note_4;
    lv_obj_t *health_spo2_result_sr_again_5 = ui_mk_btn(scr, 16, 380, 378, 80, "MEASURE AGAIN", 0xFF4F00, 0xFFFFFF, &ui_font_inter_med_28, 14);
    lv_obj_add_event_cb(health_spo2_result_sr_again_5, nav_app_cb, LV_EVENT_CLICKED, (void *)"health_spo2_measuring");
}

static void build_app_health_spo2_error(lv_obj_t *scr) {
    bool present = max30103_is_present();
    lv_obj_t *health_spo2_error_h_title_0 = ui_mk_label(scr, 24, 16, 300, 38, "Health", &ui_font_inter_sb_32, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)health_spo2_error_h_title_0;
    lv_obj_t *health_spo2_error_se_seg_s0_1 = ui_mk_btn(scr, 16, 60, 184, 80, "HR", 0x1E1E22, 0x8E8E93, &ui_font_inter_sb_22, 14);
    lv_obj_add_event_cb(health_spo2_error_se_seg_s0_1, nav_app_cb, LV_EVENT_CLICKED, (void *)"health_hr_idle");
    lv_obj_t *health_spo2_error_se_seg_s1_2 = ui_mk_btn(scr, 210, 60, 184, 80, "SPO2", 0xFF4F00, 0xFFFFFF, &ui_font_inter_sb_22, 14);
    (void)health_spo2_error_se_seg_s1_2;
    lv_obj_t *health_spo2_error_se_icon_3 = ui_mk_img(scr, 181, 160, &ui_ic_heart, 0xFF453A, true);
    (void)health_spo2_error_se_icon_3;
    lv_obj_t *health_spo2_error_se_t_4 = ui_mk_label(scr, 16, 220, 378, 38, present ? "WEAR SNUGLY" : "NO SENSOR", &ui_font_inter_sb_32, 0xFF453A, LV_TEXT_ALIGN_CENTER);
    (void)health_spo2_error_se_t_4;
    lv_obj_t *health_spo2_error_se_s_5 = ui_mk_label(scr, 16, 266, 378, 26, present ? "Adjust strap" : "MAX30103 offline", &ui_font_inter_med_22, 0x8E8E93, LV_TEXT_ALIGN_CENTER);
    (void)health_spo2_error_se_s_5;
    lv_obj_t *health_spo2_error_se_retry_6 = ui_mk_btn(scr, 16, 380, 378, 80, "RETRY", 0xFF4F00, 0xFFFFFF, &ui_font_inter_med_28, 14);
    lv_obj_add_event_cb(health_spo2_error_se_retry_6, nav_app_cb, LV_EVENT_CLICKED, (void *)"health_spo2_measuring");
}

static uint8_t s_edit_alarm_idx = 0;
static uint8_t s_edit_hour = 6;
static uint8_t s_edit_min = 30;
static lv_obj_t *s_ae_hv_lbl = NULL;
static lv_obj_t *s_ae_nv_lbl = NULL;

static lv_obj_t *s_ti_m_lbl = NULL;
static lv_obj_t *s_ti_s_lbl = NULL;

static lv_timer_t *s_timer_lv_t = NULL;
static lv_obj_t *s_tr_m_lbl = NULL;
static lv_obj_t *s_tr_s_lbl = NULL;
static lv_obj_t *s_tr_bar = NULL;
static lv_obj_t *s_tr_pause_btn = NULL;

static lv_timer_t *s_sw_lv_t = NULL;
static lv_obj_t *s_sw_m_lbl = NULL;
static lv_obj_t *s_sw_s_lbl = NULL;
static lv_obj_t *s_sw_l1_lbl = NULL;
static lv_obj_t *s_sw_l2_lbl = NULL;
static lv_obj_t *s_sw_start_btn = NULL;
static lv_obj_t *s_sw_lap_btn = NULL;

static void clock_seg_timer_cb(lv_event_t *e) {
    (void)e;
    bool run = false;
    uint32_t rem = 0, tot = 0;
    app_clock_timer_get(&run, &rem, &tot);
    if (app_clock_timer_is_done()) ui_apps_open_instant("clock_timer_done");
    else if (run) ui_apps_open_instant("clock_timer_run");
    else ui_apps_open_instant("clock_timer_idle");
}

static void alarm_sw_cb(lv_event_t *e) {
    uint8_t idx = (uint8_t)(uintptr_t)lv_event_get_user_data(e);
    dm_alarm_toggle(idx);
    app_clock_reschedule_alarm();
}

static void alarm_row_edit_cb(lv_event_t *e) {
    s_edit_alarm_idx = (uint8_t)(uintptr_t)lv_event_get_user_data(e);
    ui_apps_open("clock_alarm_edit");
}

static void alarm_add_cb(lv_event_t *e) {
    (void)e;
    dm_alarm_t a;
    uint8_t pick = 0;
    for (uint8_t i = 0; i < dm_alarm_count(); i++) {
        if (dm_alarm_get(i, &a) && !a.enabled) { pick = i; break; }
    }
    s_edit_alarm_idx = pick;
    ui_apps_open("clock_alarm_edit");
}

static void build_app_clock_alarm(lv_obj_t *scr) {
    dm_alarm_t a0 = { .hour = 6, .min = 30, .enabled = false }, a1 = { .hour = 7, .min = 0, .enabled = false };
    dm_alarm_get(0, &a0);
    dm_alarm_get(1, &a1);
    char b0h[8], b0m[8], b1h[8], b1m[8];
    snprintf(b0h, sizeof(b0h), "%02u", a0.hour % 24);
    snprintf(b0m, sizeof(b0m), "%02u", a0.min % 60);
    snprintf(b1h, sizeof(b1h), "%02u", a1.hour % 24);
    snprintf(b1m, sizeof(b1m), "%02u", a1.min % 60);

    lv_obj_t *clock_alarm_cl_title_0 = ui_mk_label(scr, 24, 16, 300, 38, "Alarm", &ui_font_inter_sb_32, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)clock_alarm_cl_title_0;
    lv_obj_t *clock_alarm_cl_seg_s0_1 = ui_mk_rect(scr, 16, 60, 119, 80, 0xFF4F00, 14, true);
    (void)clock_alarm_cl_seg_s0_1;
    lv_obj_t *clock_alarm_cl_seg_s0_i_2 = ui_mk_img(scr, 51, 76, &ui_ic_alarm, 0xFFFFFF, true);
    (void)clock_alarm_cl_seg_s0_i_2;
    lv_obj_t *clock_alarm_cl_seg_s1_3 = ui_mk_rect(scr, 145, 60, 119, 80, 0x1E1E22, 14, true);
    lv_obj_add_event_cb(clock_alarm_cl_seg_s1_3, clock_seg_timer_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_t *clock_alarm_cl_seg_s1_i_4 = ui_mk_img(scr, 180, 76, &ui_ic_timer, 0xFFFFFF, true);
    (void)clock_alarm_cl_seg_s1_i_4;
    lv_obj_t *clock_alarm_cl_seg_s2_5 = ui_mk_rect(scr, 274, 60, 119, 80, 0x1E1E22, 14, true);
    lv_obj_add_event_cb(clock_alarm_cl_seg_s2_5, nav_app_instant_cb, LV_EVENT_CLICKED, (void *)"clock_stopwatch");
    lv_obj_t *clock_alarm_cl_seg_s2_i_6 = ui_mk_img(scr, 309, 76, &ui_ic_stopwatch, 0xFFFFFF, true);
    (void)clock_alarm_cl_seg_s2_i_6;
    lv_obj_t *clock_alarm_ca_1_r_7 = ui_mk_rect(scr, 16, 150, 280, 80, 0x141416, 14, true);
    lv_obj_add_event_cb(clock_alarm_ca_1_r_7, alarm_row_edit_cb, LV_EVENT_CLICKED, (void *)(uintptr_t)0);
    lv_obj_t *clock_alarm_ca_1_t_s0_8 = ui_mk_label(scr, 37, 160, 69, 60, b0h, &ui_font_doto_56, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)clock_alarm_ca_1_t_s0_8;
    lv_obj_t *clock_alarm_ca_1_t_c0a_9 = ui_mk_rect(scr, 117, 180, 8, 8, 0xFFFFFF, 2, false);
    (void)clock_alarm_ca_1_t_c0a_9;
    lv_obj_t *clock_alarm_ca_1_t_c0b_10 = ui_mk_rect(scr, 117, 196, 8, 8, 0xFFFFFF, 2, false);
    (void)clock_alarm_ca_1_t_c0b_10;
    lv_obj_t *clock_alarm_ca_1_t_s1_11 = ui_mk_label(scr, 138, 160, 69, 60, b0m, &ui_font_doto_56, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)clock_alarm_ca_1_t_s1_11;
    lv_obj_t *clock_alarm_ca_1_sw_12 = ui_mk_switch(scr, 306, 168, 80, 44, a0.enabled, 0xFF4F00, 0xFF4F00);
    lv_obj_add_event_cb(clock_alarm_ca_1_sw_12, alarm_sw_cb, LV_EVENT_VALUE_CHANGED, (void *)(uintptr_t)0);
    lv_obj_t *clock_alarm_ca_2_r_13 = ui_mk_rect(scr, 16, 240, 280, 80, 0x141416, 14, true);
    lv_obj_add_event_cb(clock_alarm_ca_2_r_13, alarm_row_edit_cb, LV_EVENT_CLICKED, (void *)(uintptr_t)1);
    lv_obj_t *clock_alarm_ca_2_t_s0_14 = ui_mk_label(scr, 37, 250, 69, 60, b1h, &ui_font_doto_56, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)clock_alarm_ca_2_t_s0_14;
    lv_obj_t *clock_alarm_ca_2_t_c0a_15 = ui_mk_rect(scr, 117, 270, 8, 8, 0xFFFFFF, 2, false);
    (void)clock_alarm_ca_2_t_c0a_15;
    lv_obj_t *clock_alarm_ca_2_t_c0b_16 = ui_mk_rect(scr, 117, 286, 8, 8, 0xFFFFFF, 2, false);
    (void)clock_alarm_ca_2_t_c0b_16;
    lv_obj_t *clock_alarm_ca_2_t_s1_17 = ui_mk_label(scr, 138, 250, 69, 60, b1m, &ui_font_doto_56, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)clock_alarm_ca_2_t_s1_17;
    lv_obj_t *clock_alarm_ca_2_sw_18 = ui_mk_switch(scr, 306, 258, 80, 44, a1.enabled, 0xFF4F00, 0x141416);
    lv_obj_add_event_cb(clock_alarm_ca_2_sw_18, alarm_sw_cb, LV_EVENT_VALUE_CHANGED, (void *)(uintptr_t)1);
    lv_obj_t *clock_alarm_ca_add_19 = ui_mk_btn(scr, 16, 340, 378, 80, "ADD ALARM", 0x1E1E22, 0xFF4F00, &ui_font_inter_med_28, 14);
    lv_obj_add_event_cb(clock_alarm_ca_add_19, alarm_add_cb, LV_EVENT_CLICKED, NULL);
}

static void ae_refresh_labels(void) {
    char buf[8];
    if (s_ae_hv_lbl) { snprintf(buf, sizeof(buf), "%02u", s_edit_hour); lv_label_set_text(s_ae_hv_lbl, buf); }
    if (s_ae_nv_lbl) { snprintf(buf, sizeof(buf), "%02u", s_edit_min); lv_label_set_text(s_ae_nv_lbl, buf); }
}

static void ae_adj_cb(lv_event_t *e) {
    int op = (int)(intptr_t)lv_event_get_user_data(e);
    if (op == 1) s_edit_hour = (s_edit_hour + 1) % 24;
    else if (op == -1) s_edit_hour = (s_edit_hour + 23) % 24;
    else if (op == 2) s_edit_min = (s_edit_min + 1) % 60;
    else if (op == -2) s_edit_min = (s_edit_min + 59) % 60;
    ae_refresh_labels();
}

static void ae_save_cb(lv_event_t *e) {
    (void)e;
    dm_alarm_t a = { .hour = s_edit_hour, .min = s_edit_min, .enabled = true };
    dm_alarm_set(s_edit_alarm_idx, &a);
    app_clock_reschedule_alarm();
    ui_apps_open("clock_alarm");
}

static void ae_del_cb(lv_event_t *e) { (void)e; s_ae_hv_lbl = NULL; s_ae_nv_lbl = NULL; }

static void build_app_clock_alarm_edit(lv_obj_t *scr) {
    dm_alarm_t a = { .hour = 6, .min = 30, .enabled = false };
    dm_alarm_get(s_edit_alarm_idx, &a);
    s_edit_hour = a.hour % 24;
    s_edit_min = a.min % 60;
    lv_obj_add_event_cb(scr, ae_del_cb, LV_EVENT_DELETE, NULL);

    lv_obj_t *clock_alarm_edit_ce_title_0 = ui_mk_label(scr, 24, 16, 300, 38, "Edit Alarm", &ui_font_inter_sb_32, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)clock_alarm_edit_ce_title_0;
    lv_obj_t *clock_alarm_edit_ce_ch_1 = ui_mk_label(scr, 45, 58, 160, 26, "HOUR", &ui_font_inter_sb_22, 0x8E8E93, LV_TEXT_ALIGN_CENTER);
    (void)clock_alarm_edit_ce_ch_1;
    lv_obj_t *clock_alarm_edit_ce_cm_2 = ui_mk_label(scr, 205, 58, 160, 26, "MINUTE", &ui_font_inter_sb_22, 0x8E8E93, LV_TEXT_ALIGN_CENTER);
    (void)clock_alarm_edit_ce_cm_2;
    lv_obj_t *clock_alarm_edit_ce_hp_3 = ui_mk_btn(scr, 85, 90, 80, 80, "+", 0x1E1E22, 0xFFFFFF, &ui_font_inter_sb_32, 14);
    lv_obj_add_event_cb(clock_alarm_edit_ce_hp_3, ae_adj_cb, LV_EVENT_CLICKED, (void *)(intptr_t)1);
    lv_obj_t *clock_alarm_edit_ce_np_4 = ui_mk_btn(scr, 245, 90, 80, 80, "+", 0x1E1E22, 0xFFFFFF, &ui_font_inter_sb_32, 14);
    lv_obj_add_event_cb(clock_alarm_edit_ce_np_4, ae_adj_cb, LV_EVENT_CLICKED, (void *)(intptr_t)2);
    s_ae_hv_lbl = ui_mk_label(scr, 45, 180, 160, 60, "06", &ui_font_inter_sb_56, 0xFFFFFF, LV_TEXT_ALIGN_CENTER);
    s_ae_nv_lbl = ui_mk_label(scr, 205, 180, 160, 60, "30", &ui_font_inter_sb_56, 0xFFFFFF, LV_TEXT_ALIGN_CENTER);
    ae_refresh_labels();
    lv_obj_t *clock_alarm_edit_ce_hm_7 = ui_mk_btn(scr, 85, 260, 80, 80, "-", 0x1E1E22, 0xFFFFFF, &ui_font_inter_sb_32, 14);
    lv_obj_add_event_cb(clock_alarm_edit_ce_hm_7, ae_adj_cb, LV_EVENT_CLICKED, (void *)(intptr_t)-1);
    lv_obj_t *clock_alarm_edit_ce_nm_8 = ui_mk_btn(scr, 245, 260, 80, 80, "-", 0x1E1E22, 0xFFFFFF, &ui_font_inter_sb_32, 14);
    lv_obj_add_event_cb(clock_alarm_edit_ce_nm_8, ae_adj_cb, LV_EVENT_CLICKED, (void *)(intptr_t)-2);
    lv_obj_t *clock_alarm_edit_ce_save_9 = ui_mk_btn(scr, 16, 360, 378, 80, "SAVE", 0xFF4F00, 0xFFFFFF, &ui_font_inter_med_28, 14);
    lv_obj_add_event_cb(clock_alarm_edit_ce_save_9, ae_save_cb, LV_EVENT_CLICKED, NULL);
}

static void ti_refresh_labels(void) {
    bool run = false;
    uint32_t rem = 0, tot = 0;
    app_clock_timer_get(&run, &rem, &tot);
    char bm[16], bs[16];
    snprintf(bm, sizeof(bm), "%02lu", (unsigned long)((rem / 60) % 100));
    snprintf(bs, sizeof(bs), "%02lu", (unsigned long)(rem % 60));
    if (s_ti_m_lbl) lv_label_set_text(s_ti_m_lbl, bm);
    if (s_ti_s_lbl) lv_label_set_text(s_ti_s_lbl, bs);
}

static void ti_preset_cb(lv_event_t *e) {
    int32_t sec = (int32_t)(intptr_t)lv_event_get_user_data(e);
    app_clock_timer_reset();
    app_clock_timer_add_sec(sec);
    ti_refresh_labels();
}

static void ti_start_cb(lv_event_t *e) {
    (void)e;
    bool run = false;
    uint32_t rem = 0, tot = 0;
    app_clock_timer_get(&run, &rem, &tot);
    if (rem == 0) app_clock_timer_add_sec(60);
    if (!run) app_clock_timer_start_pause();
    ui_apps_open("clock_timer_run");
}

static void ti_del_cb(lv_event_t *e) { (void)e; s_ti_m_lbl = NULL; s_ti_s_lbl = NULL; }

static void build_app_clock_timer_idle(lv_obj_t *scr) {
    lv_obj_add_event_cb(scr, ti_del_cb, LV_EVENT_DELETE, NULL);
    lv_obj_t *clock_timer_idle_ct_title_0 = ui_mk_label(scr, 24, 16, 300, 38, "Timer", &ui_font_inter_sb_32, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)clock_timer_idle_ct_title_0;
    lv_obj_t *clock_timer_idle_ct_seg_s0_1 = ui_mk_rect(scr, 16, 60, 119, 80, 0x1E1E22, 14, true);
    lv_obj_add_event_cb(clock_timer_idle_ct_seg_s0_1, nav_app_instant_cb, LV_EVENT_CLICKED, (void *)"clock_alarm");
    lv_obj_t *clock_timer_idle_ct_seg_s0_i_2 = ui_mk_img(scr, 51, 76, &ui_ic_alarm, 0xFFFFFF, true);
    (void)clock_timer_idle_ct_seg_s0_i_2;
    lv_obj_t *clock_timer_idle_ct_seg_s1_3 = ui_mk_rect(scr, 145, 60, 119, 80, 0xFF4F00, 14, true);
    (void)clock_timer_idle_ct_seg_s1_3;
    lv_obj_t *clock_timer_idle_ct_seg_s1_i_4 = ui_mk_img(scr, 180, 76, &ui_ic_timer, 0xFFFFFF, true);
    (void)clock_timer_idle_ct_seg_s1_i_4;
    lv_obj_t *clock_timer_idle_ct_seg_s2_5 = ui_mk_rect(scr, 274, 60, 119, 80, 0x1E1E22, 14, true);
    lv_obj_add_event_cb(clock_timer_idle_ct_seg_s2_5, nav_app_instant_cb, LV_EVENT_CLICKED, (void *)"clock_stopwatch");
    lv_obj_t *clock_timer_idle_ct_seg_s2_i_6 = ui_mk_img(scr, 309, 76, &ui_ic_stopwatch, 0xFFFFFF, true);
    (void)clock_timer_idle_ct_seg_s2_i_6;
    s_ti_m_lbl = ui_mk_label(scr, 121, 160, 69, 62, "05", &ui_font_doto_56, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    lv_obj_t *clock_timer_idle_ct_disp_c0a_8 = ui_mk_rect(scr, 201, 180, 8, 8, 0xFFFFFF, 2, false);
    (void)clock_timer_idle_ct_disp_c0a_8;
    lv_obj_t *clock_timer_idle_ct_disp_c0b_9 = ui_mk_rect(scr, 201, 197, 8, 8, 0xFFFFFF, 2, false);
    (void)clock_timer_idle_ct_disp_c0b_9;
    s_ti_s_lbl = ui_mk_label(scr, 222, 160, 69, 62, "00", &ui_font_doto_56, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    ti_refresh_labels();
    lv_obj_t *clock_timer_idle_ct_p1_11 = ui_mk_btn(scr, 16, 240, 119, 80, "1 MIN", 0x1E1E22, 0xFFFFFF, &ui_font_inter_sb_22, 14);
    lv_obj_add_event_cb(clock_timer_idle_ct_p1_11, ti_preset_cb, LV_EVENT_CLICKED, (void *)(intptr_t)60);
    lv_obj_t *clock_timer_idle_ct_p5_12 = ui_mk_btn(scr, 145, 240, 119, 80, "5 MIN", 0x1E1E22, 0xFFFFFF, &ui_font_inter_sb_22, 14);
    lv_obj_add_event_cb(clock_timer_idle_ct_p5_12, ti_preset_cb, LV_EVENT_CLICKED, (void *)(intptr_t)300);
    lv_obj_t *clock_timer_idle_ct_p10_13 = ui_mk_btn(scr, 274, 240, 119, 80, "10 MIN", 0x1E1E22, 0xFFFFFF, &ui_font_inter_sb_22, 14);
    lv_obj_add_event_cb(clock_timer_idle_ct_p10_13, ti_preset_cb, LV_EVENT_CLICKED, (void *)(intptr_t)600);
    lv_obj_t *clock_timer_idle_ct_custom_14 = ui_mk_btn(scr, 16, 340, 378, 80, "START", 0xFF4F00, 0xFFFFFF, &ui_font_inter_med_28, 14);
    lv_obj_add_event_cb(clock_timer_idle_ct_custom_14, ti_start_cb, LV_EVENT_CLICKED, NULL);
}

static void tr_refresh(void) {
    bool run = false;
    uint32_t rem = 0, tot = 0;
    app_clock_timer_get(&run, &rem, &tot);
    if (app_clock_timer_is_done()) {
        if (s_timer_lv_t) { lv_timer_del(s_timer_lv_t); s_timer_lv_t = NULL; }
        s_tr_m_lbl = NULL; s_tr_s_lbl = NULL; s_tr_bar = NULL; s_tr_pause_btn = NULL;
        ui_apps_open("clock_timer_done");
        return;
    }
    char bm[16], bs[16];
    snprintf(bm, sizeof(bm), "%02lu", (unsigned long)((rem / 60) % 100));
    snprintf(bs, sizeof(bs), "%02lu", (unsigned long)(rem % 60));
    if (s_tr_m_lbl) lv_label_set_text(s_tr_m_lbl, bm);
    if (s_tr_s_lbl) lv_label_set_text(s_tr_s_lbl, bs);
    if (s_tr_bar) {
        int32_t pct = (tot > 0) ? (int32_t)((rem * 100) / tot) : 0;
        lv_bar_set_value(s_tr_bar, pct, LV_ANIM_OFF);
    }
    if (s_tr_pause_btn) {
        lv_obj_t *lbl = lv_obj_get_child(s_tr_pause_btn, 0);
        if (lbl) lv_label_set_text(lbl, run ? "PAUSE" : "RESUME");
    }
}

static void tr_tick_cb(lv_timer_t *t) { (void)t; tr_refresh(); }
static void tr_pause_cb(lv_event_t *e) { (void)e; app_clock_timer_start_pause(); tr_refresh(); }
static void tr_cancel_cb(lv_event_t *e) { (void)e; app_clock_timer_reset(); ui_apps_open("clock_timer_idle"); }
static void tr_del_cb(lv_event_t *e) {
    (void)e;
    if (s_timer_lv_t) { lv_timer_del(s_timer_lv_t); s_timer_lv_t = NULL; }
    s_tr_m_lbl = NULL; s_tr_s_lbl = NULL; s_tr_bar = NULL; s_tr_pause_btn = NULL;
    pwr_keep_awake_set(PWR_KA_TIMER_RUN, false);
}

static void build_app_clock_timer_run(lv_obj_t *scr) {
    lv_obj_add_event_cb(scr, tr_del_cb, LV_EVENT_DELETE, NULL);
    pwr_keep_awake_set(PWR_KA_TIMER_RUN, true);
    lv_obj_t *clock_timer_run_cr_title_0 = ui_mk_label(scr, 24, 16, 300, 38, "Timer", &ui_font_inter_sb_32, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)clock_timer_run_cr_title_0;
    lv_obj_t *clock_timer_run_cr_seg_s0_1 = ui_mk_rect(scr, 16, 60, 119, 80, 0x1E1E22, 14, true);
    lv_obj_add_event_cb(clock_timer_run_cr_seg_s0_1, nav_app_instant_cb, LV_EVENT_CLICKED, (void *)"clock_alarm");
    lv_obj_t *clock_timer_run_cr_seg_s0_i_2 = ui_mk_img(scr, 51, 76, &ui_ic_alarm, 0xFFFFFF, true);
    (void)clock_timer_run_cr_seg_s0_i_2;
    lv_obj_t *clock_timer_run_cr_seg_s1_3 = ui_mk_rect(scr, 145, 60, 119, 80, 0xFF4F00, 14, true);
    (void)clock_timer_run_cr_seg_s1_3;
    lv_obj_t *clock_timer_run_cr_seg_s1_i_4 = ui_mk_img(scr, 180, 76, &ui_ic_timer, 0xFFFFFF, true);
    (void)clock_timer_run_cr_seg_s1_i_4;
    lv_obj_t *clock_timer_run_cr_seg_s2_5 = ui_mk_rect(scr, 274, 60, 119, 80, 0x1E1E22, 14, true);
    lv_obj_add_event_cb(clock_timer_run_cr_seg_s2_5, nav_app_instant_cb, LV_EVENT_CLICKED, (void *)"clock_stopwatch");
    lv_obj_t *clock_timer_run_cr_seg_s2_i_6 = ui_mk_img(scr, 309, 76, &ui_ic_stopwatch, 0xFFFFFF, true);
    (void)clock_timer_run_cr_seg_s2_i_6;
    s_tr_m_lbl = ui_mk_label(scr, 37, 150, 136, 116, "00", &ui_font_doto_112, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    lv_obj_t *clock_timer_run_cr_disp_c0a_8 = ui_mk_rect(scr, 200, 188, 10, 10, 0xFFFFFF, 2, false);
    (void)clock_timer_run_cr_disp_c0a_8;
    lv_obj_t *clock_timer_run_cr_disp_c0b_9 = ui_mk_rect(scr, 200, 220, 10, 10, 0xFFFFFF, 2, false);
    (void)clock_timer_run_cr_disp_c0b_9;
    s_tr_s_lbl = ui_mk_label(scr, 239, 150, 136, 116, "00", &ui_font_doto_112, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    s_tr_bar = ui_mk_bar(scr, 66, 282, 278, 16, 100, 0x141416, 0xFF4F00, 8);
    s_tr_pause_btn = ui_mk_btn(scr, 16, 320, 184, 80, "PAUSE", 0xFF4F00, 0xFFFFFF, &ui_font_inter_med_28, 14);
    lv_obj_add_event_cb(s_tr_pause_btn, tr_pause_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_t *clock_timer_run_cr_cancel_13 = ui_mk_btn(scr, 210, 320, 184, 80, "CANCEL", 0x1E1E22, 0xFFFFFF, &ui_font_inter_med_28, 14);
    lv_obj_add_event_cb(clock_timer_run_cr_cancel_13, tr_cancel_cb, LV_EVENT_CLICKED, NULL);
    tr_refresh();
    if (!s_timer_lv_t) s_timer_lv_t = lv_timer_create(tr_tick_cb, 500, NULL);
}

static void td_ok_cb(lv_event_t *e) {
    (void)e;
    app_clock_dismiss_alarm();
    app_clock_timer_reset();
    ui_apps_open("clock_timer_idle");
}

static void build_app_clock_timer_done(lv_obj_t *scr) {
    lv_obj_t *clock_timer_done_cd_title_0 = ui_mk_label(scr, 24, 16, 300, 38, "Timer", &ui_font_inter_sb_32, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)clock_timer_done_cd_title_0;
    lv_obj_t *clock_timer_done_cd_seg0_1 = ui_mk_rect(scr, 16, 60, 119, 80, 0x1E1E22, 14, true);
    lv_obj_add_event_cb(clock_timer_done_cd_seg0_1, nav_app_instant_cb, LV_EVENT_CLICKED, (void *)"clock_alarm");
    lv_obj_t *clock_timer_done_cd_seg0_i_2 = ui_mk_img(scr, 51, 76, &ui_ic_alarm, 0xFFFFFF, true);
    (void)clock_timer_done_cd_seg0_i_2;
    lv_obj_t *clock_timer_done_cd_seg1_3 = ui_mk_rect(scr, 145, 60, 119, 80, 0xFF4F00, 14, true);
    (void)clock_timer_done_cd_seg1_3;
    lv_obj_t *clock_timer_done_cd_seg1_i_4 = ui_mk_img(scr, 180, 76, &ui_ic_timer, 0xFFFFFF, true);
    (void)clock_timer_done_cd_seg1_i_4;
    lv_obj_t *clock_timer_done_cd_seg2_5 = ui_mk_rect(scr, 274, 60, 119, 80, 0x1E1E22, 14, true);
    lv_obj_add_event_cb(clock_timer_done_cd_seg2_5, nav_app_instant_cb, LV_EVENT_CLICKED, (void *)"clock_stopwatch");
    lv_obj_t *clock_timer_done_cd_seg2_i_6 = ui_mk_img(scr, 309, 76, &ui_ic_stopwatch, 0xFFFFFF, true);
    (void)clock_timer_done_cd_seg2_i_6;
    lv_obj_t *clock_timer_done_cd_icon_7 = ui_mk_img(scr, 181, 160, &ui_ic_alarm, 0xFF4F00, true);
    (void)clock_timer_done_cd_icon_7;
    lv_obj_t *clock_timer_done_cd_t_8 = ui_mk_label(scr, 16, 220, 378, 38, "TIME UP", &ui_font_inter_sb_32, 0xFFFFFF, LV_TEXT_ALIGN_CENTER);
    (void)clock_timer_done_cd_t_8;
    lv_obj_t *clock_timer_done_cd_ok_9 = ui_mk_btn(scr, 16, 320, 378, 80, "OK", 0xFF4F00, 0xFFFFFF, &ui_font_inter_med_28, 14);
    lv_obj_add_event_cb(clock_timer_done_cd_ok_9, td_ok_cb, LV_EVENT_CLICKED, NULL);
}

static void sw_refresh(void) {
    bool run = false;
    uint64_t el = 0, l1 = 0, l2 = 0;
    app_clock_sw_get(&run, &el, &l1, &l2);
    uint32_t sec = (uint32_t)(el / 1000);
    char bm[8], bs[8], bl1[16], bl2[16];
    snprintf(bm, sizeof(bm), "%02lu", (unsigned long)((sec / 60) % 100));
    snprintf(bs, sizeof(bs), "%02lu", (unsigned long)(sec % 60));
    if (s_sw_m_lbl) lv_label_set_text(s_sw_m_lbl, bm);
    if (s_sw_s_lbl) lv_label_set_text(s_sw_s_lbl, bs);
    if (s_sw_l1_lbl) {
        if (l1 > 0) snprintf(bl1, sizeof(bl1), "%02lu:%02lu", (unsigned long)((l1 / 60000) % 100), (unsigned long)((l1 / 1000) % 60));
        else snprintf(bl1, sizeof(bl1), "--");
        lv_label_set_text(s_sw_l1_lbl, bl1);
    }
    if (s_sw_l2_lbl) {
        if (l2 > 0) snprintf(bl2, sizeof(bl2), "%02lu:%02lu", (unsigned long)((l2 / 60000) % 100), (unsigned long)((l2 / 1000) % 60));
        else snprintf(bl2, sizeof(bl2), "--");
        lv_label_set_text(s_sw_l2_lbl, bl2);
    }
    if (s_sw_start_btn) {
        lv_obj_t *lbl = lv_obj_get_child(s_sw_start_btn, 0);
        if (lbl) lv_label_set_text(lbl, run ? "PAUSE" : "START");
    }
    if (s_sw_lap_btn) {
        lv_obj_t *lbl = lv_obj_get_child(s_sw_lap_btn, 0);
        if (lbl) lv_label_set_text(lbl, run ? "LAP" : "RESET");
    }
}

static void sw_tick_cb(lv_timer_t *t) { (void)t; sw_refresh(); }
static void sw_start_cb(lv_event_t *e) { (void)e; app_clock_sw_start_pause(); sw_refresh(); }
static void sw_lap_cb(lv_event_t *e) { (void)e; app_clock_sw_lap_reset(); sw_refresh(); }
static void sw_del_cb(lv_event_t *e) {
    (void)e;
    if (s_sw_lv_t) { lv_timer_del(s_sw_lv_t); s_sw_lv_t = NULL; }
    s_sw_m_lbl = NULL; s_sw_s_lbl = NULL; s_sw_l1_lbl = NULL; s_sw_l2_lbl = NULL;
    s_sw_start_btn = NULL; s_sw_lap_btn = NULL;
}

static void build_app_clock_stopwatch(lv_obj_t *scr) {
    lv_obj_add_event_cb(scr, sw_del_cb, LV_EVENT_DELETE, NULL);
    lv_obj_t *clock_stopwatch_cs_title_0 = ui_mk_label(scr, 24, 16, 300, 38, "Stopwatch", &ui_font_inter_sb_32, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)clock_stopwatch_cs_title_0;
    lv_obj_t *clock_stopwatch_cs_seg_s0_1 = ui_mk_rect(scr, 16, 60, 119, 80, 0x1E1E22, 14, true);
    lv_obj_add_event_cb(clock_stopwatch_cs_seg_s0_1, nav_app_instant_cb, LV_EVENT_CLICKED, (void *)"clock_alarm");
    lv_obj_t *clock_stopwatch_cs_seg_s0_i_2 = ui_mk_img(scr, 51, 76, &ui_ic_alarm, 0xFFFFFF, true);
    (void)clock_stopwatch_cs_seg_s0_i_2;
    lv_obj_t *clock_stopwatch_cs_seg_s1_3 = ui_mk_rect(scr, 145, 60, 119, 80, 0x1E1E22, 14, true);
    lv_obj_add_event_cb(clock_stopwatch_cs_seg_s1_3, clock_seg_timer_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_t *clock_stopwatch_cs_seg_s1_i_4 = ui_mk_img(scr, 180, 76, &ui_ic_timer, 0xFFFFFF, true);
    (void)clock_stopwatch_cs_seg_s1_i_4;
    lv_obj_t *clock_stopwatch_cs_seg_s2_5 = ui_mk_rect(scr, 274, 60, 119, 80, 0xFF4F00, 14, true);
    (void)clock_stopwatch_cs_seg_s2_5;
    lv_obj_t *clock_stopwatch_cs_seg_s2_i_6 = ui_mk_img(scr, 309, 76, &ui_ic_stopwatch, 0xFFFFFF, true);
    (void)clock_stopwatch_cs_seg_s2_i_6;
    s_sw_m_lbl = ui_mk_label(scr, 37, 150, 136, 116, "00", &ui_font_doto_112, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    lv_obj_t *clock_stopwatch_cs_disp_c0a_8 = ui_mk_rect(scr, 200, 188, 10, 10, 0xFFFFFF, 2, false);
    (void)clock_stopwatch_cs_disp_c0a_8;
    lv_obj_t *clock_stopwatch_cs_disp_c0b_9 = ui_mk_rect(scr, 200, 220, 10, 10, 0xFFFFFF, 2, false);
    (void)clock_stopwatch_cs_disp_c0b_9;
    s_sw_s_lbl = ui_mk_label(scr, 239, 150, 136, 116, "00", &ui_font_doto_112, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    lv_obj_t *clock_stopwatch_cs_l1_11 = ui_mk_label(scr, 36, 278, 200, 26, "LAP 2", &ui_font_inter_sb_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    (void)clock_stopwatch_cs_l1_11;
    s_sw_l1_lbl = ui_mk_label(scr, 240, 278, 138, 26, "--", &ui_font_inter_med_22, 0xFFFFFF, LV_TEXT_ALIGN_RIGHT);
    lv_obj_t *clock_stopwatch_cs_l2_13 = ui_mk_label(scr, 36, 330, 200, 26, "LAP 1", &ui_font_inter_sb_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    (void)clock_stopwatch_cs_l2_13;
    s_sw_l2_lbl = ui_mk_label(scr, 240, 330, 138, 26, "--", &ui_font_inter_med_22, 0x8E8E93, LV_TEXT_ALIGN_RIGHT);
    s_sw_start_btn = ui_mk_btn(scr, 16, 396, 184, 80, "START", 0xFF4F00, 0xFFFFFF, &ui_font_inter_med_28, 14);
    lv_obj_add_event_cb(s_sw_start_btn, sw_start_cb, LV_EVENT_CLICKED, NULL);
    s_sw_lap_btn = ui_mk_btn(scr, 210, 396, 184, 80, "RESET", 0x1E1E22, 0xFFFFFF, &ui_font_inter_med_28, 14);
    lv_obj_add_event_cb(s_sw_lap_btn, sw_lap_cb, LV_EVENT_CLICKED, NULL);
    sw_refresh();
    if (!s_sw_lv_t) s_sw_lv_t = lv_timer_create(sw_tick_cb, 100, NULL);
}

static lv_obj_t *s_calc_disp_lbl = NULL;

static void calc_key_cb(lv_event_t *e) {
    const char *k = (const char *)lv_event_get_user_data(e);
    if (!k) return;
    app_calc_press(k);
    if (s_calc_disp_lbl) {
        char buf[32];
        app_calc_get_display(buf, sizeof(buf));
        lv_label_set_text(s_calc_disp_lbl, buf);
    }
}

static void calc_del_cb(lv_event_t *e) { (void)e; s_calc_disp_lbl = NULL; }

static void build_app_calc_basic(lv_obj_t *scr) {
    char buf[32];
    app_calc_get_display(buf, sizeof(buf));
    lv_obj_clear_flag(scr, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_event_cb(scr, calc_del_cb, LV_EVENT_DELETE, NULL);

    s_calc_disp_lbl = ui_mk_label(scr, 22, 20, 366, 64, buf, &ui_font_inter_sb_56, 0xFFFFFF, LV_TEXT_ALIGN_RIGHT);
    lv_obj_t *calc_basic_cb_k00_1 = ui_mk_btn(scr, 22, 94, 84, 60, "C", 0x141416, 0xFFFFFF, &ui_font_inter_med_28, 12);
    lv_obj_add_event_cb(calc_basic_cb_k00_1, calc_key_cb, LV_EVENT_CLICKED, (void *)"C");
    lv_obj_t *calc_basic_cb_k01_2 = ui_mk_btn(scr, 116, 94, 84, 60, "+/-", 0x141416, 0xFFFFFF, &ui_font_inter_med_28, 12);
    lv_obj_add_event_cb(calc_basic_cb_k01_2, calc_key_cb, LV_EVENT_CLICKED, (void *)"+/-");
    lv_obj_t *calc_basic_cb_k02_3 = ui_mk_btn(scr, 210, 94, 84, 60, "%", 0x141416, 0xFFFFFF, &ui_font_inter_med_28, 12);
    lv_obj_add_event_cb(calc_basic_cb_k02_3, calc_key_cb, LV_EVENT_CLICKED, (void *)"%");
    lv_obj_t *calc_basic_cb_k03_4 = ui_mk_btn(scr, 304, 94, 84, 60, "/", 0x1E1E22, 0xFFFFFF, &ui_font_inter_med_28, 12);
    lv_obj_add_event_cb(calc_basic_cb_k03_4, calc_key_cb, LV_EVENT_CLICKED, (void *)"/");
    lv_obj_t *calc_basic_cb_k10_5 = ui_mk_btn(scr, 22, 164, 84, 60, "7", 0x141416, 0xFFFFFF, &ui_font_inter_med_28, 12);
    lv_obj_add_event_cb(calc_basic_cb_k10_5, calc_key_cb, LV_EVENT_CLICKED, (void *)"7");
    lv_obj_t *calc_basic_cb_k11_6 = ui_mk_btn(scr, 116, 164, 84, 60, "8", 0x141416, 0xFFFFFF, &ui_font_inter_med_28, 12);
    lv_obj_add_event_cb(calc_basic_cb_k11_6, calc_key_cb, LV_EVENT_CLICKED, (void *)"8");
    lv_obj_t *calc_basic_cb_k12_7 = ui_mk_btn(scr, 210, 164, 84, 60, "9", 0x141416, 0xFFFFFF, &ui_font_inter_med_28, 12);
    lv_obj_add_event_cb(calc_basic_cb_k12_7, calc_key_cb, LV_EVENT_CLICKED, (void *)"9");
    lv_obj_t *calc_basic_cb_k13_8 = ui_mk_btn(scr, 304, 164, 84, 60, "x", 0x1E1E22, 0xFFFFFF, &ui_font_inter_med_28, 12);
    lv_obj_add_event_cb(calc_basic_cb_k13_8, calc_key_cb, LV_EVENT_CLICKED, (void *)"x");
    lv_obj_t *calc_basic_cb_k20_9 = ui_mk_btn(scr, 22, 234, 84, 60, "4", 0x141416, 0xFFFFFF, &ui_font_inter_med_28, 12);
    lv_obj_add_event_cb(calc_basic_cb_k20_9, calc_key_cb, LV_EVENT_CLICKED, (void *)"4");
    lv_obj_t *calc_basic_cb_k21_10 = ui_mk_btn(scr, 116, 234, 84, 60, "5", 0x141416, 0xFFFFFF, &ui_font_inter_med_28, 12);
    lv_obj_add_event_cb(calc_basic_cb_k21_10, calc_key_cb, LV_EVENT_CLICKED, (void *)"5");
    lv_obj_t *calc_basic_cb_k22_11 = ui_mk_btn(scr, 210, 234, 84, 60, "6", 0x141416, 0xFFFFFF, &ui_font_inter_med_28, 12);
    lv_obj_add_event_cb(calc_basic_cb_k22_11, calc_key_cb, LV_EVENT_CLICKED, (void *)"6");
    lv_obj_t *calc_basic_cb_k23_12 = ui_mk_btn(scr, 304, 234, 84, 60, "-", 0x1E1E22, 0xFFFFFF, &ui_font_inter_med_28, 12);
    lv_obj_add_event_cb(calc_basic_cb_k23_12, calc_key_cb, LV_EVENT_CLICKED, (void *)"-");
    lv_obj_t *calc_basic_cb_k30_13 = ui_mk_btn(scr, 22, 304, 84, 60, "1", 0x141416, 0xFFFFFF, &ui_font_inter_med_28, 12);
    lv_obj_add_event_cb(calc_basic_cb_k30_13, calc_key_cb, LV_EVENT_CLICKED, (void *)"1");
    lv_obj_t *calc_basic_cb_k31_14 = ui_mk_btn(scr, 116, 304, 84, 60, "2", 0x141416, 0xFFFFFF, &ui_font_inter_med_28, 12);
    lv_obj_add_event_cb(calc_basic_cb_k31_14, calc_key_cb, LV_EVENT_CLICKED, (void *)"2");
    lv_obj_t *calc_basic_cb_k32_15 = ui_mk_btn(scr, 210, 304, 84, 60, "3", 0x141416, 0xFFFFFF, &ui_font_inter_med_28, 12);
    lv_obj_add_event_cb(calc_basic_cb_k32_15, calc_key_cb, LV_EVENT_CLICKED, (void *)"3");
    lv_obj_t *calc_basic_cb_k33_16 = ui_mk_btn(scr, 304, 304, 84, 60, "+", 0x1E1E22, 0xFFFFFF, &ui_font_inter_med_28, 12);
    lv_obj_add_event_cb(calc_basic_cb_k33_16, calc_key_cb, LV_EVENT_CLICKED, (void *)"+");
    lv_obj_t *calc_basic_cb_k40_17 = ui_mk_btn(scr, 22, 374, 84, 60, "0", 0x141416, 0xFFFFFF, &ui_font_inter_med_28, 12);
    lv_obj_add_event_cb(calc_basic_cb_k40_17, calc_key_cb, LV_EVENT_CLICKED, (void *)"0");
    lv_obj_t *calc_basic_cb_k41_18 = ui_mk_btn(scr, 116, 374, 84, 60, ".", 0x141416, 0xFFFFFF, &ui_font_inter_med_28, 12);
    lv_obj_add_event_cb(calc_basic_cb_k41_18, calc_key_cb, LV_EVENT_CLICKED, (void *)".");
    lv_obj_t *calc_basic_cb_k42_19 = ui_mk_btn(scr, 210, 374, 84, 60, "DEL", 0x141416, 0xFFFFFF, &ui_font_inter_med_28, 12);
    lv_obj_add_event_cb(calc_basic_cb_k42_19, calc_key_cb, LV_EVENT_CLICKED, (void *)"DEL");
    lv_obj_t *calc_basic_cb_k43_20 = ui_mk_btn(scr, 304, 374, 84, 60, "=", 0xFF4F00, 0xFFFFFF, &ui_font_inter_med_28, 12);
    lv_obj_add_event_cb(calc_basic_cb_k43_20, calc_key_cb, LV_EVENT_CLICKED, (void *)"=");
}

static lv_obj_t *s_ct_expr = NULL, *s_ct_res = NULL, *s_ct_b1 = NULL, *s_ct_b2 = NULL, *s_ct_b3 = NULL;

static void ct_refresh(void) {
    int bill = 0, tip = 0, split = 1, total = 0, per = 0;
    app_calc_tools_get(&bill, &tip, &split, &total, &per);
    char b1[32], b2[16], b3[16], b4[16], b5[16];
    snprintf(b1, sizeof(b1), "%d%% OF %d", tip, bill);
    snprintf(b2, sizeof(b2), "%d", total - bill);
    snprintf(b3, sizeof(b3), "%d", bill);
    snprintf(b4, sizeof(b4), "%d", split);
    snprintf(b5, sizeof(b5), "%d", per);
    if (s_ct_expr) lv_label_set_text(s_ct_expr, b1);
    if (s_ct_res) lv_label_set_text(s_ct_res, b2);
    if (s_ct_b1) lv_label_set_text(s_ct_b1, b3);
    if (s_ct_b2) lv_label_set_text(s_ct_b2, b4);
    if (s_ct_b3) lv_label_set_text(s_ct_b3, b5);
}

static void ct_tip_cb(lv_event_t *e) { (void)e; app_calc_tools_adj(0, 5, 0); ct_refresh(); }
static void ct_split_cb(lv_event_t *e) { (void)e; app_calc_tools_adj(0, 0, 1); ct_refresh(); }
static void ct_del_cb(lv_event_t *e) {
    (void)e;
    s_ct_expr = NULL; s_ct_res = NULL; s_ct_b1 = NULL; s_ct_b2 = NULL; s_ct_b3 = NULL;
}

static void build_app_calc_tools(lv_obj_t *scr) {
    lv_obj_add_event_cb(scr, ct_del_cb, LV_EVENT_DELETE, NULL);
    lv_obj_t *calc_tools_ct_title_0 = ui_mk_label(scr, 24, 16, 300, 38, "Calculator", &ui_font_inter_sb_32, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)calc_tools_ct_title_0;
    lv_obj_t *calc_tools_ct_c1_1 = ui_mk_rect(scr, 16, 64, 378, 150, 0x141416, 14, true);
    lv_obj_add_event_cb(calc_tools_ct_c1_1, ct_tip_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_t *calc_tools_ct_c1cap_2 = ui_mk_label(scr, 36, 80, 200, 26, "PERCENT", &ui_font_inter_sb_22, 0xFF4F00, LV_TEXT_ALIGN_LEFT);
    (void)calc_tools_ct_c1cap_2;
    s_ct_expr = ui_mk_label(scr, 36, 112, 300, 34, "", &ui_font_inter_med_28, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    s_ct_res = ui_mk_label(scr, 36, 150, 200, 60, "", &ui_font_inter_sb_56, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    lv_obj_t *calc_tools_ct_c2_5 = ui_mk_rect(scr, 16, 224, 378, 180, 0x141416, 14, true);
    lv_obj_add_event_cb(calc_tools_ct_c2_5, ct_split_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_t *calc_tools_ct_c2cap_6 = ui_mk_label(scr, 36, 240, 200, 26, "SPLIT BILL", &ui_font_inter_sb_22, 0xFF4F00, LV_TEXT_ALIGN_LEFT);
    (void)calc_tools_ct_c2cap_6;
    lv_obj_t *calc_tools_ct_b1_7 = ui_mk_label(scr, 36, 282, 200, 26, "BILL", &ui_font_inter_sb_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    (void)calc_tools_ct_b1_7;
    s_ct_b1 = ui_mk_label(scr, 240, 276, 134, 38, "", &ui_font_inter_sb_32, 0xFFFFFF, LV_TEXT_ALIGN_RIGHT);
    lv_obj_t *calc_tools_ct_b2_9 = ui_mk_label(scr, 36, 320, 200, 26, "PEOPLE", &ui_font_inter_sb_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    (void)calc_tools_ct_b2_9;
    s_ct_b2 = ui_mk_label(scr, 240, 314, 134, 38, "", &ui_font_inter_sb_32, 0xFFFFFF, LV_TEXT_ALIGN_RIGHT);
    lv_obj_t *calc_tools_ct_b3_11 = ui_mk_label(scr, 36, 358, 200, 26, "EACH", &ui_font_inter_sb_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    (void)calc_tools_ct_b3_11;
    s_ct_b3 = ui_mk_label(scr, 240, 352, 134, 38, "", &ui_font_inter_sb_32, 0xFF4F00, LV_TEXT_ALIGN_RIGHT);
    ct_refresh();
}

static void memo_fab_cb(lv_event_t *e) {
    (void)e;
    app_memo_rec_start();
    ui_apps_open("memo_recording");
}

static void memo_row_cb(lv_event_t *e) {
    uint8_t idx = (uint8_t)(uintptr_t)lv_event_get_user_data(e);
    if (idx < app_memo_count()) {
        app_memo_select(idx);
        ui_apps_open("memo_play");
    }
}

static void build_app_memo_idle(lv_obj_t *scr) {
    uint8_t cnt = app_memo_count();
    char t0[24], t1[24], t2[24], d0[12], d1[12], d2[12];
    uint16_t s0 = 0, s1 = 0, s2 = 0;
    bool v0 = app_memo_get(0, t0, sizeof(t0), &s0);
    bool v1 = app_memo_get(1, t1, sizeof(t1), &s1);
    bool v2 = app_memo_get(2, t2, sizeof(t2), &s2);
    if (v0) snprintf(d0, sizeof(d0), "%u:%02u", (unsigned)(s0 / 60), (unsigned)(s0 % 60));
    else snprintf(d0, sizeof(d0), "--");
    if (v1) snprintf(d1, sizeof(d1), "%u:%02u", (unsigned)(s1 / 60), (unsigned)(s1 % 60));
    else snprintf(d1, sizeof(d1), "--");
    if (v2) snprintf(d2, sizeof(d2), "%u:%02u", (unsigned)(s2 / 60), (unsigned)(s2 % 60));
    else snprintf(d2, sizeof(d2), "--");

    lv_obj_t *memo_idle_vm_title_0 = ui_mk_label(scr, 24, 16, 300, 38, "Voice Memo", &ui_font_inter_sb_32, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)memo_idle_vm_title_0;
    lv_obj_t *memo_idle_vm_fab_1 = ui_mk_rect(scr, 157, 70, 96, 96, 0xFF4F00, 14, true);
    lv_obj_add_event_cb(memo_idle_vm_fab_1, memo_fab_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_t *memo_idle_vm_fab_i_2 = ui_mk_img(scr, 181, 94, &ui_ic_mic, 0xFFFFFF, true);
    (void)memo_idle_vm_fab_i_2;
    lv_obj_t *memo_idle_vm_cap_3 = ui_mk_label(scr, 16, 182, 378, 26, cnt > 0 ? "RECORDINGS" : "NO RECORDINGS", &ui_font_inter_sb_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    (void)memo_idle_vm_cap_3;
    lv_obj_t *memo_idle_vm_r0_4 = ui_mk_rect(scr, 16, 214, 378, 80, 0x141416, 14, v0);
    if (v0) lv_obj_add_event_cb(memo_idle_vm_r0_4, memo_row_cb, LV_EVENT_CLICKED, (void *)(uintptr_t)0);
    lv_obj_t *memo_idle_vm_r0_i_5 = ui_mk_img(scr, 28, 230, &ui_ic_mic, 0x8E8E93, true);
    (void)memo_idle_vm_r0_i_5;
    lv_obj_t *memo_idle_vm_r0_n_6 = ui_mk_label(scr, 88, 226, 220, 34, v0 ? t0 : "--", &ui_font_inter_med_28, v0 ? 0xFFFFFF : 0x525258, LV_TEXT_ALIGN_LEFT);
    (void)memo_idle_vm_r0_n_6;
    lv_obj_t *memo_idle_vm_r0_d_7 = ui_mk_label(scr, 88, 260, 120, 26, d0, &ui_font_inter_med_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    (void)memo_idle_vm_r0_d_7;
    lv_obj_t *memo_idle_vm_r1_8 = ui_mk_rect(scr, 16, 304, 378, 80, 0x141416, 14, v1);
    if (v1) lv_obj_add_event_cb(memo_idle_vm_r1_8, memo_row_cb, LV_EVENT_CLICKED, (void *)(uintptr_t)1);
    lv_obj_t *memo_idle_vm_r1_i_9 = ui_mk_img(scr, 28, 320, &ui_ic_mic, 0x8E8E93, true);
    (void)memo_idle_vm_r1_i_9;
    lv_obj_t *memo_idle_vm_r1_n_10 = ui_mk_label(scr, 88, 316, 220, 34, v1 ? t1 : "--", &ui_font_inter_med_28, v1 ? 0xFFFFFF : 0x525258, LV_TEXT_ALIGN_LEFT);
    (void)memo_idle_vm_r1_n_10;
    lv_obj_t *memo_idle_vm_r1_d_11 = ui_mk_label(scr, 88, 350, 120, 26, d1, &ui_font_inter_med_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    (void)memo_idle_vm_r1_d_11;
    lv_obj_t *memo_idle_vm_r2_12 = ui_mk_rect(scr, 16, 394, 378, 80, 0x141416, 14, v2);
    if (v2) lv_obj_add_event_cb(memo_idle_vm_r2_12, memo_row_cb, LV_EVENT_CLICKED, (void *)(uintptr_t)2);
    lv_obj_t *memo_idle_vm_r2_i_13 = ui_mk_img(scr, 28, 410, &ui_ic_mic, 0x8E8E93, true);
    (void)memo_idle_vm_r2_i_13;
    lv_obj_t *memo_idle_vm_r2_n_14 = ui_mk_label(scr, 88, 406, 220, 34, v2 ? t2 : "--", &ui_font_inter_med_28, v2 ? 0xFFFFFF : 0x525258, LV_TEXT_ALIGN_LEFT);
    (void)memo_idle_vm_r2_n_14;
    lv_obj_t *memo_idle_vm_r2_d_15 = ui_mk_label(scr, 88, 440, 120, 26, d2, &ui_font_inter_med_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    (void)memo_idle_vm_r2_d_15;
}

static lv_timer_t *s_memo_rec_t = NULL;
static lv_obj_t *s_mr_m = NULL;
static lv_obj_t *s_mr_s = NULL;

static void memo_rec_tick_cb(lv_timer_t *t) {
    (void)t;
    uint16_t sec = app_memo_rec_elapsed_sec();
    char bm[8], bs[8];
    snprintf(bm, sizeof(bm), "%02u", (unsigned)((sec / 60) % 100));
    snprintf(bs, sizeof(bs), "%02u", (unsigned)(sec % 60));
    if (s_mr_m) lv_label_set_text(s_mr_m, bm);
    if (s_mr_s) lv_label_set_text(s_mr_s, bs);
}

static void memo_rec_stop_cb(lv_event_t *e) {
    (void)e;
    app_memo_rec_stop();
    ui_apps_open("memo_idle");
}

static void memo_rec_del_cb(lv_event_t *e) {
    (void)e;
    if (s_memo_rec_t) { lv_timer_del(s_memo_rec_t); s_memo_rec_t = NULL; }
    s_mr_m = NULL; s_mr_s = NULL;
    pwr_keep_awake_set(PWR_KA_MEMO_REC, false);
}

static void build_app_memo_recording(lv_obj_t *scr) {
    lv_obj_add_event_cb(scr, memo_rec_del_cb, LV_EVENT_DELETE, NULL);
    pwr_keep_awake_set(PWR_KA_MEMO_REC, true);
    lv_obj_t *memo_recording_vr_title_0 = ui_mk_label(scr, 24, 16, 300, 38, "Voice Memo", &ui_font_inter_sb_32, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)memo_recording_vr_title_0;
    s_mr_m = ui_mk_label(scr, 37, 70, 136, 116, "00", &ui_font_doto_112, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    lv_obj_t *memo_recording_vr_timer_c0a_2 = ui_mk_rect(scr, 200, 108, 10, 10, 0xFFFFFF, 2, false);
    (void)memo_recording_vr_timer_c0a_2;
    lv_obj_t *memo_recording_vr_timer_c0b_3 = ui_mk_rect(scr, 200, 140, 10, 10, 0xFFFFFF, 2, false);
    (void)memo_recording_vr_timer_c0b_3;
    s_mr_s = ui_mk_label(scr, 239, 70, 136, 116, "00", &ui_font_doto_112, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    lv_obj_t *memo_recording_vr_hint_5 = ui_mk_label(scr, 16, 192, 378, 26, "RECORDING", &ui_font_inter_sb_22, 0xFF453A, LV_TEXT_ALIGN_CENTER);
    (void)memo_recording_vr_hint_5;
    for (int i = 0; i < 16; i++) {
        lv_coord_t bh = (lv_coord_t)(18 + ((i * 17) % 36));
        ui_mk_rect(scr, 49 + i * 20, 300 - bh, 12, bh, 0xFF4F00, 4, false);
    }
    lv_obj_t *memo_recording_vr_stop_22 = ui_mk_rect(scr, 157, 340, 96, 96, 0x141416, 14, true);
    lv_obj_add_event_cb(memo_recording_vr_stop_22, memo_rec_stop_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_t *memo_recording_vr_stop_i_23 = ui_mk_img(scr, 181, 364, &ui_ic_stop, 0xFFFFFF, true);
    (void)memo_recording_vr_stop_i_23;
    memo_rec_tick_cb(NULL);
    if (!s_memo_rec_t) s_memo_rec_t = lv_timer_create(memo_rec_tick_cb, 500, NULL);
}

static lv_timer_t *s_mp_t = NULL;
static lv_obj_t *s_mp_bar = NULL;
static lv_obj_t *s_mp_t1 = NULL;
static lv_obj_t *s_mp_play_i = NULL;
static uint16_t s_mp_pos = 0;
static uint16_t s_mp_dur = 0;
static bool s_mp_playing = false;

static void mp_refresh(void) {
    char b[12];
    snprintf(b, sizeof(b), "%u:%02u", (unsigned)(s_mp_pos / 60), (unsigned)(s_mp_pos % 60));
    if (s_mp_t1) lv_label_set_text(s_mp_t1, b);
    if (s_mp_bar) {
        int32_t pct = (s_mp_dur > 0) ? (int32_t)((s_mp_pos * 100U) / s_mp_dur) : 0;
        lv_bar_set_value(s_mp_bar, pct, LV_ANIM_OFF);
    }
    if (s_mp_play_i) lv_img_set_src(s_mp_play_i, s_mp_playing ? &ui_ic_pause : &ui_ic_play);
}

static void mp_tick_cb(lv_timer_t *t) {
    (void)t;
    if (!s_mp_playing) return;
    if (s_mp_pos < s_mp_dur) s_mp_pos++;
    else { s_mp_playing = false; s_mp_pos = 0; }
    mp_refresh();
}

static void mp_play_cb(lv_event_t *e) { (void)e; s_mp_playing = !s_mp_playing; mp_refresh(); }

static void mp_step_cb(lv_event_t *e) {
    int dir = (int)(intptr_t)lv_event_get_user_data(e);
    uint8_t cnt = app_memo_count();
    if (cnt > 1) {
        uint8_t cur = app_memo_get_selected();
        cur = (uint8_t)((cur + cnt + dir) % cnt);
        app_memo_select(cur);
        ui_apps_open("memo_play");
    }
}

static void mp_delete_cb(lv_event_t *e) {
    (void)e;
    app_memo_delete(app_memo_get_selected());
    ui_apps_open("memo_idle");
}

static void mp_del_cb(lv_event_t *e) {
    (void)e;
    if (s_mp_t) { lv_timer_del(s_mp_t); s_mp_t = NULL; }
    s_mp_bar = NULL; s_mp_t1 = NULL; s_mp_play_i = NULL; s_mp_playing = false;
}

static void build_app_memo_play(lv_obj_t *scr) {
    char title[24] = "--", dur_s[12] = "0:00";
    s_mp_dur = 0; s_mp_pos = 0; s_mp_playing = false;
    app_memo_get(app_memo_get_selected(), title, sizeof(title), &s_mp_dur);
    snprintf(dur_s, sizeof(dur_s), "%u:%02u", (unsigned)(s_mp_dur / 60), (unsigned)(s_mp_dur % 60));
    lv_obj_add_event_cb(scr, mp_del_cb, LV_EVENT_DELETE, NULL);

    lv_obj_t *memo_play_vp_title_0 = ui_mk_label(scr, 24, 16, 300, 38, "Voice Memo", &ui_font_inter_sb_32, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)memo_play_vp_title_0;
    lv_obj_t *memo_play_vp_name_1 = ui_mk_label(scr, 16, 66, 378, 34, title, &ui_font_inter_med_28, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)memo_play_vp_name_1;
    s_mp_bar = ui_mk_bar(scr, 36, 116, 338, 12, 0, 0x141416, 0xFF4F00, 6);
    s_mp_t1 = ui_mk_label(scr, 36, 136, 100, 26, "0:00", &ui_font_inter_med_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    lv_obj_t *memo_play_vp_t2_4 = ui_mk_label(scr, 274, 136, 100, 26, dur_s, &ui_font_inter_med_22, 0x8E8E93, LV_TEXT_ALIGN_RIGHT);
    (void)memo_play_vp_t2_4;
    lv_obj_t *memo_play_vp_prev_r_5 = ui_mk_rect(scr, 52, 190, 80, 80, 0x1E1E22, 14, true);
    lv_obj_add_event_cb(memo_play_vp_prev_r_5, mp_step_cb, LV_EVENT_CLICKED, (void *)(intptr_t)-1);
    lv_obj_t *memo_play_vp_prev_i_6 = ui_mk_img(scr, 68, 206, &ui_ic_prev, 0xFFFFFF, true);
    (void)memo_play_vp_prev_i_6;
    lv_obj_t *memo_play_vp_play_r_7 = ui_mk_rect(scr, 165, 190, 80, 80, 0xFF4F00, 14, true);
    lv_obj_add_event_cb(memo_play_vp_play_r_7, mp_play_cb, LV_EVENT_CLICKED, NULL);
    s_mp_play_i = ui_mk_img(scr, 181, 206, &ui_ic_play, 0xFFFFFF, true);
    lv_obj_t *memo_play_vp_next_r_9 = ui_mk_rect(scr, 278, 190, 80, 80, 0x1E1E22, 14, true);
    lv_obj_add_event_cb(memo_play_vp_next_r_9, mp_step_cb, LV_EVENT_CLICKED, (void *)(intptr_t)1);
    lv_obj_t *memo_play_vp_next_i_10 = ui_mk_img(scr, 294, 206, &ui_ic_next, 0xFFFFFF, true);
    (void)memo_play_vp_next_i_10;
    lv_obj_t *memo_play_vp_del_11 = ui_mk_btn(scr, 16, 310, 378, 80, "DELETE", 0x1E1E22, 0xFF453A, &ui_font_inter_med_28, 14);
    lv_obj_add_event_cb(memo_play_vp_del_11, mp_delete_cb, LV_EVENT_CLICKED, NULL);
    if (!s_mp_t) s_mp_t = lv_timer_create(mp_tick_cb, 1000, NULL);
}

void ui_apps_refresh_music(void) {
    ui_music_refresh_all();
}

static void build_app_music_player(lv_obj_t *scr) {
    ui_music_build_app(scr);
}

static void build_app_music_nothing(lv_obj_t *scr) {
    lv_obj_t *music_nothing_mu_art_0 = ui_mk_rect(scr, 115, 56, 180, 180, 0x141416, 14, false);
    (void)music_nothing_mu_art_0;
    lv_obj_t *music_nothing_mu_art_i_1 = ui_mk_img(scr, 181, 122, &ui_ic_play, 0x525258, true);
    (void)music_nothing_mu_art_i_1;
    lv_obj_t *music_nothing_mu_title_2 = ui_mk_label(scr, 24, 250, 362, 38, "Nothing playing", &ui_font_inter_sb_32, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    (void)music_nothing_mu_title_2;
    lv_obj_t *music_nothing_mu_artist_3 = ui_mk_label(scr, 24, 294, 362, 26, "No device", &ui_font_inter_med_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    (void)music_nothing_mu_artist_3;
    lv_obj_t *music_nothing_mu_bar_4 = ui_mk_bar(scr, 36, 336, 338, 12, 0, 0x141416, 0xFF4F00, 6);
    (void)music_nothing_mu_bar_4;
    lv_obj_t *music_nothing_mu_t1_5 = ui_mk_label(scr, 36, 354, 100, 26, "--", &ui_font_inter_med_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    (void)music_nothing_mu_t1_5;
    lv_obj_t *music_nothing_mu_t2_6 = ui_mk_label(scr, 274, 354, 100, 26, "--", &ui_font_inter_med_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    (void)music_nothing_mu_t2_6;
    lv_obj_t *music_nothing_mu_prev_r_7 = ui_mk_rect(scr, 55, 390, 80, 80, 0x141416, 14, false);
    (void)music_nothing_mu_prev_r_7;
    lv_obj_t *music_nothing_mu_prev_i_8 = ui_mk_img(scr, 71, 406, &ui_ic_prev, 0x525258, true);
    (void)music_nothing_mu_prev_i_8;
    lv_obj_t *music_nothing_mu_play_r_9 = ui_mk_rect(scr, 165, 390, 80, 80, 0x141416, 14, false);
    (void)music_nothing_mu_play_r_9;
    lv_obj_t *music_nothing_mu_play_i_10 = ui_mk_img(scr, 181, 406, &ui_ic_play, 0x525258, true);
    (void)music_nothing_mu_play_i_10;
    lv_obj_t *music_nothing_mu_next_r_11 = ui_mk_rect(scr, 275, 390, 80, 80, 0x141416, 14, false);
    (void)music_nothing_mu_next_r_11;
    lv_obj_t *music_nothing_mu_next_i_12 = ui_mk_img(scr, 291, 406, &ui_ic_next, 0x525258, true);
    (void)music_nothing_mu_next_i_12;
}

static void fp_ring_cb(lv_event_t *e) {
    (void)e;
    if (!dm_get_ble_connected()) {
        ui_apps_open("find_phone_off");
        return;
    }
    ble_manager_send_cmd("CMD|FIND_PHONE|1");
    ui_apps_open("find_phone_ringing");
}

static void fp_stop_cb(lv_event_t *e) {
    (void)e;
    ble_manager_send_cmd("CMD|FIND_PHONE|0");
    ui_apps_open("find_phone_idle");
}

static void build_app_find_phone_idle(lv_obj_t *scr) {
    lv_obj_t *find_phone_idle_fp_title_0 = ui_mk_label(scr, 24, 16, 300, 38, "Find Phone", &ui_font_inter_sb_32, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)find_phone_idle_fp_title_0;
    lv_obj_t *find_phone_idle_fp_icon_1 = ui_mk_img(scr, 181, 150, &ui_ic_phone_find, 0xFFFFFF, true);
    (void)find_phone_idle_fp_icon_1;
    lv_obj_t *find_phone_idle_fp_s_2 = ui_mk_label(scr, 16, 214, 378, 26, dm_get_ble_connected() ? "Phone nearby" : "No BLE link", &ui_font_inter_med_22, 0x8E8E93, LV_TEXT_ALIGN_CENTER);
    (void)find_phone_idle_fp_s_2;
    lv_obj_t *find_phone_idle_fp_ring_3 = ui_mk_btn(scr, 16, 300, 378, 80, "RING PHONE", 0xFF4F00, 0xFFFFFF, &ui_font_inter_med_28, 14);
    lv_obj_add_event_cb(find_phone_idle_fp_ring_3, fp_ring_cb, LV_EVENT_CLICKED, NULL);
}

static void build_app_find_phone_ringing(lv_obj_t *scr) {
    lv_obj_t *find_phone_ringing_fr_title_0 = ui_mk_label(scr, 24, 16, 300, 38, "Find Phone", &ui_font_inter_sb_32, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)find_phone_ringing_fr_title_0;
    lv_obj_t *find_phone_ringing_fr_icon_1 = ui_mk_img(scr, 181, 150, &ui_ic_phone_find, 0xFF4F00, true);
    (void)find_phone_ringing_fr_icon_1;
    lv_obj_t *find_phone_ringing_fr_t_2 = ui_mk_label(scr, 16, 214, 378, 38, "RINGING", &ui_font_inter_sb_32, 0xFF4F00, LV_TEXT_ALIGN_CENTER);
    (void)find_phone_ringing_fr_t_2;
    lv_obj_t *find_phone_ringing_fr_stop_3 = ui_mk_btn(scr, 16, 300, 378, 80, "STOP", 0x1E1E22, 0xFFFFFF, &ui_font_inter_med_28, 14);
    lv_obj_add_event_cb(find_phone_ringing_fr_stop_3, fp_stop_cb, LV_EVENT_CLICKED, NULL);
}

static void build_app_find_phone_off(lv_obj_t *scr) {
    lv_obj_t *find_phone_off_fo_title_0 = ui_mk_label(scr, 24, 16, 300, 38, "Find Phone", &ui_font_inter_sb_32, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)find_phone_off_fo_title_0;
    lv_obj_t *find_phone_off_fo_icon_1 = ui_mk_img(scr, 181, 150, &ui_ic_bt_off, 0xFF453A, true);
    (void)find_phone_off_fo_icon_1;
    lv_obj_t *find_phone_off_fo_t_2 = ui_mk_label(scr, 16, 214, 378, 38, "DISCONNECT", &ui_font_inter_sb_32, 0x8E8E93, LV_TEXT_ALIGN_CENTER);
    (void)find_phone_off_fo_t_2;
    lv_obj_t *find_phone_off_fo_s_3 = ui_mk_label(scr, 16, 260, 378, 26, "No BLE link", &ui_font_inter_med_22, 0x8E8E93, LV_TEXT_ALIGN_CENTER);
    (void)find_phone_off_fo_s_3;
    lv_obj_t *find_phone_off_fo_retry_4 = ui_mk_btn(scr, 16, 300, 378, 80, "GO TO PAIR", 0x1E1E22, 0xFFFFFF, &ui_font_inter_med_28, 14);
    (void)find_phone_off_fo_retry_4;
    lv_obj_add_event_cb(find_phone_off_fo_retry_4, nav_app_cb, LV_EVENT_CLICKED, "set_connection");
}

static void fl_tap_cb(lv_event_t *e) { (void)e; app_flashlight_toggle_level(); }
static void fl_del_cb(lv_event_t *e) {
    (void)e;
    app_flashlight_exit();
    pwr_keep_awake_set(PWR_KA_FLASHLIGHT, false);
}

static void build_app_flashlight_on(lv_obj_t *scr) {
    app_flashlight_enter();
    pwr_keep_awake_set(PWR_KA_FLASHLIGHT, true);
    lv_obj_add_event_cb(scr, fl_del_cb, LV_EVENT_DELETE, NULL);
    lv_obj_t *flashlight_on_fl_bg_0 = ui_mk_rect(scr, 0, 0, 410, 502, 0xFFFFFF, 0, true);
    lv_obj_add_event_cb(flashlight_on_fl_bg_0, fl_tap_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_t *flashlight_on_fl_hint_1 = ui_mk_label(scr, 16, 238, 378, 26, "TAP DIM / SWIPE EXIT", &ui_font_inter_sb_22, 0x000000, LV_TEXT_ALIGN_CENTER);
    (void)flashlight_on_fl_hint_1;
}

static void build_app_settings_main(lv_obj_t *scr) {
    lv_obj_t *settings_main_st_title_0 = ui_mk_label(scr, 24, 16, 300, 38, "Settings", &ui_font_inter_sb_32, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)settings_main_st_title_0;
    lv_obj_t *settings_main_st_Connection_t_1 = ui_mk_rect(scr, 16, 64, 184, 110, 0x1E1E22, 14, true);
    (void)settings_main_st_Connection_t_1;
    lv_obj_add_event_cb(settings_main_st_Connection_t_1, nav_app_cb, LV_EVENT_CLICKED, "set_connection");
    lv_obj_t *settings_main_st_Connection_i_2 = ui_mk_img(scr, 84, 80, &ui_ic_bt, 0xFFFFFF, true);
    (void)settings_main_st_Connection_i_2;
    lv_obj_t *settings_main_st_Connection_l_3 = ui_mk_label(scr, 16, 134, 184, 26, "CONNECTION", &ui_font_inter_med_22, 0xFFFFFF, LV_TEXT_ALIGN_CENTER);
    (void)settings_main_st_Connection_l_3;
    lv_obj_t *settings_main_st_Display_t_4 = ui_mk_rect(scr, 210, 64, 184, 110, 0x1E1E22, 14, true);
    (void)settings_main_st_Display_t_4;
    lv_obj_add_event_cb(settings_main_st_Display_t_4, nav_app_cb, LV_EVENT_CLICKED, "set_display");
    lv_obj_t *settings_main_st_Display_i_5 = ui_mk_img(scr, 278, 80, &ui_ic_sun, 0xFFFFFF, true);
    (void)settings_main_st_Display_i_5;
    lv_obj_t *settings_main_st_Display_l_6 = ui_mk_label(scr, 210, 134, 184, 26, "DISPLAY", &ui_font_inter_med_22, 0xFFFFFF, LV_TEXT_ALIGN_CENTER);
    (void)settings_main_st_Display_l_6;
    lv_obj_t *settings_main_st_Sound_t_7 = ui_mk_rect(scr, 16, 184, 184, 110, 0x1E1E22, 14, true);
    (void)settings_main_st_Sound_t_7;
    lv_obj_add_event_cb(settings_main_st_Sound_t_7, nav_app_cb, LV_EVENT_CLICKED, "set_sound");
    lv_obj_t *settings_main_st_Sound_i_8 = ui_mk_img(scr, 84, 200, &ui_ic_bell, 0xFFFFFF, true);
    (void)settings_main_st_Sound_i_8;
    lv_obj_t *settings_main_st_Sound_l_9 = ui_mk_label(scr, 16, 254, 184, 26, "SOUND", &ui_font_inter_med_22, 0xFFFFFF, LV_TEXT_ALIGN_CENTER);
    (void)settings_main_st_Sound_l_9;
    lv_obj_t *settings_main_st_Health_t_10 = ui_mk_rect(scr, 210, 184, 184, 110, 0x1E1E22, 14, true);
    (void)settings_main_st_Health_t_10;
    lv_obj_add_event_cb(settings_main_st_Health_t_10, nav_app_cb, LV_EVENT_CLICKED, "set_health");
    lv_obj_t *settings_main_st_Health_i_11 = ui_mk_img(scr, 278, 200, &ui_ic_heart, 0xFFFFFF, true);
    (void)settings_main_st_Health_i_11;
    lv_obj_t *settings_main_st_Health_l_12 = ui_mk_label(scr, 210, 254, 184, 26, "HEALTH", &ui_font_inter_med_22, 0xFFFFFF, LV_TEXT_ALIGN_CENTER);
    (void)settings_main_st_Health_l_12;
    lv_obj_t *settings_main_st_Battery_t_13 = ui_mk_rect(scr, 16, 304, 184, 110, 0x1E1E22, 14, true);
    (void)settings_main_st_Battery_t_13;
    lv_obj_add_event_cb(settings_main_st_Battery_t_13, nav_app_cb, LV_EVENT_CLICKED, "set_battery");
    lv_obj_t *settings_main_st_Battery_i_14 = ui_mk_img(scr, 84, 320, &ui_ic_battery, 0xFFFFFF, true);
    (void)settings_main_st_Battery_i_14;
    lv_obj_t *settings_main_st_Battery_l_15 = ui_mk_label(scr, 16, 374, 184, 26, "BATTERY", &ui_font_inter_med_22, 0xFFFFFF, LV_TEXT_ALIGN_CENTER);
    (void)settings_main_st_Battery_l_15;
    lv_obj_t *settings_main_st_System_t_16 = ui_mk_rect(scr, 210, 304, 184, 110, 0x1E1E22, 14, true);
    (void)settings_main_st_System_t_16;
    lv_obj_add_event_cb(settings_main_st_System_t_16, nav_app_cb, LV_EVENT_CLICKED, "set_system");
    lv_obj_t *settings_main_st_System_i_17 = ui_mk_img(scr, 278, 320, &ui_ic_settings, 0xFFFFFF, true);
    (void)settings_main_st_System_i_17;
    lv_obj_t *settings_main_st_System_l_18 = ui_mk_label(scr, 210, 374, 184, 26, "SYSTEM", &ui_font_inter_med_22, 0xFFFFFF, LV_TEXT_ALIGN_CENTER);
    (void)settings_main_st_System_l_18;
}

static lv_obj_t *s_conn_bt_v = NULL;
static lv_obj_t *s_conn_hint = NULL;

static void conn_pair_cb(lv_event_t *e) {
    (void)e;
    ble_manager_set_pairing_mode();
    ui_apps_open("sys_pairing");
}

static void conn_forget_cb(lv_event_t *e) {
    (void)e;
    dm_set_ble_connected(false);
    if (s_conn_bt_v) {
        lv_label_set_text(s_conn_bt_v, "DISCONNECTED");
        lv_obj_set_style_text_color(s_conn_bt_v, lv_color_hex(0xFF453A), LV_PART_MAIN);
    }
    ui_core_refresh_live();
}

static void conn_bt_sw_cb(lv_event_t *e) {
    lv_obj_t *sw = lv_event_get_target(e);
    bool on = lv_obj_has_state(sw, LV_STATE_CHECKED);
    ble_manager_set_enabled(on);
    dm_set_bt_en(on);
    if (!on) dm_set_ble_connected(false);
    if (s_conn_bt_v) {
        if (!on) {
            lv_label_set_text(s_conn_bt_v, "OFF");
            lv_obj_set_style_text_color(s_conn_bt_v, lv_color_hex(0x8E8E93), LV_PART_MAIN);
        } else if (ble_manager_is_connected()) {
            lv_label_set_text(s_conn_bt_v, "CONNECTED");
            lv_obj_set_style_text_color(s_conn_bt_v, lv_color_hex(0x30D158), LV_PART_MAIN);
        } else {
            lv_label_set_text(s_conn_bt_v, "ON");
            lv_obj_set_style_text_color(s_conn_bt_v, lv_color_hex(0xFF4F00), LV_PART_MAIN);
        }
    }
    ui_core_refresh_live();
}

static void conn_wifi_cb(lv_event_t *e) {
    lv_obj_t *sw = lv_event_get_target(e);
    bool on = lv_obj_has_state(sw, LV_STATE_CHECKED);
    if (on) {
        wifi_manager_init();
        if (s_conn_hint) lv_label_set_text(s_conn_hint, "Wi-Fi ON");
    } else {
        wifi_manager_deinit();
        if (s_conn_hint) lv_label_set_text(s_conn_hint, "Update only");
    }
}

static void conn_del_cb(lv_event_t *e) { (void)e; s_conn_bt_v = NULL; s_conn_hint = NULL; }

static void build_app_set_connection(lv_obj_t *scr) {
    bool bt_en = ble_manager_is_enabled();
    bool bt_conn = dm_get_ble_connected();
    bool wifi_on = wifi_manager_is_initialized();
    lv_obj_add_event_cb(scr, conn_del_cb, LV_EVENT_DELETE, NULL);

    lv_obj_t *set_connection_sc_title_0 = ui_mk_label(scr, 24, 16, 300, 38, "Connection", &ui_font_inter_sb_32, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)set_connection_sc_title_0;
    lv_obj_t *set_connection_sc_bt_r_1 = ui_mk_rect(scr, 16, 64, 378, 80, 0x141416, 14, false);
    (void)set_connection_sc_bt_r_1;
    lv_obj_t *set_connection_sc_bt_l_2 = ui_mk_label(scr, 36, 89, 150, 30, "Bluetooth", &ui_font_inter_med_28, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)set_connection_sc_bt_l_2;
    const char *bt_txt = !bt_en ? "OFF" : (bt_conn ? "CONNECTED" : "ON");
    uint32_t bt_col = !bt_en ? 0x8E8E93 : (bt_conn ? 0x30D158 : 0xFF4F00);
    s_conn_bt_v = ui_mk_label(scr, 186, 91, 112, 26, bt_txt, &ui_font_inter_med_22, bt_col, LV_TEXT_ALIGN_RIGHT);
    lv_obj_t *set_connection_sc_bt_sw_3b = ui_mk_switch(scr, 306, 82, 80, 44, bt_en, 0xFF4F00, 0x141416);
    lv_obj_add_event_cb(set_connection_sc_bt_sw_3b, conn_bt_sw_cb, LV_EVENT_VALUE_CHANGED, NULL);
    lv_obj_t *set_connection_sc_pair_4 = ui_mk_btn(scr, 16, 154, 184, 80, "PAIR", 0xFF4F00, 0xFFFFFF, &ui_font_inter_med_28, 14);
    lv_obj_add_event_cb(set_connection_sc_pair_4, conn_pair_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_t *set_connection_sc_forget_5 = ui_mk_btn(scr, 210, 154, 184, 80, "FORGET", 0x1E1E22, 0xFFFFFF, &ui_font_inter_med_28, 14);
    lv_obj_add_event_cb(set_connection_sc_forget_5, conn_forget_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_t *set_connection_sc_wifi_r_6 = ui_mk_rect(scr, 16, 244, 378, 80, 0x141416, 14, false);
    (void)set_connection_sc_wifi_r_6;
    lv_obj_t *set_connection_sc_wifi_l_7 = ui_mk_label(scr, 36, 269, 190, 30, "Wi-Fi", &ui_font_inter_med_28, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)set_connection_sc_wifi_l_7;
    lv_obj_t *set_connection_sc_wifi_sw_8 = ui_mk_switch(scr, 306, 262, 80, 44, wifi_on, 0xFF4F00, 0x141416);
    lv_obj_add_event_cb(set_connection_sc_wifi_sw_8, conn_wifi_cb, LV_EVENT_VALUE_CHANGED, NULL);
    s_conn_hint = ui_mk_label(scr, 16, 344, 378, 26, wifi_on ? "Wi-Fi ON" : "Update only", &ui_font_inter_med_22, 0x8E8E93, LV_TEXT_ALIGN_CENTER);
}

static lv_obj_t *s_disp_chips[4] = {NULL, NULL, NULL, NULL};
static const uint16_t s_disp_timeouts[4] = {10, 15, 30, 60};
static lv_obj_t *s_aod_chips[5] = {NULL, NULL, NULL, NULL, NULL};
static lv_obj_t *s_aod_bri_chips[4] = {NULL, NULL, NULL, NULL};
static const uint8_t s_aod_bri_vals[4] = {15, 25, 35, 45};

static void disp_refresh_chips(void) {
    uint16_t cur = dm_get_screen_timeout();
    for (int i = 0; i < 4; i++) {
        if (!s_disp_chips[i]) continue;
        bool act = (cur == s_disp_timeouts[i]);
        lv_obj_set_style_bg_color(s_disp_chips[i], lv_color_hex(act ? 0xFF4F00 : 0x1E1E22), LV_PART_MAIN);
        lv_obj_t *lbl = lv_obj_get_child(s_disp_chips[i], 0);
        if (lbl) lv_obj_set_style_text_color(lbl, lv_color_hex(act ? 0xFFFFFF : 0x8E8E93), LV_PART_MAIN);
    }
}

static void disp_refresh_aod_chips(void) {
    uint8_t cur = dm_get_aod_mode();
    for (int i = 0; i < 5; i++) {
        if (!s_aod_chips[i]) continue;
        bool act = (cur == (uint8_t)i);
        lv_obj_set_style_bg_color(s_aod_chips[i], lv_color_hex(act ? 0xFF4F00 : 0x1E1E22), LV_PART_MAIN);
        lv_obj_t *lbl = lv_obj_get_child(s_aod_chips[i], 0);
        if (lbl) lv_obj_set_style_text_color(lbl, lv_color_hex(act ? 0xFFFFFF : 0x8E8E93), LV_PART_MAIN);
    }
}

static void disp_refresh_aod_bri_chips(void) {
    uint8_t cur = dm_get_aod_brightness_pct();
    for (int i = 0; i < 4; i++) {
        if (!s_aod_bri_chips[i]) continue;
        bool act = (cur == s_aod_bri_vals[i]);
        lv_obj_set_style_bg_color(s_aod_bri_chips[i], lv_color_hex(act ? 0xFF4F00 : 0x1E1E22), LV_PART_MAIN);
        lv_obj_t *lbl = lv_obj_get_child(s_aod_bri_chips[i], 0);
        if (lbl) lv_obj_set_style_text_color(lbl, lv_color_hex(act ? 0xFFFFFF : 0x8E8E93), LV_PART_MAIN);
    }
}

static void disp_bright_cb(lv_event_t *e) {
    lv_obj_t *sl = lv_event_get_target(e);
    int32_t raw = lv_slider_get_value(sl);
    if (raw < 10) raw = 10;
    if (raw > 100) raw = 100;
    uint8_t pct = (uint8_t)raw;
    if (pct == dm_get_brightness_pct()) return;
    uint8_t hw = dm_bright_pct_to_hw(pct);
    dm_set_brightness_pct(pct);
    pwr_set_active_brightness(hw);
    display_set_brightness(hw);
    ui_core_refresh_live();
}

static void disp_timeout_cb(lv_event_t *e) {
    uint16_t sec = (uint16_t)(uintptr_t)lv_event_get_user_data(e);
    dm_set_screen_timeout(sec);
    pwr_set_screen_timeout_sec(sec);
    disp_refresh_chips();
}

static void disp_rtw_cb(lv_event_t *e) {
    lv_obj_t *sw = lv_event_get_target(e);
    dm_set_raise_to_wake_en(lv_obj_has_state(sw, LV_STATE_CHECKED));
    ui_core_refresh_live();
}

static void disp_dtap_cb(lv_event_t *e) {
    lv_obj_t *sw = lv_event_get_target(e);
    dm_set_double_tap_wake_en(lv_obj_has_state(sw, LV_STATE_CHECKED));
    ui_core_refresh_live();
}

static void disp_aod_cb(lv_event_t *e) {
    uint8_t mode = (uint8_t)(uintptr_t)lv_event_get_user_data(e);
    dm_set_aod_mode(mode);
    disp_refresh_aod_chips();
}

static void disp_aod_bri_cb(lv_event_t *e) {
    uint8_t pct = (uint8_t)(uintptr_t)lv_event_get_user_data(e);
    dm_set_aod_brightness_pct(pct);
    disp_refresh_aod_bri_chips();
}

static void disp_del_cb(lv_event_t *e) {
    (void)e;
    for (int i = 0; i < 4; i++) s_disp_chips[i] = NULL;
    for (int i = 0; i < 5; i++) s_aod_chips[i] = NULL;
    for (int i = 0; i < 4; i++) s_aod_bri_chips[i] = NULL;
}

static void build_app_set_display(lv_obj_t *scr) {
    lv_obj_add_event_cb(scr, disp_del_cb, LV_EVENT_DELETE, NULL);
    lv_obj_t *set_display_sd_title_0 = ui_mk_label(scr, 24, 16, 300, 38, "Display", &ui_font_inter_sb_32, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)set_display_sd_title_0;
    lv_obj_t *set_display_sd_sbtrack_1 = ui_mk_rect(scr, 400, 64, 4, 392, 0x2C2C30, 2, false);
    (void)set_display_sd_sbtrack_1;
    lv_obj_t *set_display_sd_sb_2 = ui_mk_rect(scr, 400, 64, 4, 150, 0xFF4F00, 2, false);
    (void)set_display_sd_sb_2;
    lv_obj_t *set_display_sd_l_br_3 = ui_mk_label(scr, 16, 64, 378, 26, "BRIGHTNESS", &ui_font_inter_sb_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    (void)set_display_sd_l_br_3;
    lv_obj_t *set_display_sd_sl_4 = ui_mk_slider(scr, 26, 120, 358, 12, dm_get_brightness_pct(), 0xFF4F00, 0x141416);
    lv_slider_set_range(set_display_sd_sl_4, 10, 100);
    lv_obj_set_ext_click_area(set_display_sd_sl_4, 24);
    lv_obj_clear_flag(set_display_sd_sl_4, LV_OBJ_FLAG_GESTURE_BUBBLE);
    lv_obj_add_event_cb(set_display_sd_sl_4, disp_bright_cb, LV_EVENT_VALUE_CHANGED, NULL);
    lv_obj_t *set_display_sd_l_to_5 = ui_mk_label(scr, 16, 210, 378, 26, "SCREEN TIMEOUT", &ui_font_inter_sb_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    (void)set_display_sd_l_to_5;
    s_disp_chips[0] = ui_mk_btn(scr, 16, 246, 87, 80, "10S", 0x1E1E22, 0x8E8E93, &ui_font_inter_sb_22, 14);
    lv_obj_add_event_cb(s_disp_chips[0], disp_timeout_cb, LV_EVENT_CLICKED, (void *)(uintptr_t)10);
    s_disp_chips[1] = ui_mk_btn(scr, 113, 246, 87, 80, "15S", 0x1E1E22, 0x8E8E93, &ui_font_inter_sb_22, 14);
    lv_obj_add_event_cb(s_disp_chips[1], disp_timeout_cb, LV_EVENT_CLICKED, (void *)(uintptr_t)15);
    s_disp_chips[2] = ui_mk_btn(scr, 210, 246, 87, 80, "30S", 0xFF4F00, 0xFFFFFF, &ui_font_inter_sb_22, 14);
    lv_obj_add_event_cb(s_disp_chips[2], disp_timeout_cb, LV_EVENT_CLICKED, (void *)(uintptr_t)30);
    s_disp_chips[3] = ui_mk_btn(scr, 307, 246, 87, 80, "60S", 0x1E1E22, 0x8E8E93, &ui_font_inter_sb_22, 14);
    lv_obj_add_event_cb(s_disp_chips[3], disp_timeout_cb, LV_EVENT_CLICKED, (void *)(uintptr_t)60);
    disp_refresh_chips();
    lv_obj_t *set_display_sd_l_rtw_10 = ui_mk_label(scr, 16, 336, 378, 26, "RAISE WAKE", &ui_font_inter_sb_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    (void)set_display_sd_l_rtw_10;
    lv_obj_t *set_display_sd_rtw_r_11 = ui_mk_rect(scr, 16, 372, 378, 80, 0x141416, 14, false);
    (void)set_display_sd_rtw_r_11;
    lv_obj_t *set_display_sd_rtw_sw_12 = ui_mk_switch(scr, 306, 390, 80, 44, dm_get_raise_to_wake_en(), 0xFF4F00, 0xFF4F00);
    lv_obj_add_event_cb(set_display_sd_rtw_sw_12, disp_rtw_cb, LV_EVENT_VALUE_CHANGED, NULL);
    lv_obj_t *set_display_sd_l_dtap_13 = ui_mk_label(scr, 16, 466, 378, 26, "DOUBLE TAP WAKE", &ui_font_inter_sb_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    (void)set_display_sd_l_dtap_13;
    lv_obj_t *set_display_sd_dtap_r_14 = ui_mk_rect(scr, 16, 502, 378, 80, 0x141416, 14, false);
    (void)set_display_sd_dtap_r_14;
    lv_obj_t *set_display_sd_dtap_sw_15 = ui_mk_switch(scr, 306, 520, 80, 44, dm_get_double_tap_wake_en(), 0xFF4F00, 0xFF4F00);
    lv_obj_add_event_cb(set_display_sd_dtap_sw_15, disp_dtap_cb, LV_EVENT_VALUE_CHANGED, NULL);
    lv_obj_t *set_display_sd_l_aod_16 = ui_mk_label(scr, 16, 596, 378, 26, "ALWAYS-ON DISPLAY", &ui_font_inter_sb_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    (void)set_display_sd_l_aod_16;
    static const char *aod_lbls[5] = {"OFF", "1M", "5M", "15M", "FULL"};
    for (int i = 0; i < 5; i++) {
        s_aod_chips[i] = ui_mk_btn(scr, 16 + i * 77, 632, 70, 72, aod_lbls[i], 0x1E1E22, 0x8E8E93, &ui_font_inter_sb_22, 14);
        lv_obj_add_event_cb(s_aod_chips[i], disp_aod_cb, LV_EVENT_CLICKED, (void *)(uintptr_t)i);
    }
    disp_refresh_aod_chips();
    lv_obj_t *set_display_sd_l_aodb_17 = ui_mk_label(scr, 16, 718, 378, 26, "AOD BRIGHTNESS (15-45%)", &ui_font_inter_sb_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    (void)set_display_sd_l_aodb_17;
    static const char *aod_bri_lbls[4] = {"15%", "25%", "35%", "45%"};
    for (int i = 0; i < 4; i++) {
        s_aod_bri_chips[i] = ui_mk_btn(scr, 16 + i * 97, 754, 87, 72, aod_bri_lbls[i], 0x1E1E22, 0x8E8E93, &ui_font_inter_sb_22, 14);
        lv_obj_add_event_cb(s_aod_bri_chips[i], disp_aod_bri_cb, LV_EVENT_CLICKED, (void *)(uintptr_t)s_aod_bri_vals[i]);
    }
    disp_refresh_aod_bri_chips();
    lv_obj_t *set_display_sd_sp_16 = lv_obj_create(scr);
    lv_obj_remove_style_all(set_display_sd_sp_16);
    lv_obj_set_pos(set_display_sd_sp_16, 0, 838);
    lv_obj_set_size(set_display_sd_sp_16, 1, 48);
}

static void wf_pick_cb(lv_event_t *e) {
    uint8_t idx = (uint8_t)(uintptr_t)lv_event_get_user_data(e);
    ui_set_watchface(idx);
    ui_apps_close_to_home();
}

static void build_app_set_display_sc(lv_obj_t *scr) {
    uint8_t cur_wf = ui_get_watchface();
    lv_obj_t *set_display_sc_sd_title_0 = ui_mk_label(scr, 24, 16, 300, 38, "Display", &ui_font_inter_sb_32, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)set_display_sc_sd_title_0;
    lv_obj_t *set_display_sc_sd_sbtrack_1 = ui_mk_rect(scr, 400, 64, 4, 392, 0x2C2C30, 2, false);
    (void)set_display_sc_sd_sbtrack_1;
    lv_obj_t *set_display_sc_sd_sb_2 = ui_mk_rect(scr, 400, 228, 4, 150, 0xFF4F00, 2, false);
    (void)set_display_sc_sd_sb_2;
    lv_obj_t *set_display_sc_sd_l_wf_3 = ui_mk_label(scr, 16, 64, 378, 26, "WATCHFACE", &ui_font_inter_sb_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    (void)set_display_sc_sd_l_wf_3;
    lv_obj_t *set_display_sc_sd_th0_4 = ui_mk_rect(scr, 16, 100, 160, 200, 0x141416, 14, true);
    lv_obj_add_event_cb(set_display_sc_sd_th0_4, wf_pick_cb, LV_EVENT_CLICKED, (void *)(uintptr_t)0);
    lv_obj_t *set_display_sc_sd_th0_i_5 = ui_mk_img(scr, 16, 100, &ui_thumb_wf_duo, 0xFFFFFF, false);
    (void)set_display_sc_sd_th0_i_5;
    lv_obj_t *set_display_sc_sd_th1_6 = ui_mk_rect(scr, 234, 100, 160, 200, 0x141416, 14, true);
    lv_obj_add_event_cb(set_display_sc_sd_th1_6, wf_pick_cb, LV_EVENT_CLICKED, (void *)(uintptr_t)1);
    lv_obj_t *set_display_sc_sd_th1_i_7 = ui_mk_img(scr, 234, 100, &ui_thumb_wf_fill, 0xFFFFFF, false);
    (void)set_display_sc_sd_th1_i_7;
    lv_obj_t *set_display_sc_sd_th0_n_8 = ui_mk_label(scr, 16, 306, 160, 26, "DUO BLOCKS", &ui_font_inter_med_22, cur_wf == 0 ? 0xFFFFFF : 0x8E8E93, LV_TEXT_ALIGN_CENTER);
    (void)set_display_sc_sd_th0_n_8;
    lv_obj_t *set_display_sc_sd_th1_n_9 = ui_mk_label(scr, 234, 306, 160, 26, "FILL LEVEL", &ui_font_inter_med_22, cur_wf == 1 ? 0xFFFFFF : 0x8E8E93, LV_TEXT_ALIGN_CENTER);
    (void)set_display_sc_sd_th1_n_9;
    lv_obj_t *set_display_sc_sd_l_wp_10 = ui_mk_label(scr, 16, 340, 378, 26, "WALLPAPER", &ui_font_inter_sb_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    (void)set_display_sc_sd_l_wp_10;
    lv_obj_t *set_display_sc_sd_wp_r_11 = ui_mk_rect(scr, 16, 376, 378, 80, 0x141416, 14, false);
    (void)set_display_sc_sd_wp_r_11;
    lv_obj_t *set_display_sc_sd_wp_sw_12 = ui_mk_switch(scr, 306, 394, 80, 44, false, 0xFF4F00, 0xFF4F00);
    (void)set_display_sc_sd_wp_sw_12;
}

static lv_obj_t *s_snd_segs[3] = {NULL, NULL, NULL};
static uint8_t s_snd_lvl = 1;

static void snd_refresh_segs(void) {
    for (int i = 0; i < 3; i++) {
        if (!s_snd_segs[i]) continue;
        bool act = (s_snd_lvl == (uint8_t)i);
        lv_obj_set_style_bg_color(s_snd_segs[i], lv_color_hex(act ? 0xFF4F00 : 0x1E1E22), LV_PART_MAIN);
        lv_obj_t *lbl = lv_obj_get_child(s_snd_segs[i], 0);
        if (lbl) lv_obj_set_style_text_color(lbl, lv_color_hex(act ? 0xFFFFFF : 0x8E8E93), LV_PART_MAIN);
    }
}

static void snd_hap_cb(lv_event_t *e) {
    lv_obj_t *sw = lv_event_get_target(e);
    dm_set_vib_en(lv_obj_has_state(sw, LV_STATE_CHECKED));
}

static void snd_seg_cb(lv_event_t *e) {
    s_snd_lvl = (uint8_t)(uintptr_t)lv_event_get_user_data(e);
    dm_set_vib_en(true);
    snd_refresh_segs();
}

static void snd_dnd_cb(lv_event_t *e) {
    lv_obj_t *sw = lv_event_get_target(e);
    dm_set_dnd_en(lv_obj_has_state(sw, LV_STATE_CHECKED));
    ui_core_refresh_live();
}

static void snd_del_cb(lv_event_t *e) {
    (void)e;
    for (int i = 0; i < 3; i++) s_snd_segs[i] = NULL;
}

static void build_app_set_sound(lv_obj_t *scr) {
    lv_obj_add_event_cb(scr, snd_del_cb, LV_EVENT_DELETE, NULL);
    lv_obj_t *set_sound_ss_title_0 = ui_mk_label(scr, 24, 16, 300, 38, "Sound", &ui_font_inter_sb_32, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)set_sound_ss_title_0;
    lv_obj_t *set_sound_ss_vol_r_1 = ui_mk_rect(scr, 16, 64, 378, 80, 0x141416, 14, false);
    (void)set_sound_ss_vol_r_1;
    lv_obj_t *set_sound_ss_vol_l_2 = ui_mk_label(scr, 36, 89, 190, 30, "Volume", &ui_font_inter_med_28, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)set_sound_ss_vol_l_2;
    lv_obj_t *set_sound_ss_sl_3 = ui_mk_slider(scr, 250, 98, 120, 12, 60, 0xFF4F00, 0x141416);
    (void)set_sound_ss_sl_3;
    lv_obj_t *set_sound_ss_hap_r_4 = ui_mk_rect(scr, 16, 154, 378, 80, 0x141416, 14, false);
    (void)set_sound_ss_hap_r_4;
    lv_obj_t *set_sound_ss_hap_l_5 = ui_mk_label(scr, 36, 179, 190, 30, "Haptic", &ui_font_inter_med_28, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)set_sound_ss_hap_l_5;
    lv_obj_t *set_sound_ss_hap_sw_6 = ui_mk_switch(scr, 306, 172, 80, 44, dm_get_vib_en(), 0xFF4F00, 0xFF4F00);
    lv_obj_add_event_cb(set_sound_ss_hap_sw_6, snd_hap_cb, LV_EVENT_VALUE_CHANGED, NULL);
    lv_obj_t *set_sound_ss_icap_7 = ui_mk_label(scr, 16, 244, 378, 26, "INTENSITY", &ui_font_inter_sb_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    (void)set_sound_ss_icap_7;
    s_snd_segs[0] = ui_mk_btn(scr, 16, 274, 119, 80, "LIGHT", 0x1E1E22, 0x8E8E93, &ui_font_inter_sb_22, 14);
    lv_obj_add_event_cb(s_snd_segs[0], snd_seg_cb, LV_EVENT_CLICKED, (void *)(uintptr_t)0);
    s_snd_segs[1] = ui_mk_btn(scr, 145, 274, 119, 80, "MEDIUM", 0xFF4F00, 0xFFFFFF, &ui_font_inter_sb_22, 14);
    lv_obj_add_event_cb(s_snd_segs[1], snd_seg_cb, LV_EVENT_CLICKED, (void *)(uintptr_t)1);
    s_snd_segs[2] = ui_mk_btn(scr, 274, 274, 119, 80, "STRONG", 0x1E1E22, 0x8E8E93, &ui_font_inter_sb_22, 14);
    lv_obj_add_event_cb(s_snd_segs[2], snd_seg_cb, LV_EVENT_CLICKED, (void *)(uintptr_t)2);
    snd_refresh_segs();
    lv_obj_t *set_sound_ss_dnd_r_11 = ui_mk_rect(scr, 16, 364, 378, 80, 0x141416, 14, false);
    (void)set_sound_ss_dnd_r_11;
    lv_obj_t *set_sound_ss_dnd_l_12 = ui_mk_label(scr, 36, 389, 190, 30, "SILENT / DND", &ui_font_inter_med_28, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)set_sound_ss_dnd_l_12;
    lv_obj_t *set_sound_ss_dnd_sw_13 = ui_mk_switch(scr, 306, 382, 80, 44, dm_get_dnd_en(), 0xFF4F00, 0x141416);
    lv_obj_add_event_cb(set_sound_ss_dnd_sw_13, snd_dnd_cb, LV_EVENT_VALUE_CHANGED, NULL);
}

static lv_obj_t *s_hlt_hr_v = NULL;
static lv_obj_t *s_hlt_goal_v = NULL;
static lv_obj_t *s_hlt_segs[3] = {NULL, NULL, NULL};
static const uint16_t s_hlt_vals[3] = {0, 10, 30};

static void hlt_refresh(void) {
    uint16_t iv = dm_get_hr_interval_min();
    if (s_hlt_hr_v) {
        char buf[12];
        if (iv == 0) snprintf(buf, sizeof(buf), "OFF");
        else snprintf(buf, sizeof(buf), "%uM", iv);
        lv_label_set_text(s_hlt_hr_v, buf);
    }
    for (int i = 0; i < 3; i++) {
        if (!s_hlt_segs[i]) continue;
        bool act = (iv == s_hlt_vals[i]);
        lv_obj_set_style_bg_color(s_hlt_segs[i], lv_color_hex(act ? 0xFF4F00 : 0x1E1E22), LV_PART_MAIN);
        lv_obj_t *lbl = lv_obj_get_child(s_hlt_segs[i], 0);
        if (lbl) lv_obj_set_style_text_color(lbl, lv_color_hex(act ? 0xFFFFFF : 0x8E8E93), LV_PART_MAIN);
    }
    if (s_hlt_goal_v) {
        char gbuf[16];
        snprintf(gbuf, sizeof(gbuf), "%lu", (unsigned long)dm_get_steps_goal());
        lv_label_set_text(s_hlt_goal_v, gbuf);
    }
}

static void hlt_iv_cb(lv_event_t *e) {
    uint16_t iv = (uint16_t)(uintptr_t)lv_event_get_user_data(e);
    dm_set_hr_interval_min(iv);
    hlt_refresh();
}

static void hlt_goal_cb(lv_event_t *e) {
    (void)e;
    uint32_t g = dm_get_steps_goal();
    if (g < 8000) g = 8000;
    else if (g < 10000) g = 10000;
    else if (g < 12000) g = 12000;
    else if (g < 15000) g = 15000;
    else g = 5000;
    dm_set_steps_goal(g);
    hlt_refresh();
    ui_core_refresh_live();
}

static void hlt_del_cb(lv_event_t *e) {
    (void)e;
    s_hlt_hr_v = NULL; s_hlt_goal_v = NULL;
    for (int i = 0; i < 3; i++) s_hlt_segs[i] = NULL;
}

static void build_app_set_health(lv_obj_t *scr) {
    lv_obj_add_event_cb(scr, hlt_del_cb, LV_EVENT_DELETE, NULL);
    lv_obj_t *set_health_sh_title_0 = ui_mk_label(scr, 24, 16, 300, 38, "Health", &ui_font_inter_sb_32, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)set_health_sh_title_0;
    lv_obj_t *set_health_sh_hr_r_1 = ui_mk_rect(scr, 16, 64, 378, 80, 0x141416, 14, false);
    (void)set_health_sh_hr_r_1;
    lv_obj_t *set_health_sh_hr_l_2 = ui_mk_label(scr, 36, 89, 190, 30, "HR interval", &ui_font_inter_med_28, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)set_health_sh_hr_l_2;
    s_hlt_hr_v = ui_mk_label(scr, 236, 91, 138, 26, "30M", &ui_font_inter_med_22, 0x8E8E93, LV_TEXT_ALIGN_RIGHT);
    s_hlt_segs[0] = ui_mk_btn(scr, 16, 154, 119, 80, "OFF", 0x1E1E22, 0x8E8E93, &ui_font_inter_sb_22, 14);
    lv_obj_add_event_cb(s_hlt_segs[0], hlt_iv_cb, LV_EVENT_CLICKED, (void *)(uintptr_t)0);
    s_hlt_segs[1] = ui_mk_btn(scr, 145, 154, 119, 80, "10M", 0x1E1E22, 0x8E8E93, &ui_font_inter_sb_22, 14);
    lv_obj_add_event_cb(s_hlt_segs[1], hlt_iv_cb, LV_EVENT_CLICKED, (void *)(uintptr_t)10);
    s_hlt_segs[2] = ui_mk_btn(scr, 274, 154, 119, 80, "30M", 0xFF4F00, 0xFFFFFF, &ui_font_inter_sb_22, 14);
    lv_obj_add_event_cb(s_hlt_segs[2], hlt_iv_cb, LV_EVENT_CLICKED, (void *)(uintptr_t)30);
    lv_obj_t *set_health_sh_goal_r_7 = ui_mk_rect(scr, 16, 244, 378, 80, 0x141416, 14, true);
    lv_obj_add_event_cb(set_health_sh_goal_r_7, hlt_goal_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_t *set_health_sh_goal_l_8 = ui_mk_label(scr, 36, 269, 160, 30, "Step goal", &ui_font_inter_med_28, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)set_health_sh_goal_l_8;
    s_hlt_goal_v = ui_mk_label(scr, 204, 252, 174, 60, "10000", &ui_font_inter_sb_56, 0xFFFFFF, LV_TEXT_ALIGN_RIGHT);
    hlt_refresh();
    lv_obj_t *set_health_sh_prof_r_10 = ui_mk_rect(scr, 16, 334, 378, 80, 0x141416, 14, false);
    (void)set_health_sh_prof_r_10;
    lv_obj_t *set_health_sh_prof_l_11 = ui_mk_label(scr, 36, 359, 190, 30, "Profile", &ui_font_inter_med_28, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)set_health_sh_prof_l_11;
    lv_obj_t *set_health_sh_prof_v_12 = ui_mk_label(scr, 236, 361, 138, 26, "SET IN APP", &ui_font_inter_med_22, 0x8E8E93, LV_TEXT_ALIGN_RIGHT);
    (void)set_health_sh_prof_v_12;
}

static void bat_cap_cb(lv_event_t *e) {
    lv_obj_t *sw = lv_event_get_target(e);
    bool en = lv_obj_has_state(sw, LV_STATE_CHECKED);
    dm_set_charge_limit_80_en(en);
    if (!en) gpio_set_level(GPIO_NUM_42, 0);
}

static void bat_ps_cb(lv_event_t *e) {
    lv_obj_t *sw = lv_event_get_target(e);
    bool en = lv_obj_has_state(sw, LV_STATE_CHECKED);
    dm_set_power_save_en(en);
    pwr_manager_set_mode(en ? PWR_MODE_ECO : PWR_MODE_PERFORMANCE);
}

static void build_app_set_battery(lv_obj_t *scr) {
    uint8_t soc = dm_get_soc_pct();
    uint16_t mv = dm_get_volt_mv();
    bool chg = dm_get_is_charging();
    char bpct[12], bmv[16];
    if (mv > 0 || soc > 0) snprintf(bpct, sizeof(bpct), "%u%%", soc);
    else snprintf(bpct, sizeof(bpct), "--");
    if (mv > 0) snprintf(bmv, sizeof(bmv), "%u mV", mv);
    else snprintf(bmv, sizeof(bmv), "-- mV");

    lv_obj_t *set_battery_sb_title_0 = ui_mk_label(scr, 24, 16, 300, 38, "Battery", &ui_font_inter_sb_32, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)set_battery_sb_title_0;
    lv_obj_t *set_battery_sb_pct_1 = ui_mk_label(scr, 16, 100, 378, 60, bpct, &ui_font_inter_sb_56, 0xFFFFFF, LV_TEXT_ALIGN_CENTER);
    (void)set_battery_sb_pct_1;
    lv_obj_t *set_battery_sb_st_2 = ui_mk_label(scr, 16, 176, 378, 26, chg ? "CHARGING" : "DISCHARGING", &ui_font_inter_sb_22, chg ? 0x30D158 : 0x8E8E93, LV_TEXT_ALIGN_CENTER);
    (void)set_battery_sb_st_2;
    lv_obj_t *set_battery_sb_mv_3 = ui_mk_label(scr, 16, 208, 378, 26, bmv, &ui_font_inter_med_22, 0x8E8E93, LV_TEXT_ALIGN_CENTER);
    (void)set_battery_sb_mv_3;
    lv_obj_t *set_battery_sb_cap_r_4 = ui_mk_rect(scr, 16, 254, 378, 80, 0x141416, 14, false);
    (void)set_battery_sb_cap_r_4;
    lv_obj_t *set_battery_sb_cap_l_5 = ui_mk_label(scr, 36, 279, 190, 30, "Cap 80%", &ui_font_inter_med_28, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)set_battery_sb_cap_l_5;
    lv_obj_t *set_battery_sb_cap_sw_6 = ui_mk_switch(scr, 306, 272, 80, 44, dm_get_charge_limit_80_en(), 0xFF4F00, 0xFF4F00);
    lv_obj_add_event_cb(set_battery_sb_cap_sw_6, bat_cap_cb, LV_EVENT_VALUE_CHANGED, NULL);
    lv_obj_t *set_battery_sb_ps_r_7 = ui_mk_rect(scr, 16, 344, 378, 80, 0x141416, 14, false);
    (void)set_battery_sb_ps_r_7;
    lv_obj_t *set_battery_sb_ps_l_8 = ui_mk_label(scr, 36, 369, 190, 30, "Power save", &ui_font_inter_med_28, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)set_battery_sb_ps_l_8;
    lv_obj_t *set_battery_sb_ps_sw_9 = ui_mk_switch(scr, 306, 362, 80, 44, dm_get_power_save_en(), 0xFF4F00, 0x141416);
    lv_obj_add_event_cb(set_battery_sb_ps_sw_9, bat_ps_cb, LV_EVENT_VALUE_CHANGED, NULL);
}

static void sys_reboot_cb(lv_event_t *e) {
    (void)e;
    dm_flush_nvs();
    esp_restart();
}

static void sys_reset_cb(lv_event_t *e) {
    (void)e;
    nvs_flash_erase();
    esp_restart();
}

static void sys_dev_mode_cb(lv_event_t *e) {
    lv_obj_t *sw = lv_event_get_target(e);
    bool en = lv_obj_has_state(sw, LV_STATE_CHECKED);
    dm_set_dev_mode_en(en);
    pwr_set_light_sleep_allowed(!en);
}

static void build_app_set_system(lv_obj_t *scr) {
    lv_obj_t *set_system_sy_ABOUT_r_0 = ui_mk_rect(scr, 16, 42, 378, 80, 0x141416, 14, true);
    lv_obj_add_event_cb(set_system_sy_ABOUT_r_0, nav_app_cb, LV_EVENT_CLICKED, "set_about");
    lv_obj_t *set_system_sy_ABOUT_l_1 = ui_mk_label(scr, 36, 67, 300, 30, "ABOUT", &ui_font_inter_med_28, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)set_system_sy_ABOUT_l_1;
    lv_obj_t *set_system_sy_UPDATE_r_2 = ui_mk_rect(scr, 16, 132, 378, 80, 0x141416, 14, true);
    lv_obj_add_event_cb(set_system_sy_UPDATE_r_2, nav_app_cb, LV_EVENT_CLICKED, "sys_ota");
    lv_obj_t *set_system_sy_UPDATE_l_3 = ui_mk_label(scr, 36, 157, 300, 30, "UPDATE", &ui_font_inter_med_28, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)set_system_sy_UPDATE_l_3;
    lv_obj_t *set_system_sy_REBOOT_r_4 = ui_mk_rect(scr, 16, 222, 378, 80, 0x141416, 14, true);
    lv_obj_add_event_cb(set_system_sy_REBOOT_r_4, sys_reboot_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_t *set_system_sy_REBOOT_l_5 = ui_mk_label(scr, 36, 247, 300, 30, "REBOOT", &ui_font_inter_med_28, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)set_system_sy_REBOOT_l_5;
    lv_obj_t *set_system_sy_POWER_OFF_r_6 = ui_mk_rect(scr, 16, 312, 378, 80, 0x141416, 14, true);
    lv_obj_add_event_cb(set_system_sy_POWER_OFF_r_6, nav_app_cb, LV_EVENT_CLICKED, "sys_confirm");
    lv_obj_t *set_system_sy_POWER_OFF_l_7 = ui_mk_label(scr, 36, 337, 300, 30, "POWER OFF", &ui_font_inter_med_28, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)set_system_sy_POWER_OFF_l_7;
    lv_obj_t *set_system_sy_RESET_r_8 = ui_mk_rect(scr, 16, 402, 378, 80, 0x141416, 14, true);
    lv_obj_add_event_cb(set_system_sy_RESET_r_8, sys_reset_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_t *set_system_sy_RESET_l_9 = ui_mk_label(scr, 36, 427, 300, 30, "RESET", &ui_font_inter_med_28, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)set_system_sy_RESET_l_9;
    lv_obj_t *set_system_sy_DEV_r_10 = ui_mk_rect(scr, 16, 492, 378, 80, 0x141416, 14, false);
    (void)set_system_sy_DEV_r_10;
    lv_obj_t *set_system_sy_DEV_l_11 = ui_mk_label(scr, 36, 517, 250, 30, "DEV MODE (NO LS)", &ui_font_inter_med_28, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)set_system_sy_DEV_l_11;
    lv_obj_t *set_system_sy_DEV_sw_12 = ui_mk_switch(scr, 306, 510, 80, 44, dm_get_dev_mode_en(), 0xFF4F00, 0xFF4F00);
    lv_obj_add_event_cb(set_system_sy_DEV_sw_12, sys_dev_mode_cb, LV_EVENT_VALUE_CHANGED, NULL);
    lv_obj_t *set_system_sy_sp_13 = lv_obj_create(scr);
    lv_obj_remove_style_all(set_system_sy_sp_13);
    lv_obj_set_pos(set_system_sy_sp_13, 0, 582);
    lv_obj_set_size(set_system_sy_sp_13, 1, 48);
}

static void build_app_set_about(lv_obj_t *scr) {
    const esp_app_desc_t *desc = esp_app_get_description();
    uint32_t psram_mb = (uint32_t)(heap_caps_get_total_size(MALLOC_CAP_SPIRAM) / (1024 * 1024));
    uint32_t free_kb = (uint32_t)(heap_caps_get_free_size(MALLOC_CAP_INTERNAL) / 1024);
    uint8_t mac[6] = {0};
    esp_read_mac(mac, ESP_MAC_BT);
    char bmac[24], bpsram[16], bram[16];
    snprintf(bmac, sizeof(bmac), "%02X:%02X:%02X:%02X", mac[2], mac[3], mac[4], mac[5]);
    snprintf(bpsram, sizeof(bpsram), "%lu MB", (unsigned long)psram_mb);
    snprintf(bram, sizeof(bram), "%lu KB", (unsigned long)free_kb);

    lv_obj_t *set_about_ab_title_0 = ui_mk_label(scr, 24, 16, 300, 38, "About", &ui_font_inter_sb_32, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)set_about_ab_title_0;
    lv_obj_t *set_about_ab_card_1 = ui_mk_rect(scr, 16, 64, 378, 260, 0x141416, 14, false);
    (void)set_about_ab_card_1;
    lv_obj_t *set_about_ab_k0_2 = ui_mk_label(scr, 36, 92, 160, 26, "MCU", &ui_font_inter_med_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    (void)set_about_ab_k0_2;
    lv_obj_t *set_about_ab_v0_3 = ui_mk_label(scr, 200, 92, 174, 26, "ESP32-S3", &ui_font_inter_med_22, 0xFFFFFF, LV_TEXT_ALIGN_RIGHT);
    (void)set_about_ab_v0_3;
    lv_obj_t *set_about_ab_k1_4 = ui_mk_label(scr, 36, 136, 160, 26, "BT MAC", &ui_font_inter_med_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    (void)set_about_ab_k1_4;
    lv_obj_t *set_about_ab_v1_5 = ui_mk_label(scr, 200, 136, 174, 26, bmac, &ui_font_inter_med_22, 0xFFFFFF, LV_TEXT_ALIGN_RIGHT);
    (void)set_about_ab_v1_5;
    lv_obj_t *set_about_ab_k2_6 = ui_mk_label(scr, 36, 180, 160, 26, "PSRAM", &ui_font_inter_med_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    (void)set_about_ab_k2_6;
    lv_obj_t *set_about_ab_v2_7 = ui_mk_label(scr, 200, 180, 174, 26, bpsram, &ui_font_inter_med_22, 0xFFFFFF, LV_TEXT_ALIGN_RIGHT);
    (void)set_about_ab_v2_7;
    lv_obj_t *set_about_ab_k3_8 = ui_mk_label(scr, 36, 224, 160, 26, "FW", &ui_font_inter_med_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    (void)set_about_ab_k3_8;
    lv_obj_t *set_about_ab_v3_9 = ui_mk_label(scr, 200, 224, 174, 26, desc ? desc->version : "--", &ui_font_inter_med_22, 0xFFFFFF, LV_TEXT_ALIGN_RIGHT);
    (void)set_about_ab_v3_9;
    lv_obj_t *set_about_ab_k4_10 = ui_mk_label(scr, 36, 268, 160, 26, "FREE RAM", &ui_font_inter_med_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    (void)set_about_ab_k4_10;
    lv_obj_t *set_about_ab_v4_11 = ui_mk_label(scr, 200, 268, 174, 26, bram, &ui_font_inter_med_22, 0xFFFFFF, LV_TEXT_ALIGN_RIGHT);
    (void)set_about_ab_v4_11;
}

static void build_app_sys_confirm(lv_obj_t *scr) {
    lv_obj_t *sys_confirm_cf_dim_0 = ui_mk_rect(scr, 0, 0, 410, 502, 0x000000, 0, false);
    (void)sys_confirm_cf_dim_0;
    lv_obj_t *sys_confirm_cf_card_1 = ui_mk_rect(scr, 16, 140, 378, 220, 0x1E1E22, 14, false);
    (void)sys_confirm_cf_card_1;
    lv_obj_t *sys_confirm_cf_title_2 = ui_mk_label(scr, 36, 180, 338, 38, "POWER OFF?", &ui_font_inter_sb_32, 0xFFFFFF, LV_TEXT_ALIGN_CENTER);
    (void)sys_confirm_cf_title_2;
    lv_obj_t *sys_confirm_cf_body_3 = ui_mk_label(scr, 36, 226, 338, 26, "Confirm action", &ui_font_inter_med_22, 0x8E8E93, LV_TEXT_ALIGN_CENTER);
    (void)sys_confirm_cf_body_3;
    lv_obj_t *sys_confirm_cf_yes_4 = ui_mk_btn(scr, 36, 270, 160, 80, "CONFIRM", 0xFF453A, 0xFFFFFF, &ui_font_inter_med_28, 14);
    (void)sys_confirm_cf_yes_4;
    lv_obj_add_event_cb(sys_confirm_cf_yes_4, power_off_confirm_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_t *sys_confirm_cf_no_5 = ui_mk_btn(scr, 214, 270, 160, 80, "CANCEL", 0x141416, 0xFFFFFF, &ui_font_inter_med_28, 14);
    (void)sys_confirm_cf_no_5;
    lv_obj_add_event_cb(sys_confirm_cf_no_5, back_home_cb, LV_EVENT_CLICKED, NULL);
}

static lv_timer_t *s_pair_t = NULL;

static void pair_tick_cb(lv_timer_t *t) {
    (void)t;
    if (ble_manager_is_connected()) {
        dm_set_ble_connected(true);
        ui_core_refresh_live();
        ui_apps_open("set_connection");
    }
}

static void pair_del_cb(lv_event_t *e) {
    (void)e;
    if (s_pair_t) { lv_timer_del(s_pair_t); s_pair_t = NULL; }
}

static void build_app_sys_pairing(lv_obj_t *scr) {
    uint8_t mac[6] = {0};
    esp_read_mac(mac, ESP_MAC_BT);
    char bcode[16];
    snprintf(bcode, sizeof(bcode), "%02X%02X%02X", mac[3], mac[4], mac[5]);
    lv_obj_add_event_cb(scr, pair_del_cb, LV_EVENT_DELETE, NULL);

    lv_obj_t *sys_pairing_pa_icon_0 = ui_mk_img(scr, 181, 60, &ui_ic_bt, 0xFFFFFF, true);
    (void)sys_pairing_pa_icon_0;
    lv_obj_t *sys_pairing_pa_name_1 = ui_mk_label(scr, 16, 130, 378, 38, "WatchForge-S3", &ui_font_inter_sb_32, 0xFFFFFF, LV_TEXT_ALIGN_CENTER);
    (void)sys_pairing_pa_name_1;
    lv_obj_t *sys_pairing_pa_code_2 = ui_mk_label(scr, 16, 180, 378, 62, bcode, &ui_font_doto_56, 0xFFFFFF, LV_TEXT_ALIGN_CENTER);
    (void)sys_pairing_pa_code_2;
    lv_obj_t *sys_pairing_pa_h1_3 = ui_mk_label(scr, 16, 262, 378, 30, "Open the", &ui_font_inter_med_28, 0x8E8E93, LV_TEXT_ALIGN_CENTER);
    (void)sys_pairing_pa_h1_3;
    lv_obj_t *sys_pairing_pa_h2_4 = ui_mk_label(scr, 16, 294, 378, 30, "companion app", &ui_font_inter_med_28, 0x8E8E93, LV_TEXT_ALIGN_CENTER);
    (void)sys_pairing_pa_h2_4;
    lv_obj_t *sys_pairing_pa_cancel_5 = ui_mk_btn(scr, 16, 380, 378, 80, "CANCEL", 0x1E1E22, 0xFFFFFF, &ui_font_inter_med_28, 14);
    lv_obj_add_event_cb(sys_pairing_pa_cancel_5, nav_app_cb, LV_EVENT_CLICKED, (void *)"set_connection");
    if (!s_pair_t) s_pair_t = lv_timer_create(pair_tick_cb, 500, NULL);
}

static void build_app_sys_ota(lv_obj_t *scr) {
    const esp_app_desc_t *desc = esp_app_get_description();
    bool wifi_ok = wifi_manager_is_initialized();
    lv_obj_t *sys_ota_ot_title_0 = ui_mk_label(scr, 24, 16, 300, 38, "Update", &ui_font_inter_sb_32, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    (void)sys_ota_ot_title_0;
    lv_obj_t *sys_ota_ot_ver_1 = ui_mk_label(scr, 16, 64, 378, 26, desc ? desc->version : "--", &ui_font_inter_med_22, 0x8E8E93, LV_TEXT_ALIGN_CENTER);
    (void)sys_ota_ot_ver_1;
    lv_obj_t *sys_ota_ot_bar_2 = ui_mk_bar(scr, 36, 140, 338, 16, 0, 0x141416, 0xFF4F00, 8);
    (void)sys_ota_ot_bar_2;
    lv_obj_t *sys_ota_ot_pct_3 = ui_mk_label(scr, 16, 170, 378, 60, "0%", &ui_font_inter_sb_56, 0xFFFFFF, LV_TEXT_ALIGN_CENTER);
    (void)sys_ota_ot_pct_3;
    lv_obj_t *sys_ota_ot_st_4 = ui_mk_label(scr, 16, 240, 378, 26, wifi_ok ? "Wi-Fi ready" : "Enable Wi-Fi first", &ui_font_inter_med_22, 0x8E8E93, LV_TEXT_ALIGN_CENTER);
    (void)sys_ota_ot_st_4;
    lv_obj_t *sys_ota_ot_cancel_5 = ui_mk_btn(scr, 16, 380, 378, 80, "CANCEL", 0x1E1E22, 0xFFFFFF, &ui_font_inter_med_28, 14);
    lv_obj_add_event_cb(sys_ota_ot_cancel_5, nav_app_cb, LV_EVENT_CLICKED, (void *)"set_system");
}

void ui_apps_open(const char *app_id) {
    ui_apps_open_internal(app_id, LV_SCR_LOAD_ANIM_MOVE_LEFT, true);
}

static void ui_apps_open_internal(const char *app_id, lv_scr_load_anim_t anim, bool push_prev) {
    if (!app_id) return;
    if (push_prev && s_app_scr != NULL && lv_scr_act() == s_app_scr &&
        s_cur_app_id != NULL && strcmp(s_cur_app_id, app_id) != 0 &&
        !is_transient_app(s_cur_app_id)) {
        if (s_nav_depth < UI_NAV_STACK_MAX) {
            s_nav_stack[s_nav_depth++] = s_cur_app_id;
        } else {
            memmove(&s_nav_stack[0], &s_nav_stack[1], sizeof(s_nav_stack[0]) * (UI_NAV_STACK_MAX - 1));
            s_nav_stack[UI_NAV_STACK_MAX - 1] = s_cur_app_id;
        }
    }
    lv_obj_t *scr = lv_obj_create(NULL);
    lv_obj_set_style_bg_color(scr, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(scr, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_add_flag(scr, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_scroll_dir(scr, LV_DIR_VER);
    lv_obj_set_scrollbar_mode(scr, LV_SCROLLBAR_MODE_AUTO);

    if (strcmp(app_id, "notif_detail") == 0) build_app_notif_detail(scr);
    else if (strcmp(app_id, "notif_empty") == 0) build_app_notif_empty(scr);
    else if (strcmp(app_id, "notif_reply") == 0) ui_reply_build_presets(scr);
    else if (strcmp(app_id, "notif_reply_kb") == 0) ui_reply_build_keyboard(scr);
    else if (strcmp(app_id, "activity_main") == 0) build_app_activity_main(scr);
    else if (strcmp(app_id, "activity_empty") == 0) build_app_activity_empty(scr);
    else if (strcmp(app_id, "health_hr_idle") == 0) build_app_health_hr_idle(scr);
    else if (strcmp(app_id, "health_hr_measuring") == 0) build_app_health_hr_measuring(scr);
    else if (strcmp(app_id, "health_hr_result") == 0) build_app_health_hr_result(scr);
    else if (strcmp(app_id, "health_hr_error") == 0) build_app_health_hr_error(scr);
    else if (strcmp(app_id, "health_spo2_idle") == 0) build_app_health_spo2_idle(scr);
    else if (strcmp(app_id, "health_spo2_measuring") == 0) build_app_health_spo2_measuring(scr);
    else if (strcmp(app_id, "health_spo2_result") == 0) build_app_health_spo2_result(scr);
    else if (strcmp(app_id, "health_spo2_error") == 0) build_app_health_spo2_error(scr);
    else if (strcmp(app_id, "clock_alarm") == 0) build_app_clock_alarm(scr);
    else if (strcmp(app_id, "clock_alarm_edit") == 0) build_app_clock_alarm_edit(scr);
    else if (strcmp(app_id, "clock_timer_idle") == 0) build_app_clock_timer_idle(scr);
    else if (strcmp(app_id, "clock_timer_run") == 0) build_app_clock_timer_run(scr);
    else if (strcmp(app_id, "clock_timer_done") == 0) build_app_clock_timer_done(scr);
    else if (strcmp(app_id, "clock_stopwatch") == 0) build_app_clock_stopwatch(scr);
    else if (strcmp(app_id, "calc_basic") == 0) build_app_calc_basic(scr);
    else if (strcmp(app_id, "calc_tools") == 0) build_app_calc_tools(scr);
    else if (strcmp(app_id, "memo_idle") == 0) build_app_memo_idle(scr);
    else if (strcmp(app_id, "memo_recording") == 0) build_app_memo_recording(scr);
    else if (strcmp(app_id, "memo_play") == 0) build_app_memo_play(scr);
    else if (strcmp(app_id, "music_player") == 0) build_app_music_player(scr);
    else if (strcmp(app_id, "music_library") == 0) ui_music_build_library(scr);
    else if (strcmp(app_id, "music_search_kb") == 0) ui_music_build_search_kb(scr);
    else if (strcmp(app_id, "music_nothing") == 0) build_app_music_nothing(scr);
    else if (strcmp(app_id, "find_phone_idle") == 0) build_app_find_phone_idle(scr);
    else if (strcmp(app_id, "find_phone_ringing") == 0) build_app_find_phone_ringing(scr);
    else if (strcmp(app_id, "find_phone_off") == 0) build_app_find_phone_off(scr);
    else if (strcmp(app_id, "flashlight_on") == 0) build_app_flashlight_on(scr);
    else if (strcmp(app_id, "camera_remote") == 0) ui_camera_build_app(scr);
    else if (strcmp(app_id, "settings_main") == 0) build_app_settings_main(scr);
    else if (strcmp(app_id, "set_connection") == 0) build_app_set_connection(scr);
    else if (strcmp(app_id, "set_display") == 0) build_app_set_display(scr);
    else if (strcmp(app_id, "set_display_sc") == 0) build_app_set_display_sc(scr);
    else if (strcmp(app_id, "set_sound") == 0) build_app_set_sound(scr);
    else if (strcmp(app_id, "set_health") == 0) build_app_set_health(scr);
    else if (strcmp(app_id, "set_battery") == 0) build_app_set_battery(scr);
    else if (strcmp(app_id, "set_system") == 0) build_app_set_system(scr);
    else if (strcmp(app_id, "set_about") == 0) build_app_set_about(scr);
    else if (strcmp(app_id, "sys_confirm") == 0) build_app_sys_confirm(scr);
    else if (strcmp(app_id, "sys_pairing") == 0) build_app_sys_pairing(scr);
    else if (strcmp(app_id, "sys_ota") == 0) build_app_sys_ota(scr);
    else build_app_settings_main(scr);

    bool del_prev = (s_app_scr != NULL && lv_scr_act() == s_app_scr);
    s_app_scr = scr;
    s_cur_app_id = app_id;
    lv_scr_load_anim(scr, anim, (anim == LV_SCR_LOAD_ANIM_NONE) ? 0 : 160, 0, del_prev);
    ui_gesture_sync();
}

bool ui_apps_is_open(void) {
    return (s_app_scr != NULL);
}

void ui_apps_go_back(void) {
    if (s_nav_depth > 0) {
        const char *prev = s_nav_stack[--s_nav_depth];
        ui_apps_open_internal(prev, LV_SCR_LOAD_ANIM_MOVE_RIGHT, false);
    } else {
        s_cur_app_id = NULL;
        s_app_scr = NULL;
        ui_return_main_keep_tile();
        ui_gesture_sync();
    }
}

void ui_apps_close_to_home(void) {
    s_nav_depth = 0;
    s_cur_app_id = NULL;
    ui_return_home_screen();
    s_app_scr = NULL;
    ui_gesture_sync();
}
