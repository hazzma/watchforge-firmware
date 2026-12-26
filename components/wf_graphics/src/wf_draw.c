#include "wf_draw.h"

static inline bool clip_contains(wf_rect_t c, int16_t x, int16_t y) {
    return (x >= c.x0 && x < c.x1 && y >= c.y0 && y < c.y1);
}

void wf_draw_pixel(wf_surface_t *s, int16_t x, int16_t y, uint16_t color, uint8_t alpha) {
    if (!s || !s->pixels || alpha == 0 || !clip_contains(s->clip, x, y)) return;
    uint16_t *p = &s->pixels[(size_t)y * (size_t)s->stride_px + (size_t)x];
    *p = (alpha == 255) ? color : wf_blend_rgb565(*p, color, alpha, s->fmt);
}

void wf_draw_hline(wf_surface_t *s, int16_t x0, int16_t x1, int16_t y, uint16_t color, uint8_t alpha) {
    if (!s || !s->pixels || alpha == 0 || y < s->clip.y0 || y >= s->clip.y1) return;
    if (x0 < s->clip.x0) x0 = s->clip.x0;
    if (x1 > s->clip.x1) x1 = s->clip.x1;
    if (x1 <= x0) return;

    uint16_t *row = &s->pixels[(size_t)y * (size_t)s->stride_px];
    if (alpha == 255) {
        for (int16_t x = x0; x < x1; x++) {
            row[x] = color;
        }
    } else {
        for (int16_t x = x0; x < x1; x++) {
            row[x] = wf_blend_rgb565(row[x], color, alpha, s->fmt);
        }
    }
}

void wf_draw_vline(wf_surface_t *s, int16_t x, int16_t y0, int16_t y1, uint16_t color, uint8_t alpha) {
    if (!s || !s->pixels || alpha == 0 || x < s->clip.x0 || x >= s->clip.x1) return;
    if (y0 < s->clip.y0) y0 = s->clip.y0;
    if (y1 > s->clip.y1) y1 = s->clip.y1;
    if (y1 <= y0) return;

    for (int16_t y = y0; y < y1; y++) {
        uint16_t *p = &s->pixels[(size_t)y * (size_t)s->stride_px + (size_t)x];
        *p = (alpha == 255) ? color : wf_blend_rgb565(*p, color, alpha, s->fmt);
    }
}

void wf_draw_fill_rect(wf_surface_t *s, wf_rect_t r, uint16_t color, uint8_t alpha) {
    if (!s || !s->pixels || alpha == 0) return;
    wf_rect_t cr = wf_rect_intersect(r, s->clip);
    if (wf_rect_is_empty(cr)) return;

    if (alpha == 255) {
        for (int16_t y = cr.y0; y < cr.y1; y++) {
            uint16_t *row = &s->pixels[(size_t)y * (size_t)s->stride_px];
            for (int16_t x = cr.x0; x < cr.x1; x++) {
                row[x] = color;
            }
        }
    } else {
        for (int16_t y = cr.y0; y < cr.y1; y++) {
            uint16_t *row = &s->pixels[(size_t)y * (size_t)s->stride_px];
            for (int16_t x = cr.x0; x < cr.x1; x++) {
                row[x] = wf_blend_rgb565(row[x], color, alpha, s->fmt);
            }
        }
    }
}

static int16_t isqrt_i32(int32_t v) {
    if (v <= 0) return 0;
    int32_t r = 0;
    int32_t bit = 1 << 14;
    while (bit > v) bit >>= 2;
    while (bit != 0) {
        if (v >= r + bit) {
            v -= r + bit;
            r = (r >> 1) + bit;
        } else {
            r >>= 1;
        }
        bit >>= 2;
    }
    return (int16_t)r;
}

void wf_draw_fill_round_rect(wf_surface_t *s, wf_rect_t r, int16_t radius, uint16_t color, uint8_t alpha) {
    if (!s || !s->pixels || alpha == 0 || wf_rect_is_empty(r)) return;
    int32_t w = (int32_t)r.x1 - (int32_t)r.x0;
    int32_t h = (int32_t)r.y1 - (int32_t)r.y0;
    int32_t max_r = (w < h ? w : h) / 2;
    if (radius <= 0) {
        wf_draw_fill_rect(s, r, color, alpha);
        return;
    }
    if (radius > max_r) radius = (int16_t)max_r;

    int16_t y_top = (r.y0 > s->clip.y0) ? r.y0 : s->clip.y0;
    int16_t y_bot = (r.y1 < s->clip.y1) ? r.y1 : s->clip.y1;
    if (y_bot <= y_top) return;

    int32_t r2 = (int32_t)radius * (int32_t)radius;
    for (int16_t y = y_top; y < y_bot; y++) {
        int32_t inset = 0;
        if (y < r.y0 + radius) {
            int32_t dy = (int32_t)(r.y0 + radius - 1) - (int32_t)y;
            int32_t dx = isqrt_i32(r2 - dy * dy);
            inset = radius - dx;
        } else if (y >= r.y1 - radius) {
            int32_t dy = (int32_t)y - (int32_t)(r.y1 - radius);
            int32_t dx = isqrt_i32(r2 - dy * dy);
            inset = radius - dx;
        }
        if (inset < 0) inset = 0;
        int16_t lx0 = (int16_t)(r.x0 + inset);
        int16_t lx1 = (int16_t)(r.x1 - inset);
        wf_draw_hline(s, lx0, lx1, y, color, alpha);
    }
}

