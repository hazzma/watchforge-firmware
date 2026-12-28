#include "wf_launcher_cache.h"
#include <string.h>

static bool spec_matches(const wf_lc_spec_t *a, const wf_lc_spec_t *b) {
    if (!a || !b) return false;
    return a->content_w == b->content_w &&
           a->content_h == b->content_h &&
           a->stride_px == b->stride_px &&
           a->content_rev == b->content_rev &&
           a->layout_rev == b->layout_rev &&
           a->style_rev == b->style_rev &&
           a->theme_rev == b->theme_rev;
}

void wf_lc_init(wf_launcher_cache_t *c) {
    if (!c) return;
    memset(c, 0, sizeof(*c));
    c->last_reason = "disabled";
}

void wf_lc_set_enabled(wf_launcher_cache_t *c, bool enabled) {
    if (!c) return;
    c->enabled = enabled;
    if (!enabled) {
        c->last_reason = "disabled";
    } else if (!c->ready) {
        c->last_reason = "unbuilt";
    }
}

void wf_lc_invalidate(wf_launcher_cache_t *c, const char *reason) {
    if (!c) return;
    c->ready = false;
    c->last_reason = reason ? reason : "stale";
}

void wf_lc_free(wf_launcher_cache_t *c, wf_lc_free_fn free_fn, void *ctx) {
    if (!c) return;
    bool en = c->enabled;
    uint32_t builds = c->build_count;
    uint32_t hits = c->hit_count;
    uint32_t fbs = c->fallback_count;
    if (c->buf && free_fn) {
        free_fn(c->buf, ctx);
    }
    memset(c, 0, sizeof(*c));
    c->enabled = en;
    c->build_count = builds;
    c->hit_count = hits;
    c->fallback_count = fbs;
    c->last_reason = en ? "unbuilt" : "disabled";
}

bool wf_lc_calc_bytes(int32_t w, int32_t h, int32_t stride_px, size_t *out_bytes) {
    if (!out_bytes) return false;
    if (w <= 0 || h <= 0 || stride_px < w) return false;
    size_t sw = (size_t)stride_px;
    size_t sh = (size_t)h;
    if (sw > SIZE_MAX / sizeof(uint16_t)) return false;
    size_t row_bytes = sw * sizeof(uint16_t);
    if (sh > SIZE_MAX / row_bytes) return false;
    size_t total = row_bytes * sh;
    if (total == 0 || total > WF_LC_MAX_BYTES) return false;
    *out_bytes = total;
    return true;
}

bool wf_lc_prepare_buf(wf_launcher_cache_t *c, const wf_lc_spec_t *spec,
                       wf_lc_alloc_fn alloc_fn, wf_lc_free_fn free_fn, void *ctx) {
    if (!c || !spec || !alloc_fn) return false;
    c->ready = false;
    size_t needed = 0;
    if (!wf_lc_calc_bytes(spec->content_w, spec->content_h, spec->stride_px, &needed)) {
        c->last_reason = "oversize";
        c->fallback_count++;
        return false;
    }
    if (c->buf && c->alloc_bytes >= needed) {
        c->spec = *spec;
        c->last_reason = "building";
        return true;
    }
    if (c->buf && free_fn) {
        free_fn(c->buf, ctx);
        c->buf = NULL;
        c->alloc_bytes = 0;
    }
    uint16_t *nbuf = (uint16_t *)alloc_fn(needed, ctx);
    if (!nbuf) {
        c->last_reason = "alloc_fail";
        c->fallback_count++;
        return false;
    }
    c->buf = nbuf;
    c->alloc_bytes = needed;
    c->spec = *spec;
    c->last_reason = "building";
    return true;
}

bool wf_lc_publish(wf_launcher_cache_t *c, const wf_lc_spec_t *spec, uint32_t build_us) {
    if (!c || !spec || !c->buf) return false;
    if (!spec_matches(&c->spec, spec)) {
        c->ready = false;
        c->last_reason = "stale";
        c->fallback_count++;
        return false;
    }
    c->ready = true;
    c->generation++;
    c->build_us = build_us;
    c->build_count++;
    c->last_reason = "ok";
    return true;
}

bool wf_lc_validate_for_draw(wf_launcher_cache_t *c, const wf_lc_spec_t *expected,
                             bool route_ok, bool layout_ok) {
    if (!c || !expected) return false;
    if (!c->enabled) {
        c->last_reason = "disabled";
        return false;
    }
    if (!route_ok) {
        c->last_reason = "route_mismatch";
        c->fallback_count++;
        return false;
    }
    if (!layout_ok) {
        c->last_reason = "unsupported_layout";
        c->fallback_count++;
        return false;
    }
    if (!c->buf || !c->ready) {
        c->last_reason = "unbuilt";
        c->fallback_count++;
        return false;
    }
    if (!spec_matches(&c->spec, expected)) {
        c->ready = false;
        c->last_reason = "stale";
        c->fallback_count++;
        return false;
    }
    c->hit_count++;
    c->last_reason = "ok";
    return true;
}

