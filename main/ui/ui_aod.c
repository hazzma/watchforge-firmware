#include "ui_aod.h"
#include "ui_helpers.h"
#include "data_model.h"
#include "display_co5300.h"
#include "esp_timer.h"
#include <stdio.h>
#include <string.h>

static lv_obj_t *s_aod_scr       = NULL;
static lv_obj_t *s_aod_root      = NULL;
static lv_obj_t *s_aod_hh_lbl    = NULL;
static lv_obj_t *s_aod_mm_lbl    = NULL;
static lv_obj_t *s_aod_info_lbl  = NULL;
static lv_obj_t *s_aod_music_row = NULL;
static lv_obj_t *s_aod_title_lbl = NULL;
static lv_obj_t *s_aod_prev_lbl  = NULL;
static lv_obj_t *s_aod_pp_lbl    = NULL;
static lv_obj_t *s_aod_next_lbl  = NULL;
static lv_obj_t *s_prev_scr      = NULL;

static uint8_t s_shift_idx = 0;
static int64_t s_paused_since_us = 0;
static bool    s_music_visible = false;

// Deterministic 9-point orbital pixel-shift pattern within [-8, +8] px
static const int8_t s_orbital_dx[9] = { 0,  4,  8,  4,  0, -4, -8, -4,  0};
static const int8_t s_orbital_dy[9] = { 0, -4,  0,  4,  8,  4,  0, -4, -8};

// Base coordinates inside s_aod_root (410x502)
// Two-row minimalist music bar: Row 1 = Track Title (y=356), Row 2 = Prev/PlayPause/Next symbols (y=396)
#define AOD_MUSIC_Y       352
#define AOD_CTRL_CY       416
#define AOD_HIT_W         80
#define AOD_HIT_H         58
#define AOD_PREV_CX       109
#define AOD_PP_CX         205
#define AOD_NEXT_CX       301

