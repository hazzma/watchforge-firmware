#include "ui_call.h"
#include "ui_helpers.h"
#include "ui_integration.h"
#include "ble_manager.h"
#include "pwr_manager.h"
#include <string.h>

static lv_obj_t *s_call_overlay = NULL;
static lv_obj_t *s_source_pill  = NULL;
static lv_obj_t *s_source_lbl   = NULL;
static lv_obj_t *s_sub_lbl      = NULL;
static lv_obj_t *s_caller_lbl   = NULL;
static lv_obj_t *s_btn_decline  = NULL;
static lv_obj_t *s_btn_answer   = NULL;
static lv_timer_t *s_dismiss_timer = NULL;

extern void main_call_stop_vibration(void);

static void call_cleanup_timer(void) {
    if (s_dismiss_timer) {
        lv_timer_del(s_dismiss_timer);
        s_dismiss_timer = NULL;
    }
}

static void call_dismiss_timer_cb(lv_timer_t *t) {
    (void)t;
    s_dismiss_timer = NULL;
    ui_call_hide();
}

static void call_decline_cb(lv_event_t *e) {
    (void)e;
    main_call_stop_vibration();
    ble_manager_send_cmd("CALL_DECLINE");
    ui_call_hide();
}

static void call_answer_cb(lv_event_t *e) {
    (void)e;
    main_call_stop_vibration();
    ble_manager_send_cmd("CALL_ANSWER");

    if (s_btn_decline) lv_obj_add_flag(s_btn_decline, LV_OBJ_FLAG_HIDDEN);
    if (s_btn_answer)  lv_obj_add_flag(s_btn_answer, LV_OBJ_FLAG_HIDDEN);
    if (s_sub_lbl) {
        lv_label_set_text(s_sub_lbl, "Answered on Phone");
        lv_obj_set_style_text_color(s_sub_lbl, lv_color_hex(0x30D158), LV_PART_MAIN);
    }
    call_cleanup_timer();
    s_dismiss_timer = lv_timer_create(call_dismiss_timer_cb, 1300, NULL);
    if (s_dismiss_timer) lv_timer_set_repeat_count(s_dismiss_timer, 1);
}

static void call_overlay_del_cb(lv_event_t *e) {
    (void)e;
    call_cleanup_timer();
    s_call_overlay = NULL;
    s_source_pill  = NULL;
    s_source_lbl   = NULL;
    s_sub_lbl      = NULL;
    s_caller_lbl   = NULL;
    s_btn_decline  = NULL;
    s_btn_answer   = NULL;
    pwr_keep_awake_set(PWR_KA_CALL, false);
}

void ui_call_show(const char *app_source, const char *caller_name) {
    const char *app = (app_source && app_source[0]) ? app_source : "Phone";
    const char *caller = (caller_name && caller_name[0]) ? caller_name : "Unknown";
    bool is_wa = (strstr(app, "WhatsApp") != NULL || strstr(app, "WA ") != NULL);

    call_cleanup_timer();
    pwr_keep_awake_set(PWR_KA_CALL, true);

    if (!s_call_overlay) {
        s_call_overlay = lv_obj_create(lv_layer_top());
        lv_obj_remove_style_all(s_call_overlay);
        lv_obj_set_pos(s_call_overlay, 0, 0);
        lv_obj_set_size(s_call_overlay, 410, 502);
        lv_obj_set_style_bg_color(s_call_overlay, lv_color_hex(0x080A0E), LV_PART_MAIN);
        lv_obj_set_style_bg_opa(s_call_overlay, LV_OPA_COVER, LV_PART_MAIN);
        lv_obj_clear_flag(s_call_overlay, LV_OBJ_FLAG_SCROLLABLE);
        lv_obj_add_flag(s_call_overlay, LV_OBJ_FLAG_CLICKABLE);
        lv_obj_add_event_cb(s_call_overlay, call_overlay_del_cb, LV_EVENT_DELETE, NULL);

        s_source_pill = ui_mk_rect(s_call_overlay, 105, 56, 200, 40, is_wa ? 0x0F3A22 : 0x0D253F, 20, false);
        s_source_lbl = ui_mk_label(s_source_pill, 8, 8, 184, 24, app, &ui_font_inter_sb_22,
                                   is_wa ? 0x30D158 : 0x0A84FF, LV_TEXT_ALIGN_CENTER);

        s_sub_lbl = ui_mk_label(s_call_overlay, 24, 122, 362, 28, "Incoming Call",
                                &ui_font_inter_med_22, 0x8E8E93, LV_TEXT_ALIGN_CENTER);

        s_caller_lbl = ui_mk_label(s_call_overlay, 24, 174, 362, 84, caller,
                                   &ui_font_inter_sb_32, 0xFFFFFF, LV_TEXT_ALIGN_CENTER);
        lv_label_set_long_mode(s_caller_lbl, LV_LABEL_LONG_DOT);

        s_btn_decline = ui_mk_btn(s_call_overlay, 34, 336, 158, 78, "Decline",
                                  0xFF453A, 0xFFFFFF, &ui_font_inter_sb_22, 39);
        lv_obj_set_style_bg_color(s_btn_decline, lv_color_hex(0xCC2E26), LV_PART_MAIN | LV_STATE_PRESSED);
        lv_obj_add_event_cb(s_btn_decline, call_decline_cb, LV_EVENT_CLICKED, NULL);

        s_btn_answer = ui_mk_btn(s_call_overlay, 218, 336, 158, 78, "Answer",
                                 0x30D158, 0xFFFFFF, &ui_font_inter_sb_22, 39);
        lv_obj_set_style_bg_color(s_btn_answer, lv_color_hex(0x229E42), LV_PART_MAIN | LV_STATE_PRESSED);
        lv_obj_add_event_cb(s_btn_answer, call_answer_cb, LV_EVENT_CLICKED, NULL);
    } else {
        if (s_source_pill && s_source_lbl) {
            lv_obj_set_style_bg_color(s_source_pill, lv_color_hex(is_wa ? 0x0F3A22 : 0x0D253F), LV_PART_MAIN);
            lv_label_set_text(s_source_lbl, app);
            lv_obj_set_style_text_color(s_source_lbl, lv_color_hex(is_wa ? 0x30D158 : 0x0A84FF), LV_PART_MAIN);
        }
        if (s_sub_lbl) {
            lv_label_set_text(s_sub_lbl, "Incoming Call");
            lv_obj_set_style_text_color(s_sub_lbl, lv_color_hex(0x8E8E93), LV_PART_MAIN);
        }
        if (s_caller_lbl) lv_label_set_text(s_caller_lbl, caller);
        if (s_btn_decline) lv_obj_clear_flag(s_btn_decline, LV_OBJ_FLAG_HIDDEN);
        if (s_btn_answer)  lv_obj_clear_flag(s_btn_answer, LV_OBJ_FLAG_HIDDEN);
    }
}

void ui_call_hide(void) {
    call_cleanup_timer();
    main_call_stop_vibration();
    pwr_keep_awake_set(PWR_KA_CALL, false);
    if (s_call_overlay) {
        lv_obj_del(s_call_overlay);
        s_call_overlay = NULL;
    }
}

bool ui_call_is_active(void) {
    return (s_call_overlay != NULL);
}
