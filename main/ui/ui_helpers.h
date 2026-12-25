#ifndef UI_HELPERS_H
#define UI_HELPERS_H

#include "lvgl.h"
#include "images/ui_images_v2.h"
#include <stdbool.h>
#include <stdint.h>

LV_FONT_DECLARE(ui_font_doto_160);
LV_FONT_DECLARE(ui_font_doto_112);
LV_FONT_DECLARE(ui_font_doto_96);
LV_FONT_DECLARE(ui_font_montserrat_96);
LV_FONT_DECLARE(ui_font_doto_56);
LV_FONT_DECLARE(ui_font_inter_sb_56);
LV_FONT_DECLARE(ui_font_inter_sb_32);
LV_FONT_DECLARE(ui_font_inter_med_28);
LV_FONT_DECLARE(ui_font_inter_med_22);
LV_FONT_DECLARE(ui_font_inter_sb_22);

static inline lv_obj_t *ui_mk_rect(lv_obj_t *p, lv_coord_t x, lv_coord_t y, lv_coord_t w, lv_coord_t h,
                                   uint32_t bg_hex, lv_coord_t rad, bool clickable) {
    lv_obj_t *obj = lv_obj_create(p);
    lv_obj_remove_style_all(obj);
    lv_obj_set_pos(obj, x, y);
    lv_obj_set_size(obj, w, h);
    lv_obj_set_style_bg_color(obj, lv_color_hex(bg_hex), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(obj, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(obj, rad, LV_PART_MAIN);
    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN);
    lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
    if (clickable) lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
    else lv_obj_clear_flag(obj, LV_OBJ_FLAG_CLICKABLE);
    return obj;
}

static inline lv_obj_t *ui_mk_label(lv_obj_t *p, lv_coord_t x, lv_coord_t y, lv_coord_t w, lv_coord_t h,
                                    const char *txt, const lv_font_t *fnt, uint32_t col_hex, lv_text_align_t align) {
    lv_obj_t *lbl = lv_label_create(p);
    lv_obj_set_pos(lbl, x, y);
    lv_obj_set_size(lbl, w, h);
    lv_label_set_text(lbl, txt);
    lv_obj_set_style_text_font(lbl, fnt, LV_PART_MAIN);
    lv_obj_set_style_text_color(lbl, lv_color_hex(col_hex), LV_PART_MAIN);
    lv_obj_set_style_text_align(lbl, align, LV_PART_MAIN);
    lv_obj_set_style_pad_all(lbl, 0, LV_PART_MAIN);
    lv_obj_clear_flag(lbl, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_flag(lbl, LV_OBJ_FLAG_EVENT_BUBBLE);
    return lbl;
}

static inline lv_obj_t *ui_mk_img(lv_obj_t *p, lv_coord_t x, lv_coord_t y,
                                  const lv_img_dsc_t *src, uint32_t col_hex, bool is_alpha) {
    lv_obj_t *img = lv_img_create(p);
    lv_img_set_src(img, src);
    lv_obj_set_pos(img, x, y);
    if (is_alpha) {
        lv_obj_set_style_img_recolor(img, lv_color_hex(col_hex), LV_PART_MAIN);
        lv_obj_set_style_img_recolor_opa(img, LV_OPA_COVER, LV_PART_MAIN);
    }
    lv_obj_clear_flag(img, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_flag(img, LV_OBJ_FLAG_EVENT_BUBBLE);
    return img;
}

static inline lv_obj_t *ui_mk_btn(lv_obj_t *p, lv_coord_t x, lv_coord_t y, lv_coord_t w, lv_coord_t h,
                                  const char *txt, uint32_t bg_hex, uint32_t col_hex, const lv_font_t *fnt, lv_coord_t rad) {
    lv_obj_t *btn = lv_btn_create(p);
    lv_obj_remove_style_all(btn);
    lv_obj_set_pos(btn, x, y);
    lv_obj_set_size(btn, w, h);
    lv_obj_set_style_bg_color(btn, lv_color_hex(bg_hex), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(btn, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_bg_color(btn, lv_color_hex(0x3A3A40), LV_PART_MAIN | LV_STATE_PRESSED);
    lv_obj_set_style_radius(btn, rad, LV_PART_MAIN);
    lv_obj_set_style_border_width(btn, 0, LV_PART_MAIN);
    lv_obj_add_flag(btn, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(btn, LV_OBJ_FLAG_SCROLLABLE);
    if (txt && txt[0]) {
        lv_obj_t *lbl = lv_label_create(btn);
        lv_label_set_text(lbl, txt);
        lv_obj_set_style_text_font(lbl, fnt, LV_PART_MAIN);
        lv_obj_set_style_text_color(lbl, lv_color_hex(col_hex), LV_PART_MAIN);
        lv_obj_center(lbl);
        lv_obj_add_flag(lbl, LV_OBJ_FLAG_EVENT_BUBBLE);
    }
    return btn;
}

static inline lv_obj_t *ui_mk_switch(lv_obj_t *p, lv_coord_t x, lv_coord_t y, lv_coord_t w, lv_coord_t h,
                                     bool checked, uint32_t act_hex, uint32_t trk_hex) {
    lv_obj_t *sw = lv_switch_create(p);
    lv_obj_set_pos(sw, x, y);
    lv_obj_set_size(sw, w, h);
    lv_obj_set_style_bg_color(sw, lv_color_hex(trk_hex), LV_PART_MAIN);
    lv_obj_set_style_bg_color(sw, lv_color_hex(act_hex), LV_PART_INDICATOR | LV_STATE_CHECKED);
    if (checked) lv_obj_add_state(sw, LV_STATE_CHECKED);
    return sw;
}

static inline lv_obj_t *ui_mk_slider(lv_obj_t *p, lv_coord_t x, lv_coord_t y, lv_coord_t w, lv_coord_t h,
                                     int32_t val, uint32_t act_hex, uint32_t trk_hex) {
    lv_obj_t *sl = lv_slider_create(p);
    lv_obj_set_pos(sl, x, y);
    lv_obj_set_size(sl, w, h);
    lv_slider_set_range(sl, 0, 100);
    lv_slider_set_value(sl, val, LV_ANIM_OFF);
    lv_obj_set_style_bg_color(sl, lv_color_hex(trk_hex), LV_PART_MAIN);
    lv_obj_set_style_bg_color(sl, lv_color_hex(act_hex), LV_PART_INDICATOR);
    lv_obj_set_style_bg_color(sl, lv_color_hex(0xFFFFFF), LV_PART_KNOB);
    return sl;
}

static inline lv_obj_t *ui_mk_bar(lv_obj_t *p, lv_coord_t x, lv_coord_t y, lv_coord_t w, lv_coord_t h,
                                  int32_t val, uint32_t bg_hex, uint32_t col_hex, lv_coord_t rad) {
    lv_obj_t *bar = lv_bar_create(p);
    lv_obj_set_pos(bar, x, y);
    lv_obj_set_size(bar, w, h);
    lv_bar_set_range(bar, 0, 100);
    lv_bar_set_value(bar, val, LV_ANIM_OFF);
    lv_obj_set_style_bg_color(bar, lv_color_hex(bg_hex), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(bar, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(bar, rad, LV_PART_MAIN);
    lv_obj_set_style_bg_color(bar, lv_color_hex(col_hex), LV_PART_INDICATOR);
    lv_obj_set_style_radius(bar, rad, LV_PART_INDICATOR);
    return bar;
}

static inline lv_obj_t *ui_mk_arc(lv_obj_t *p, lv_coord_t x, lv_coord_t y, lv_coord_t w, lv_coord_t h,
                                  int32_t val, lv_coord_t width, uint32_t bg_hex, uint32_t col_hex) {
    lv_obj_t *arc = lv_arc_create(p);
    lv_obj_set_pos(arc, x, y);
    lv_obj_set_size(arc, w, h);
    lv_arc_set_rotation(arc, 270);
    lv_arc_set_bg_angles(arc, 0, 360);
    lv_arc_set_value(arc, val);
    lv_obj_remove_style(arc, NULL, LV_PART_KNOB);
    lv_obj_clear_flag(arc, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_arc_width(arc, width, LV_PART_MAIN);
    lv_obj_set_style_arc_color(arc, lv_color_hex(bg_hex), LV_PART_MAIN);
    lv_obj_set_style_arc_width(arc, width, LV_PART_INDICATOR);
    lv_obj_set_style_arc_color(arc, lv_color_hex(col_hex), LV_PART_INDICATOR);
    return arc;
}

#endif // UI_HELPERS_H