void ui_aod_init(void) {
    if (s_aod_scr) return;

    s_aod_scr = lv_obj_create(NULL);
    lv_obj_remove_style_all(s_aod_scr);
    lv_obj_set_size(s_aod_scr, LCD_W, LCD_H);
    lv_obj_set_style_bg_color(s_aod_scr, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(s_aod_scr, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_clear_flag(s_aod_scr, LV_OBJ_FLAG_SCROLLABLE);

    s_aod_root = lv_obj_create(s_aod_scr);
    lv_obj_remove_style_all(s_aod_root);
    lv_obj_set_pos(s_aod_root, 0, 0);
    lv_obj_set_size(s_aod_root, LCD_W, LCD_H);
    lv_obj_clear_flag(s_aod_root, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_CLICKABLE);

    // Stacked HH / MM clock: large thin Doto 112px, warm amber (#A85800) + muted gray (#8A8A8E)
    s_aod_hh_lbl = ui_mk_label(s_aod_root, 20, 108, 370, 112, "00",
                               &ui_font_doto_112, 0xA85800, LV_TEXT_ALIGN_CENTER);
    s_aod_mm_lbl = ui_mk_label(s_aod_root, 20, 220, 370, 112, "00",
                               &ui_font_doto_112, 0x8A8A8E, LV_TEXT_ALIGN_CENTER);

    // Compact Date + Battery % (#7A7A80)
    s_aod_info_lbl = ui_mk_label(s_aod_root, 30, 344, 350, 28, "--  |  --%",
                                 &ui_font_inter_med_22, 0x7A7A80, LV_TEXT_ALIGN_CENTER);

    // Clean, borderless two-row Music Player container (hidden when stopped or paused > 30s)
    s_aod_music_row = lv_obj_create(s_aod_root);
    lv_obj_remove_style_all(s_aod_music_row);
    lv_obj_set_pos(s_aod_music_row, 0, AOD_MUSIC_Y);
    lv_obj_set_size(s_aod_music_row, LCD_W, 100);
    lv_obj_clear_flag(s_aod_music_row, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_flag(s_aod_music_row, LV_OBJ_FLAG_HIDDEN);

    // Row 1: Centered single-line static track title (320px, LV_LABEL_LONG_DOT, #7A7A80)
    s_aod_title_lbl = lv_label_create(s_aod_music_row);
    lv_obj_set_pos(s_aod_title_lbl, 45, 4);
    lv_obj_set_size(s_aod_title_lbl, 320, 28);
    lv_label_set_long_mode(s_aod_title_lbl, LV_LABEL_LONG_DOT);
    lv_label_set_text(s_aod_title_lbl, "");
    lv_obj_set_style_text_font(s_aod_title_lbl, &ui_font_inter_med_22, LV_PART_MAIN);
    lv_obj_set_style_text_color(s_aod_title_lbl, lv_color_hex(0x7A7A80), LV_PART_MAIN);
    lv_obj_set_style_text_align(s_aod_title_lbl, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(s_aod_title_lbl, 0, LV_PART_MAIN);
    lv_obj_clear_flag(s_aod_title_lbl, LV_OBJ_FLAG_CLICKABLE);

    // Row 2: Borderless LVGL symbol controls (spaced 96px center-to-center) in muted #8A8A8E
    s_aod_prev_lbl = ui_mk_label(s_aod_music_row, AOD_PREV_CX - 36, 48, 72, 34,
                                 LV_SYMBOL_PREV, &lv_font_montserrat_26, 0x8A8A8E, LV_TEXT_ALIGN_CENTER);
    s_aod_pp_lbl   = ui_mk_label(s_aod_music_row, AOD_PP_CX - 36, 48, 72, 34,
                                 LV_SYMBOL_PAUSE, &lv_font_montserrat_26, 0x8A8A8E, LV_TEXT_ALIGN_CENTER);
    s_aod_next_lbl = ui_mk_label(s_aod_music_row, AOD_NEXT_CX - 36, 48, 72, 34,
                                 LV_SYMBOL_NEXT, &lv_font_montserrat_26, 0x8A8A8E, LV_TEXT_ALIGN_CENTER);
}

void ui_aod_update(uint8_t hour, uint8_t min, const char *date_str, uint8_t soc_pct, bool advance_shift) {
    if (!s_aod_scr) ui_aod_init();
    if (!s_aod_scr) return;

    if (advance_shift) {
        s_shift_idx = (uint8_t)((s_shift_idx + 1U) % 9U);
    }
    lv_obj_set_pos(s_aod_root, s_orbital_dx[s_shift_idx], s_orbital_dy[s_shift_idx]);

    char hbuf[8], mbuf[8];
    snprintf(hbuf, sizeof(hbuf), "%02u", (unsigned)hour);
    snprintf(mbuf, sizeof(mbuf), "%02u", (unsigned)min);
    lv_label_set_text(s_aod_hh_lbl, hbuf);
    lv_label_set_text(s_aod_mm_lbl, mbuf);

    char ibuf[32];
    const char *d = (date_str && date_str[0]) ? date_str : "--";
    snprintf(ibuf, sizeof(ibuf), "%s  |  %u%%", d, (unsigned)soc_pct);
    lv_label_set_text(s_aod_info_lbl, ibuf);

    char title[64] = {0};
    bool playing = false;
    bool has_m = dm_get_music(title, sizeof(title), NULL, 0, &playing);
    bool valid_track = has_m && title[0] != '\0' && strcmp(title, "Nothing playing") != 0;

    bool show_music = false;
    if (playing) {
        s_paused_since_us = 0;
        show_music = true;
    } else if (valid_track) {
        int64_t now_us = esp_timer_get_time();
        if (s_paused_since_us == 0) {
            s_paused_since_us = now_us;
        }
        // Auto-hide after 30 seconds of pause so static text never lingers on AMOLED
        show_music = ((now_us - s_paused_since_us) <= 30000000LL);
    } else {
        s_paused_since_us = 0;
        show_music = false;
    }

    s_music_visible = show_music;
    if (show_music) {
        lv_obj_set_pos(s_aod_hh_lbl, 20, 72);
        lv_obj_set_pos(s_aod_mm_lbl, 20, 184);
        lv_obj_set_pos(s_aod_info_lbl, 30, 306);
        lv_label_set_text(s_aod_title_lbl, title[0] ? title : "Playing");
        lv_label_set_text(s_aod_pp_lbl, playing ? LV_SYMBOL_PAUSE : LV_SYMBOL_PLAY);
        lv_obj_clear_flag(s_aod_music_row, LV_OBJ_FLAG_HIDDEN);
    } else {
        lv_obj_set_pos(s_aod_hh_lbl, 20, 108);
        lv_obj_set_pos(s_aod_mm_lbl, 20, 220);
        lv_obj_set_pos(s_aod_info_lbl, 30, 344);
        lv_obj_add_flag(s_aod_music_row, LV_OBJ_FLAG_HIDDEN);
    }
}

void ui_aod_show(uint8_t hour, uint8_t min, const char *date_str, uint8_t soc_pct, bool reset_shift) {
    if (!s_aod_scr) ui_aod_init();
    if (!s_aod_scr) return;

    lv_obj_t *cur = lv_scr_act();
    if (cur && cur != s_aod_scr) {
        s_prev_scr = cur;
    }
    if (reset_shift) {
        s_shift_idx = 0;
    }
    ui_aod_update(hour, min, date_str, soc_pct, false);
    if (lv_scr_act() != s_aod_scr) {
        lv_scr_load(s_aod_scr);
    }
    lv_obj_invalidate(s_aod_scr);
}

void ui_aod_hide(void) {
    if (!s_aod_scr) return;
    if (lv_scr_act() == s_aod_scr && s_prev_scr && lv_obj_is_valid(s_prev_scr)) {
        lv_scr_load(s_prev_scr);
        lv_obj_invalidate(s_prev_scr);
    }
}

aod_media_action_t ui_aod_hit_test(uint16_t x, uint16_t y) {
    if (!s_music_visible) return AOD_HIT_NONE;

    int16_t dx = s_orbital_dx[s_shift_idx];
    int16_t dy = s_orbital_dy[s_shift_idx];
    int16_t cy = AOD_CTRL_CY + dy;
    int16_t y0 = cy - (AOD_HIT_H / 2);
    int16_t y1 = cy + (AOD_HIT_H / 2);
    if ((int16_t)y < y0 || (int16_t)y > y1) return AOD_HIT_NONE;

    int16_t half_w = AOD_HIT_W / 2;
    if ((int16_t)x >= (AOD_PREV_CX + dx - half_w) && (int16_t)x <= (AOD_PREV_CX + dx + half_w)) {
        return AOD_HIT_PREV;
    }
    if ((int16_t)x >= (AOD_PP_CX + dx - half_w) && (int16_t)x <= (AOD_PP_CX + dx + half_w)) {
        return AOD_HIT_PLAY_PAUSE;
    }
    if ((int16_t)x >= (AOD_NEXT_CX + dx - half_w) && (int16_t)x <= (AOD_NEXT_CX + dx + half_w)) {
        return AOD_HIT_NEXT;
    }
    return AOD_HIT_NONE;
}
