#include "ui_notif.h"
#include "ui_helpers.h"
#include "ui_apps.h"
#include "ui.h"
#include "data_model.h"
#include <stdio.h>

static lv_obj_t *s_badge_lbl = NULL;
static lv_obj_t *s_list_cont = NULL;
static uint32_t  s_last_gen  = 0xFFFFFFFFU;
static uint32_t  s_selected_id = 0;

uint32_t ui_notif_get_selected_id(void) {
    return s_selected_id;
}

lv_obj_t *ui_notif_get_scroll_obj(void) {
    return s_list_cont;
}

static void notif_list_del_cb(lv_event_t *e) {
    (void)e;
    s_badge_lbl = NULL;
    s_list_cont = NULL;
    s_last_gen = 0xFFFFFFFFU;
}

static void notif_item_click_cb(lv_event_t *e) {
    s_selected_id = (uint32_t)(uintptr_t)lv_event_get_user_data(e);
    if (dm_notif_count() == 0) {
        ui_apps_open("notif_empty");
    } else {
        ui_apps_open("notif_detail");
    }
}

static void notif_clear_all_cb(lv_event_t *e) {
    (void)e;
    dm_notif_clear_all();
    ui_core_refresh_live();
}

void ui_notif_build(lv_obj_t *parent_tile) {
    ui_mk_label(parent_tile, 24, 16, 282, 38, "NOTIFICATIONS", &ui_font_inter_sb_32, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    ui_mk_rect(parent_tile, 324, 20, 70, 32, 0xFF4F00, 14, false);
    s_badge_lbl = ui_mk_label(parent_tile, 324, 24, 70, 26, "0", &ui_font_inter_med_22, 0xFFFFFF, LV_TEXT_ALIGN_CENTER);

    s_list_cont = lv_obj_create(parent_tile);
    lv_obj_set_pos(s_list_cont, 0, 64);
    lv_obj_set_size(s_list_cont, 410, 438);
    lv_obj_set_style_bg_opa(s_list_cont, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(s_list_cont, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_left(s_list_cont, 16, LV_PART_MAIN);
    lv_obj_set_style_pad_right(s_list_cont, 16, LV_PART_MAIN);
    lv_obj_set_style_pad_top(s_list_cont, 6, LV_PART_MAIN);
    lv_obj_set_style_pad_bottom(s_list_cont, 44, LV_PART_MAIN);
    lv_obj_set_style_pad_row(s_list_cont, 10, LV_PART_MAIN);
    lv_obj_set_flex_flow(s_list_cont, LV_FLEX_FLOW_COLUMN);
    lv_obj_add_flag(s_list_cont, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_scroll_dir(s_list_cont, LV_DIR_VER);
    lv_obj_set_scrollbar_mode(s_list_cont, LV_SCROLLBAR_MODE_AUTO);
    lv_obj_add_event_cb(s_list_cont, notif_list_del_cb, LV_EVENT_DELETE, NULL);

    s_last_gen = 0xFFFFFFFFU;
    ui_notif_refresh();
}

void ui_notif_refresh(void) {
    if (!s_list_cont) return;

    uint8_t cnt = dm_notif_count();
    if (s_badge_lbl) {
        char buf[16];
        snprintf(buf, sizeof(buf), "%u", (unsigned)cnt);
        lv_label_set_text(s_badge_lbl, buf);
    }

    uint32_t gen = dm_notif_generation();
    if (gen == s_last_gen) return;
    s_last_gen = gen;

    lv_obj_clean(s_list_cont);

    if (cnt == 0) {
        lv_obj_t *card = lv_obj_create(s_list_cont);
        lv_obj_set_size(card, 378, 130);
        lv_obj_set_style_bg_color(card, lv_color_hex(0x141416), LV_PART_MAIN);
        lv_obj_set_style_bg_opa(card, LV_OPA_COVER, LV_PART_MAIN);
        lv_obj_set_style_radius(card, 14, LV_PART_MAIN);
        lv_obj_set_style_border_width(card, 0, LV_PART_MAIN);
        lv_obj_clear_flag(card, LV_OBJ_FLAG_SCROLLABLE);

        lv_obj_t *t = lv_label_create(card);
        lv_label_set_text(t, "No notifications");
        lv_obj_set_style_text_font(t, &ui_font_inter_med_28, LV_PART_MAIN);
        lv_obj_set_style_text_color(t, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
        lv_obj_align(t, LV_ALIGN_CENTER, 0, -14);

        lv_obj_t *s = lv_label_create(card);
        lv_label_set_text(s, "Connect phone via BLE");
        lv_obj_set_style_text_font(s, &ui_font_inter_med_22, LV_PART_MAIN);
        lv_obj_set_style_text_color(s, lv_color_hex(0x8E8E93), LV_PART_MAIN);
        lv_obj_align(s, LV_ALIGN_CENTER, 0, 18);
        return;
    }

    for (uint8_t i = 0; i < cnt; i++) {
        dm_notif_t n;
        if (!dm_notif_get(i, &n)) continue;

        lv_obj_t *card = lv_obj_create(s_list_cont);
        lv_obj_set_width(card, 378);
        lv_obj_set_height(card, LV_SIZE_CONTENT);
        lv_obj_set_style_min_height(card, 96, LV_PART_MAIN);
        lv_obj_set_style_bg_color(card, lv_color_hex(0x141416), LV_PART_MAIN);
        lv_obj_set_style_bg_opa(card, LV_OPA_COVER, LV_PART_MAIN);
        lv_obj_set_style_radius(card, 14, LV_PART_MAIN);
        lv_obj_set_style_border_width(card, 0, LV_PART_MAIN);
        lv_obj_set_style_pad_all(card, 14, LV_PART_MAIN);
        lv_obj_set_style_pad_row(card, 4, LV_PART_MAIN);
        lv_obj_set_flex_flow(card, LV_FLEX_FLOW_COLUMN);
        lv_obj_clear_flag(card, LV_OBJ_FLAG_SCROLLABLE);
        lv_obj_add_flag(card, LV_OBJ_FLAG_CLICKABLE);
        lv_obj_add_event_cb(card, notif_item_click_cb, LV_EVENT_CLICKED, (void *)(uintptr_t)n.id);

        lv_obj_t *hdr = lv_obj_create(card);
        lv_obj_set_size(hdr, 350, 26);
        lv_obj_set_style_bg_opa(hdr, LV_OPA_TRANSP, LV_PART_MAIN);
        lv_obj_set_style_border_width(hdr, 0, LV_PART_MAIN);
        lv_obj_set_style_pad_all(hdr, 0, LV_PART_MAIN);
        lv_obj_clear_flag(hdr, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_CLICKABLE);
        lv_obj_add_flag(hdr, LV_OBJ_FLAG_EVENT_BUBBLE);

        lv_obj_t *l_app = lv_label_create(hdr);
        lv_label_set_text(l_app, n.app);
        lv_obj_set_style_text_font(l_app, &ui_font_inter_med_22, LV_PART_MAIN);
        lv_obj_set_style_text_color(l_app, lv_color_hex(n.can_reply ? 0xFF4F00 : 0x8E8E93), LV_PART_MAIN);
        lv_obj_set_width(l_app, 230);
        lv_label_set_long_mode(l_app, LV_LABEL_LONG_DOT);
        lv_obj_align(l_app, LV_ALIGN_LEFT_MID, 0, 0);
        lv_obj_add_flag(l_app, LV_OBJ_FLAG_EVENT_BUBBLE);

        lv_obj_t *l_time = lv_label_create(hdr);
        lv_label_set_text(l_time, n.time_str);
        lv_obj_set_style_text_font(l_time, &ui_font_inter_med_22, LV_PART_MAIN);
        lv_obj_set_style_text_color(l_time, lv_color_hex(0x8E8E93), LV_PART_MAIN);
        lv_obj_align(l_time, LV_ALIGN_RIGHT_MID, 0, 0);
        lv_obj_add_flag(l_time, LV_OBJ_FLAG_EVENT_BUBBLE);

        lv_obj_t *l_title = lv_label_create(card);
        lv_label_set_text(l_title, n.title);
        lv_obj_set_width(l_title, 350);
        lv_label_set_long_mode(l_title, LV_LABEL_LONG_DOT);
        lv_obj_set_style_text_font(l_title, &ui_font_inter_med_28, LV_PART_MAIN);
        lv_obj_set_style_text_color(l_title, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
        lv_obj_add_flag(l_title, LV_OBJ_FLAG_EVENT_BUBBLE);

        if (n.body[0]) {
            lv_obj_t *l_body = lv_label_create(card);
            lv_label_set_text(l_body, n.body);
            lv_obj_set_width(l_body, 350);
            lv_label_set_long_mode(l_body, LV_LABEL_LONG_DOT);
            lv_obj_set_style_text_font(l_body, &ui_font_inter_med_22, LV_PART_MAIN);
            lv_obj_set_style_text_color(l_body, lv_color_hex(0x8E8E93), LV_PART_MAIN);
            lv_obj_add_flag(l_body, LV_OBJ_FLAG_EVENT_BUBBLE);
        }
    }

    lv_obj_t *clr = lv_obj_create(s_list_cont);
    lv_obj_set_size(clr, 378, 68);
    lv_obj_set_style_bg_color(clr, lv_color_hex(0x1E1E22), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(clr, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(clr, 14, LV_PART_MAIN);
    lv_obj_set_style_border_width(clr, 0, LV_PART_MAIN);
    lv_obj_clear_flag(clr, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_flag(clr, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(clr, notif_clear_all_cb, LV_EVENT_CLICKED, NULL);

    lv_obj_t *clr_l = lv_label_create(clr);
    lv_label_set_text(clr_l, "CLEAR ALL");
    lv_obj_set_style_text_font(clr_l, &ui_font_inter_med_28, LV_PART_MAIN);
    lv_obj_set_style_text_color(clr_l, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_center(clr_l);
    lv_obj_add_flag(clr_l, LV_OBJ_FLAG_EVENT_BUBBLE);
}

bool ui_notif_at_bottom(void) {
    if (!s_list_cont) return true;
    return lv_obj_get_scroll_bottom(s_list_cont) <= 2;
}
