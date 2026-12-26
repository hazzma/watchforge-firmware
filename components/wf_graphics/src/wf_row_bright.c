#include "wf_row_bright.h"
#include "wf_draw.h"
#include "wf_blend.h"
#include <string.h>

static uint8_t clamp_pct(uint8_t pct) {
    if (pct < 10) return 10;
    if (pct > 100) return 100;
    return pct;
}

static int16_t pct_to_knob_x(uint8_t pct) {
    pct = clamp_pct(pct);
    return (int16_t)(WF_BRIGHT_SL_X + (((int32_t)(pct - 10) * (int32_t)WF_BRIGHT_SL_W) / 90));
}

static void fmt_pct_str(uint8_t pct, char out[6]) {
    pct = clamp_pct(pct);
    size_t pos = 0;
    if (pct >= 100) {
        out[pos++] = '1';
        out[pos++] = '0';
        out[pos++] = '0';
    } else if (pct >= 10) {
        out[pos++] = (char)('0' + (pct / 10));
        out[pos++] = (char)('0' + (pct % 10));
    } else {
        out[pos++] = (char)('0' + pct);
    }
    out[pos++] = '%';
    out[pos] = '\0';
}

void wf_row_bright_cache_init(wf_row_bright_cache_t *c, uint16_t *backing_buf, size_t cap_bytes) {
    if (!c) return;
    memset(c, 0, sizeof(*c));
    size_t need = (size_t)WF_BRIGHT_ROW_W * (size_t)WF_BRIGHT_ROW_H * sizeof(uint16_t);
    if (backing_buf && cap_bytes >= need) {
        c->static_backing = backing_buf;
        c->backing_cap_bytes = cap_bytes;
    }
}

void wf_row_bright_cache_invalidate(wf_row_bright_cache_t *c) {
    if (!c) return;
    c->valid = false;
    c->has_last_bounds = false;
}

wf_rect_t wf_row_bright_dynamic_bounds(uint8_t pct) {
    int16_t kx = pct_to_knob_x(pct);
    int16_t x0 = WF_BRIGHT_SL_X - WF_BRIGHT_KNOB_RAD;
    int16_t x1 = (kx + WF_BRIGHT_KNOB_RAD + 1 > WF_BRIGHT_LBL_X + WF_BRIGHT_LBL_W)
                     ? (int16_t)(kx + WF_BRIGHT_KNOB_RAD + 1)
                     : (int16_t)(WF_BRIGHT_LBL_X + WF_BRIGHT_LBL_W);
    wf_rect_t r = { x0, WF_BRIGHT_ROW_Y, x1, (int16_t)(WF_BRIGHT_ROW_Y + WF_BRIGHT_ROW_H) };
    return r;
}

wf_rect_t wf_row_bright_dirty_union(const wf_row_bright_cache_t *c, uint8_t new_pct) {
    wf_rect_t nr = wf_row_bright_dynamic_bounds(new_pct);
    if (!c || !c->has_last_bounds) return nr;
    return wf_rect_union(c->last_dirty_local, nr);
}

static bool rebuild_static_backing(wf_row_bright_cache_t *c, wf_px_fmt_t fmt) {
    if (!c || !c->static_backing) return false;
    wf_surface_t s;
    if (!wf_surface_init(&s, c->static_backing, c->backing_cap_bytes,
                         WF_BRIGHT_ROW_W, WF_BRIGHT_ROW_H, WF_BRIGHT_ROW_W, fmt, WF_BRIGHT_ROW_Y)) {
        return false;
    }
    uint16_t bg_c = wf_rgb888_to_565(WF_BRIGHT_BG_HEX, fmt);
    uint16_t trk_c = wf_rgb888_to_565(WF_BRIGHT_TRK_HEX, fmt);
    wf_draw_fill_rect(&s, wf_rect_from_xywh(0, 0, WF_BRIGHT_ROW_W, WF_BRIGHT_ROW_H), bg_c, 255);
    wf_rect_t trk = wf_rect_from_xywh(WF_BRIGHT_SL_X, (int16_t)(WF_BRIGHT_SL_Y - WF_BRIGHT_ROW_Y),
                                      WF_BRIGHT_SL_W, WF_BRIGHT_SL_H);
    wf_draw_fill_round_rect(&s, trk, WF_BRIGHT_SL_RAD, trk_c, 255);
    c->valid = true;
    c->key_bg = WF_BRIGHT_BG_HEX;
    c->key_trk = WF_BRIGHT_TRK_HEX;
    c->key_fmt = fmt;
    c->rebuilds++;
    return true;
}