bool wf_lc_compute_blit_window(int32_t surf_w, int32_t surf_h,
                               int32_t scroll_y,
                               int32_t clip_x1, int32_t clip_y1,
                               int32_t clip_x2, int32_t clip_y2,
                               wf_lc_blit_t *out) {
    if (!out) return false;
    memset(out, 0, sizeof(*out));
    if (surf_w <= 0 || surf_h <= 0 || clip_x2 < clip_x1 || clip_y2 < clip_y1) {
        return false;
    }

    int32_t sx1 = clip_x1;
    int32_t sx2 = clip_x2;
    if (sx1 < 0) sx1 = 0;
    if (sx2 >= surf_w) sx2 = surf_w - 1;
    if (sx2 < sx1) return false;

    /* scroll_y > 0 shifts content UP (row 0 of viewport shows surface row scroll_y).
     * scroll_y < 0 (elastic top overscroll) leaves top (-scroll_y) rows blank/bg. */
    int32_t sy1 = clip_y1 + scroll_y;
    int32_t sy2 = clip_y2 + scroll_y;
    if (sy1 < 0) sy1 = 0;
    if (sy2 >= surf_h) sy2 = surf_h - 1;
    if (sy2 < sy1) return false;

    out->src_x = sx1;
    out->src_y = sy1;
    out->dst_x = sx1;
    out->dst_y = sy1 - scroll_y;
    out->copy_w = sx2 - sx1 + 1;
    out->copy_h = sy2 - sy1 + 1;
    return true;
}

bool wf_lc_blit_rgb565(const wf_launcher_cache_t *c,
                       int32_t scroll_y,
                       int32_t dst_x1, int32_t dst_y1, int32_t dst_x2, int32_t dst_y2,
                       int32_t clip_x1, int32_t clip_y1, int32_t clip_x2, int32_t clip_y2,
                       uint16_t *dst_buf, int32_t dst_stride_px,
                       uint16_t bg_px) {
    if (!c || !c->buf || !c->ready || !dst_buf) return false;
    if (dst_x2 < dst_x1 || dst_y2 < dst_y1) return false;
    int32_t dst_w = dst_x2 - dst_x1 + 1;
    if (dst_stride_px < dst_w) return false;

    /* Intersect clip with destination buffer rect. */
    int32_t cx1 = (clip_x1 > dst_x1) ? clip_x1 : dst_x1;
    int32_t cy1 = (clip_y1 > dst_y1) ? clip_y1 : dst_y1;
    int32_t cx2 = (clip_x2 < dst_x2) ? clip_x2 : dst_x2;
    int32_t cy2 = (clip_y2 < dst_y2) ? clip_y2 : dst_y2;
    if (cx2 < cx1 || cy2 < cy1) return false;

    /* Clear clipped region first only for rows outside the surface window (top/bottom overscroll & margins). */
    wf_lc_blit_t bl;
    bool has_src = wf_lc_compute_blit_window(c->spec.content_w, c->spec.content_h,
                                             scroll_y, cx1, cy1, cx2, cy2, &bl);

    for (int32_t vy = cy1; vy <= cy2; vy++) {
        uint16_t *drow = dst_buf + (size_t)(vy - dst_y1) * (size_t)dst_stride_px + (size_t)(cx1 - dst_x1);
        int32_t span = cx2 - cx1 + 1;
        if (!has_src || vy < bl.dst_y || vy >= bl.dst_y + bl.copy_h) {
            if (bg_px == 0) {
                memset(drow, 0, (size_t)span * sizeof(uint16_t));
            } else {
                for (int32_t i = 0; i < span; i++) drow[i] = bg_px;
            }
            continue;
        }
        /* Left margin if any */
        int32_t left_pad = bl.dst_x - cx1;
        if (left_pad > 0) {
            if (bg_px == 0) memset(drow, 0, (size_t)left_pad * sizeof(uint16_t));
            else for (int32_t i = 0; i < left_pad; i++) drow[i] = bg_px;
        }
        /* Cached surface row */
        const uint16_t *srow = c->buf + (size_t)(bl.src_y + (vy - bl.dst_y)) * (size_t)c->spec.stride_px + (size_t)bl.src_x;
        memcpy(drow + left_pad, srow, (size_t)bl.copy_w * sizeof(uint16_t));
        /* Right margin if any */
        int32_t right_off = left_pad + bl.copy_w;
        int32_t right_pad = span - right_off;
        if (right_pad > 0) {
            if (bg_px == 0) memset(drow + right_off, 0, (size_t)right_pad * sizeof(uint16_t));
            else for (int32_t i = 0; i < right_pad; i++) drow[right_off + i] = bg_px;
        }
    }
    return true;
}

void wf_lc_draw_scrollbar(uint16_t *band_buf, int32_t band_w, int32_t band_y, int32_t band_h,
                          int32_t view_h, int32_t max_scroll_y, int32_t scroll_y,
                          uint16_t track_px_swapped, uint16_t thumb_px_swapped) {
    if (!band_buf || band_w < 12 || band_h <= 0 || view_h <= 0 || max_scroll_y <= 0) return;
    int32_t sb_x = band_w - 8;
    int32_t sb_w = 4;
    int32_t track_y0 = 24;
    int32_t track_h = view_h - 48;
    if (track_h < 40) return;

    int32_t total_h = view_h + max_scroll_y;
    int32_t thumb_h = (track_h * view_h) / total_h;
    if (thumb_h < 36) thumb_h = 36;
    if (thumb_h > track_h) thumb_h = track_h;

    int32_t clamped = scroll_y;
    if (clamped < 0) clamped = 0;
    if (clamped > max_scroll_y) clamped = max_scroll_y;
    int32_t travel = track_h - thumb_h;
    int32_t thumb_y0 = track_y0 + (travel * clamped) / max_scroll_y;
    int32_t thumb_y1 = thumb_y0 + thumb_h;
    int32_t track_y1 = track_y0 + track_h;

    int32_t y0 = (band_y > track_y0) ? band_y : track_y0;
    int32_t y1 = ((band_y + band_h) < track_y1) ? (band_y + band_h) : track_y1;
    for (int32_t y = y0; y < y1; y++) {
        uint16_t col = (y >= thumb_y0 && y < thumb_y1) ? thumb_px_swapped : track_px_swapped;
        uint16_t *p = band_buf + (size_t)(y - band_y) * (size_t)band_w + (size_t)sb_x;
        for (int32_t k = 0; k < sb_w; k++) p[k] = col;
    }
}
