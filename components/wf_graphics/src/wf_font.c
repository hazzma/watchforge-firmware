#include "wf_font.h"
#include "wf_draw.h"

/* Compact 8x12 1-bpp fallback glyphs for host tests when LVGL font is not linked */
static const uint8_t s_builtin_bitmaps[WF_FONT_GLYPH_COUNT][12] = {
    {0x3C,0x66,0x6E,0x76,0x66,0x66,0x66,0x3C,0x00,0x00,0x00,0x00}, /* '0' */
    {0x18,0x38,0x18,0x18,0x18,0x18,0x18,0x7E,0x00,0x00,0x00,0x00}, /* '1' */
    {0x3C,0x66,0x06,0x1C,0x30,0x60,0x66,0x7E,0x00,0x00,0x00,0x00}, /* '2' */
    {0x3C,0x66,0x06,0x1C,0x06,0x06,0x66,0x3C,0x00,0x00,0x00,0x00}, /* '3' */
    {0x0C,0x1C,0x3C,0x6C,0x7E,0x0C,0x0C,0x0C,0x00,0x00,0x00,0x00}, /* '4' */
    {0x7E,0x60,0x7C,0x06,0x06,0x06,0x66,0x3C,0x00,0x00,0x00,0x00}, /* '5' */
    {0x3C,0x60,0x60,0x7C,0x66,0x66,0x66,0x3C,0x00,0x00,0x00,0x00}, /* '6' */
    {0x7E,0x66,0x06,0x0C,0x18,0x18,0x18,0x18,0x00,0x00,0x00,0x00}, /* '7' */
    {0x3C,0x66,0x66,0x3C,0x66,0x66,0x66,0x3C,0x00,0x00,0x00,0x00}, /* '8' */
    {0x3C,0x66,0x66,0x3E,0x06,0x06,0x0C,0x38,0x00,0x00,0x00,0x00}, /* '9' */
    {0x62,0x64,0x08,0x10,0x20,0x4C,0x8C,0x00,0x00,0x00,0x00,0x00}, /* '%' */
};

int wf_font_glyph_index(char ch) {
    if (ch >= '0' && ch <= '9') return (int)(ch - '0');
    if (ch == '%') return 10;
    return -1;
}

void wf_font_init_builtin(wf_font_t *f) {
    if (!f) return;
    f->line_height = 20;
    f->base_line = 4;
    for (int i = 0; i < WF_FONT_GLYPH_COUNT; i++) {
        f->glyphs[i].adv_w = 10;
        f->glyphs[i].box_w = 8;
        f->glyphs[i].box_h = 12;
        f->glyphs[i].ofs_x = 1;
        f->glyphs[i].ofs_y = 0;
        f->glyphs[i].bpp = 1;
        f->glyphs[i].bitmap = s_builtin_bitmaps[i];
    }
    f->ready = true;
}

int16_t wf_font_measure_text(const wf_font_t *f, const char *txt) {
    if (!f || !f->ready || !txt) return 0;
    int32_t w = 0;
    for (const char *p = txt; *p; p++) {
        int idx = wf_font_glyph_index(*p);
        if (idx >= 0) w += (int32_t)f->glyphs[idx].adv_w;
    }
    return (int16_t)w;
}

void wf_font_draw_text(wf_surface_t *s, const wf_font_t *f, int16_t x, int16_t y,
                       int16_t box_w, uint8_t align_right, const char *txt,
                       uint16_t color, uint8_t alpha) {
    if (!s || !f || !f->ready || !txt || alpha == 0) return;
    int16_t total_w = wf_font_measure_text(f, txt);
    int16_t cur_x = x;
    if (align_right && box_w > total_w) {
        cur_x = (int16_t)(x + (box_w - total_w));
    }
    int16_t baseline_y = (int16_t)(y + f->line_height - f->base_line);
    for (const char *p = txt; *p; p++) {
        int idx = wf_font_glyph_index(*p);
        if (idx < 0) continue;
        const wf_glyph_t *g = &f->glyphs[idx];
        int16_t gx = (int16_t)(cur_x + g->ofs_x);
        int16_t gy = (int16_t)(baseline_y - g->ofs_y - (int16_t)g->box_h);
        wf_draw_glyph_mask(s, gx, gy, (int16_t)g->box_w, (int16_t)g->box_h,
                           (int32_t)g->box_w, g->bpp, g->bitmap, color, alpha);
        cur_x = (int16_t)(cur_x + (int16_t)g->adv_w);
    }
}
