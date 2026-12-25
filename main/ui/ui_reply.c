#include "ui_reply.h"
#include "ui_helpers.h"
#include "ui_apps.h"
#include "ble_manager.h"
#include "data_model.h"
#include <stdio.h>
#include <string.h>

static uint32_t s_reply_notif_id = 0;
static char s_reply_sender[32] = "Contact";

static lv_obj_t *s_status_lbl = NULL;
static lv_obj_t *s_ta = NULL;
static lv_timer_t *s_done_timer = NULL;

static void stop_done_timer(void) {
    if (s_done_timer) {
        lv_timer_del(s_done_timer);
        s_done_timer = NULL;
    }
}

static void reply_del_cb(lv_event_t *e) {
    (void)e;
    s_status_lbl = NULL;
    s_ta = NULL;
    stop_done_timer();
}

static void done_timer_cb(lv_timer_t *t) {
    (void)t;
    stop_done_timer();
    ui_apps_close_to_home();
}

static void send_reply_text(const char *raw_text) {
    if (!raw_text || !raw_text[0] || s_reply_notif_id == 0) return;

    char clean[84];
    size_t j = 0;
    for (size_t i = 0; raw_text[i] != '\0' && j < sizeof(clean) - 1; i++) {
        char c = raw_text[i];
        if (c == '|' || c == '\n' || c == '\r') c = ' ';
        if ((unsigned char)c >= 0x20 && (unsigned char)c <= 0x7E) {
            clean[j++] = c;
        }
    }
    clean[j] = '\0';
    if (j == 0) return;

    char cmd[128];
    snprintf(cmd, sizeof(cmd), "REPLY|%lu|%s", (unsigned long)s_reply_notif_id, clean);

    if (s_status_lbl) {
        lv_label_set_text(s_status_lbl, dm_get_ble_connected() ? "Sending..." : "No BLE");
        lv_obj_set_style_text_color(s_status_lbl,
            lv_color_hex(dm_get_ble_connected() ? 0xFF9F0A : 0xFF453A), LV_PART_MAIN);
        lv_obj_clear_flag(s_status_lbl, LV_OBJ_FLAG_HIDDEN);
    }
    ble_manager_send_cmd(cmd);
}

static void preset_click_cb(lv_event_t *e) {
    const char *txt = (const char *)lv_event_get_user_data(e);
    if (txt) send_reply_text(txt);
}

static void open_kb_cb(lv_event_t *e) {
    (void)e;
    ui_apps_open("notif_reply_kb");
}

static void kb_send_cb(lv_event_t *e) {
    (void)e;
    if (s_ta) {
        send_reply_text(lv_textarea_get_text(s_ta));
    }
}

void ui_reply_open(uint32_t notif_id, const char *sender_title) {
    s_reply_notif_id = notif_id;
    snprintf(s_reply_sender, sizeof(s_reply_sender), "%s",
             (sender_title && sender_title[0]) ? sender_title : "Contact");
    ui_apps_open("notif_reply");
}

void ui_reply_on_ble_result(uint32_t notif_id, bool ok) {
    if (notif_id != s_reply_notif_id || !s_status_lbl) return;
    lv_label_set_text(s_status_lbl, ok ? "Sent" : "Expired");
    lv_obj_set_style_text_color(s_status_lbl, lv_color_hex(ok ? 0x30D158 : 0xFF453A), LV_PART_MAIN);
    lv_obj_clear_flag(s_status_lbl, LV_OBJ_FLAG_HIDDEN);
    if (ok) {
        stop_done_timer();
        s_done_timer = lv_timer_create(done_timer_cb, 1200, NULL);
    }
}