void wf_draw_fill_circle(wf_surface_t *s, int16_t cx, int16_t cy, int16_t radius, uint16_t color, uint8_t alpha) {
    if (!s || !s->pixels || alpha == 0 || radius <= 0) return;
    int16_t y0 = (int16_t)(cy - radius);
    int16_t y1 = (int16_t)(cy + radius + 1);
    if (y0 < s->clip.y0) y0 = s->clip.y0;
    if (y1 > s->clip.y1) y1 = s->clip.y1;
    int32_t r2 = (int32_t)radius * (int32_t)radius;
    for (int16_t y = y0; y < y1; y++) {
        int32_t dy = (int32_t)y - (int32_t)cy;
        int32_t rem = r2 - dy * dy;
        if (rem < 0) continue;
        int16_t dx = isqrt_i32(rem);
        wf_draw_hline(s, (int16_t)(cx - dx), (int16_t)(cx + dx + 1), y, color, alpha);
    }
}

void wf_draw_line(wf_surface_t *s, int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint16_t color, uint8_t alpha) {
    if (!s || !s->pixels || alpha == 0) return;
    int32_t dx = (x1 > x0) ? (x1 - x0) : (x0 - x1);
    int32_t sx = (x0 < x1) ? 1 : -1;
    int32_t dy = -((y1 > y0) ? (y1 - y0) : (y0 - y1));
    int32_t sy = (y0 < y1) ? 1 : -1;
    int32_t err = dx + dy;
    for (;;) {
        wf_draw_pixel(s, x0, y0, color, alpha);
        if (x0 == x1 && y0 == y1) break;
        int32_t e2 = 2 * err;
        if (e2 >= dy) { err += dy; x0 = (int16_t)(x0 + sx); }
        if (e2 <= dx) { err += dx; y0 = (int16_t)(y0 + sy); }
    }
}

void wf_draw_glyph_mask(wf_surface_t *s, int16_t x, int16_t y, int16_t w, int16_t h,
                        int32_t stride_px, uint8_t bpp, const uint8_t *bitmap,
                        uint16_t color, uint8_t alpha) {
    if (!s || !s->pixels || !bitmap || w <= 0 || h <= 0 || alpha == 0) return;
    if (bpp != 1 && bpp != 4 && bpp != 8) return;

    wf_rect_t dst_r = wf_rect_intersect(wf_rect_from_xywh(x, y, w, h), s->clip);
    if (wf_rect_is_empty(dst_r)) return;

    for (int16_t dy = dst_r.y0; dy < dst_r.y1; dy++) {
        int32_t sy = (int32_t)dy - (int32_t)y;
        uint16_t *dst_row = &s->pixels[(size_t)dy * (size_t)s->stride_px];
        for (int16_t dx = dst_r.x0; dx < dst_r.x1; dx++) {
            int32_t sx = (int32_t)dx - (int32_t)x;
            uint32_t bit_idx = (uint32_t)(sy * stride_px + sx);
            uint8_t ga = 0;
            if (bpp == 8) {
                ga = bitmap[bit_idx];
            } else if (bpp == 4) {
                uint8_t byte = bitmap[bit_idx >> 1];
                uint8_t nib = (bit_idx & 1U) ? (byte & 0x0FU) : (byte >> 4);
                ga = (uint8_t)(nib * 17U);
            } else {
                uint8_t byte = bitmap[bit_idx >> 3];
                ga = (byte & (0x80U >> (bit_idx & 7U))) ? 255U : 0U;
            }
            if (ga == 0) continue;
            uint8_t eff = (alpha == 255) ? ga : (uint8_t)(((uint16_t)ga * (uint16_t)alpha + 127U) / 255U);
            if (eff > 0) {
                dst_row[dx] = (eff == 255) ? color : wf_blend_rgb565(dst_row[dx], color, eff, s->fmt);
            }
        }
    }
}