bool wf_row_bright_render(wf_surface_t *dst, const wf_font_t *font,
                          const wf_row_bright_state_t *st,
                          wf_row_bright_cache_t *cache, bool use_cache) {
    if (!dst || !dst->pixels || !font || !st) return false;

    int16_t row_sy0 = (int16_t)(WF_BRIGHT_ROW_Y + st->translate_y);
    int16_t row_sy1 = (int16_t)(row_sy0 + WF_BRIGHT_ROW_H);
    int16_t local_y0 = (int16_t)(row_sy0 - dst->band_y0);
    int16_t local_y1 = (int16_t)(row_sy1 - dst->band_y0);
    int16_t local_x0 = (int16_t)(WF_BRIGHT_ROW_X + st->translate_x);
    int16_t local_x1 = (int16_t)(local_x0 + WF_BRIGHT_ROW_W);

    wf_rect_t row_box = { local_x0, local_y0, local_x1, local_y1 };
    wf_rect_t vis = wf_rect_intersect(row_box, dst->clip);
    if (wf_rect_is_empty(vis)) return true; /* Outside this band, nothing to draw */

    uint16_t bg_c  = wf_rgb888_to_565(WF_BRIGHT_BG_HEX, dst->fmt);
    uint16_t trk_c = wf_rgb888_to_565(WF_BRIGHT_TRK_HEX, dst->fmt);
    uint16_t act_c = wf_rgb888_to_565(WF_BRIGHT_ACT_HEX, dst->fmt);
    uint16_t txt_c = wf_rgb888_to_565(WF_BRIGHT_TXT_HEX, dst->fmt);

    bool used_cached_backing = false;
    if (use_cache && cache) {
        bool key_ok = cache->valid &&
                      (cache->key_bg == WF_BRIGHT_BG_HEX) &&
                      (cache->key_trk == WF_BRIGHT_TRK_HEX) &&
                      (cache->key_fmt == dst->fmt);
        if (!key_ok) {
            cache->misses++;
            key_ok = rebuild_static_backing(cache, dst->fmt);
        } else {
            cache->hits++;
        }
        if (key_ok && cache->static_backing) {
            int16_t copy_w = (int16_t)(vis.x1 - vis.x0);
            for (int16_t dy = vis.y0; dy < vis.y1; dy++) {
                int16_t src_row = (int16_t)(dy - local_y0);
                int16_t src_col = (int16_t)(vis.x0 - local_x0);
                uint16_t *dptr = &dst->pixels[(size_t)dy * (size_t)dst->stride_px + (size_t)vis.x0];
                const uint16_t *sptr = &cache->static_backing[(size_t)src_row * WF_BRIGHT_ROW_W + (size_t)src_col];
                memcpy(dptr, sptr, (size_t)copy_w * sizeof(uint16_t));
                cache->bytes_copied += (uint64_t)copy_w * sizeof(uint16_t);
            }
            used_cached_backing = true;
        } else {
            cache->fallbacks++;
        }
    }

    if (!used_cached_backing) {
        /* Uncached native path: clear row backing + draw static track */
        wf_draw_fill_rect(dst, vis, bg_c, 255);
        wf_rect_t trk = wf_rect_from_xywh((int16_t)(local_x0 + WF_BRIGHT_SL_X),
                                          (int16_t)(WF_BRIGHT_SL_Y + st->translate_y - dst->band_y0),
                                          WF_BRIGHT_SL_W, WF_BRIGHT_SL_H);
        wf_draw_fill_round_rect(dst, trk, WF_BRIGHT_SL_RAD, trk_c, 255);
    }

    uint8_t pct = clamp_pct(st->brightness_pct);
    int16_t sl_x = (int16_t)(local_x0 + WF_BRIGHT_SL_X);
    int16_t sl_y = (int16_t)(WF_BRIGHT_SL_Y + st->translate_y - dst->band_y0);
    int16_t kx   = (int16_t)(local_x0 + pct_to_knob_x(pct));
    int16_t ky   = (int16_t)(sl_y + (WF_BRIGHT_SL_H / 2));
    int16_t fill_w = (int16_t)(kx - sl_x);
    if (fill_w > 0) {
        wf_rect_t fill_r = wf_rect_from_xywh(sl_x, sl_y, fill_w, WF_BRIGHT_SL_H);
        wf_draw_fill_round_rect(dst, fill_r, WF_BRIGHT_SL_RAD, act_c, 255);
    }

    wf_draw_fill_circle(dst, kx, ky, WF_BRIGHT_KNOB_RAD, txt_c, 255);

    char lbl[6];
    fmt_pct_str(pct, lbl);
    wf_font_draw_text(dst, font,
                      (int16_t)(local_x0 + WF_BRIGHT_LBL_X),
                      (int16_t)(WF_BRIGHT_LBL_Y + st->translate_y - dst->band_y0),
                      WF_BRIGHT_LBL_W, 1, lbl, txt_c, 255);

    if (cache) {
        cache->last_pct = pct;
        cache->last_dirty_local = wf_row_bright_dynamic_bounds(pct);
        cache->has_last_bounds = true;
    }
    return true;
}