void ui_reply_build_presets(lv_obj_t *scr) {
    lv_obj_add_event_cb(scr, reply_del_cb, LV_EVENT_DELETE, NULL);

    char hdr[48];
    snprintf(hdr, sizeof(hdr), "Reply: %s", s_reply_sender);
    lv_obj_t *l_hdr = ui_mk_label(scr, 20, 16, 280, 34, hdr, &ui_font_inter_sb_32, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    lv_label_set_long_mode(l_hdr, LV_LABEL_LONG_DOT);

    s_status_lbl = ui_mk_label(scr, 290, 20, 104, 28, "", &ui_font_inter_med_22, 0xFF9F0A, LV_TEXT_ALIGN_RIGHT);
    lv_obj_add_flag(s_status_lbl, LV_OBJ_FLAG_HIDDEN);

    static const char *const k_presets[5] = {
        "OK", "Otw", "Nanti ya", "Sebentar", "Thanks"
    };

    const lv_coord_t bx[5] = { 16, 210, 16, 210, 16 };
    const lv_coord_t by[5] = { 68, 68, 152, 152, 236 };
    const lv_coord_t bw[5] = { 184, 184, 184, 184, 378 };

    for (int i = 0; i < 5; i++) {
        lv_obj_t *btn = ui_mk_btn(scr, bx[i], by[i], bw[i], 72, k_presets[i],
                                  0x141416, 0xFFFFFF, &ui_font_inter_med_28, 14);
        lv_obj_add_event_cb(btn, preset_click_cb, LV_EVENT_CLICKED, (void *)k_presets[i]);
    }

    lv_obj_t *kb_btn = ui_mk_btn(scr, 16, 372, 378, 84, "KEYBOARD",
                                 0xFF4F00, 0xFFFFFF, &ui_font_inter_med_28, 14);
    lv_obj_add_event_cb(kb_btn, open_kb_cb, LV_EVENT_CLICKED, NULL);
}

void ui_reply_build_keyboard(lv_obj_t *scr) {
    lv_obj_add_event_cb(scr, reply_del_cb, LV_EVENT_DELETE, NULL);
    lv_obj_clear_flag(scr, LV_OBJ_FLAG_SCROLLABLE);

    char hdr[48];
    snprintf(hdr, sizeof(hdr), "To: %s", s_reply_sender);
    lv_obj_t *l_hdr = ui_mk_label(scr, 20, 16, 240, 32, hdr, &ui_font_inter_med_28, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    lv_label_set_long_mode(l_hdr, LV_LABEL_LONG_DOT);

    s_status_lbl = ui_mk_label(scr, 20, 48, 240, 22, "", &ui_font_inter_med_22, 0xFF9F0A, LV_TEXT_ALIGN_LEFT);
    lv_obj_add_flag(s_status_lbl, LV_OBJ_FLAG_HIDDEN);

    lv_obj_t *send_btn = ui_mk_btn(scr, 294, 14, 100, 46, "SEND",
                                   0xFF4F00, 0xFFFFFF, &ui_font_inter_med_22, 12);
    lv_obj_add_event_cb(send_btn, kb_send_cb, LV_EVENT_CLICKED, NULL);

    s_ta = lv_textarea_create(scr);
    lv_obj_set_pos(s_ta, 16, 72);
    lv_obj_set_size(s_ta, 378, 84);
    lv_textarea_set_max_length(s_ta, 80);
    lv_textarea_set_placeholder_text(s_ta, "Type reply...");
    lv_obj_set_style_bg_color(s_ta, lv_color_hex(0x141416), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(s_ta, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_color(s_ta, lv_color_hex(0x2C2C30), LV_PART_MAIN);
    lv_obj_set_style_border_width(s_ta, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(s_ta, 12, LV_PART_MAIN);
    lv_obj_set_style_text_color(s_ta, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_font(s_ta, &ui_font_inter_med_22, LV_PART_MAIN);

    lv_obj_t *kb = lv_keyboard_create(scr);
    lv_obj_set_pos(kb, 8, 166);
    lv_obj_set_size(kb, 394, 296);
    lv_obj_set_style_bg_color(kb, lv_color_hex(0x0A0A0C), LV_PART_MAIN);
    lv_obj_set_style_pad_all(kb, 4, LV_PART_MAIN);
    lv_obj_set_style_pad_row(kb, 6, LV_PART_MAIN);
    lv_obj_set_style_pad_column(kb, 4, LV_PART_MAIN);
    lv_obj_set_style_bg_color(kb, lv_color_hex(0x1E1E22), LV_PART_ITEMS);
    lv_obj_set_style_bg_color(kb, lv_color_hex(0xFF4F00), LV_PART_ITEMS | LV_STATE_PRESSED);
    lv_obj_set_style_text_color(kb, lv_color_hex(0xFFFFFF), LV_PART_ITEMS);
    lv_obj_set_style_text_font(kb, &lv_font_montserrat_22, LV_PART_ITEMS);
    lv_obj_set_style_radius(kb, 8, LV_PART_ITEMS);
    lv_obj_clear_flag(kb, LV_OBJ_FLAG_GESTURE_BUBBLE);
    lv_keyboard_set_popovers(kb, true);
    lv_keyboard_set_textarea(kb, s_ta);
    lv_obj_add_event_cb(kb, kb_send_cb, LV_EVENT_READY, NULL);
}
