#include "wf_swipe_arb.h"
#include <string.h>

static int16_t clamp_span(int32_t v, int16_t span) {
    if (v < 0) return 0;
    if (v > span) return span;
    return (int16_t)v;
}

const char *wfs_fallback_str(wfs_fallback_t fb) {
    switch (fb) {
        case WFS_FB_NONE: return "none";
        case WFS_FB_MODE_LIVE: return "mode_live";
        case WFS_FB_INELIGIBLE_SCREEN: return "ineligible_screen";
        case WFS_FB_VERTICAL_SCROLL: return "vertical_scroll";
        case WFS_FB_WRONG_DIR: return "wrong_dir";
        case WFS_FB_CACHE_NOT_READY: return "cache_not_ready";
        case WFS_FB_ABORTED_CALL: return "aborted_call";
        case WFS_FB_ABORTED_SLEEP: return "aborted_sleep";
        case WFS_FB_ABORTED_FAULT: return "aborted_fault";
        default: return "unknown";
    }
}

void wfs_tile_col_row(wfs_tile_t tile, uint8_t *out_col, uint8_t *out_row) {
    uint8_t c = 1, r = 1;
    switch (tile) {
        case WFS_TILE_HOME:     c = 1; r = 1; break;
        case WFS_TILE_WIDGETS:  c = 2; r = 1; break;
        case WFS_TILE_LAUNCHER: c = 0; r = 1; break;
        case WFS_TILE_NOTIF:    c = 1; r = 0; break;
        case WFS_TILE_CC:       c = 1; r = 2; break;
        default:                c = 1; r = 1; break;
    }
    if (out_col) *out_col = c;
    if (out_row) *out_row = r;
}

void wfs_arb_init(wfs_arb_t *a) {
    if (!a) return;
    memset(a, 0, sizeof(*a));
    a->mode = WFS_MODE_LIVE;
    a->state = WFS_IDLE;
    a->origin_tile = WFS_TILE_HOME;
    a->target_tile = WFS_TILE_HOME;
    a->span_px = WFS_WIDTH;
    a->last_disp_px = -1;
}

bool wfs_arb_is_busy(const wfs_arb_t *a) {
    if (!a) return false;
    return (a->state == WFS_DRAGGING || a->state == WFS_SETTLING);
}

bool wfs_arb_set_mode(wfs_arb_t *a, wfs_mode_t mode) {
    if (!a) return false;
    if (wfs_arb_is_busy(a)) return false;
    a->mode = mode;
    a->state = WFS_IDLE;
    a->was_pressed = false;
    return true;
}

static int16_t compute_disp(const wfs_arb_t *a, int16_t x, int16_t y) {
    int32_t raw = 0;
    switch (a->dir) {
        case WFS_DIR_LEFT:  raw = (int32_t)a->start_x - (int32_t)x; break;
        case WFS_DIR_RIGHT: raw = (int32_t)x - (int32_t)a->start_x; break;
        case WFS_DIR_UP:    raw = (int32_t)a->start_y - (int32_t)y; break;
        case WFS_DIR_DOWN:  raw = (int32_t)y - (int32_t)a->start_y; break;
    }
    return clamp_span(raw, a->span_px);
}

static void start_settle(wfs_arb_t *a, uint32_t now_us) {
    int16_t from_px = (a->last_disp_px >= 0) ? a->last_disp_px : a->cur_disp_px;
    int32_t vel_px_s = 0;
    uint32_t dt_us = (uint32_t)(a->cur_ts_us - a->prev_ts_us);
    if (dt_us > 0 && dt_us < 150000U) {
        int32_t dpx = 0;
        switch (a->dir) {
            case WFS_DIR_LEFT:  dpx = (int32_t)a->prev_x - (int32_t)a->cur_x; break;
            case WFS_DIR_RIGHT: dpx = (int32_t)a->cur_x - (int32_t)a->prev_x; break;
            case WFS_DIR_UP:    dpx = (int32_t)a->prev_y - (int32_t)a->cur_y; break;
            case WFS_DIR_DOWN:  dpx = (int32_t)a->cur_y - (int32_t)a->prev_y; break;
        }
        vel_px_s = (dpx * 1000000) / (int32_t)dt_us;
    }

    int16_t commit_px = (int16_t)(a->span_px / 3);
    bool commit = (from_px >= commit_px) || (vel_px_s >= WFS_FLICK_VEL_PX_S && from_px > 24);
    if (vel_px_s <= -WFS_FLICK_VEL_PX_S && from_px < (a->span_px - 40)) {
        commit = false;
    }

    a->settle_commit = commit;
    a->settle_start_px = from_px;
    a->settle_target_px = commit ? a->span_px : 0;
    a->settle_start_us = now_us;
    int32_t dist = a->settle_target_px - from_px;
    if (dist < 0) dist = -dist;
    uint32_t dur = (a->span_px > 0) ? (uint32_t)((dist * (int32_t)WFS_SETTLE_MAX_US) / a->span_px) : 0;
    if (dur < WFS_SETTLE_MIN_US && dist > 0) dur = WFS_SETTLE_MIN_US;
    a->settle_dur_us = dur;
    a->state = WFS_SETTLING;
}

static bool resolve_transition(wfs_tile_t origin, int32_t dx, int32_t dy, bool notif_at_bottom,
                               wfs_dir_t *out_dir, wfs_tile_t *out_target, wfs_fallback_t *out_fb) {
    int32_t adx = (dx < 0) ? -dx : dx;
    int32_t ady = (dy < 0) ? -dy : dy;
    bool horiz = (adx > ady);

    switch (origin) {
        case WFS_TILE_HOME:
            if (horiz) {
                *out_dir = (dx < 0) ? WFS_DIR_LEFT : WFS_DIR_RIGHT;
                *out_target = (dx < 0) ? WFS_TILE_WIDGETS : WFS_TILE_LAUNCHER;
            } else {
                *out_dir = (dy < 0) ? WFS_DIR_UP : WFS_DIR_DOWN;
                *out_target = (dy < 0) ? WFS_TILE_CC : WFS_TILE_NOTIF;
            }
            return true;
        case WFS_TILE_WIDGETS:
            if (horiz && dx > 0) {
                *out_dir = WFS_DIR_RIGHT;
                *out_target = WFS_TILE_HOME;
                return true;
            }
            *out_fb = horiz ? WFS_FB_WRONG_DIR : WFS_FB_VERTICAL_SCROLL;
            return false;
        case WFS_TILE_LAUNCHER:
            if (horiz && dx < 0) {
                *out_dir = WFS_DIR_LEFT;
                *out_target = WFS_TILE_HOME;
                return true;
            }
            *out_fb = horiz ? WFS_FB_WRONG_DIR : WFS_FB_VERTICAL_SCROLL;
            return false;
        case WFS_TILE_NOTIF:
            if (!horiz && dy < 0 && notif_at_bottom) {
                *out_dir = WFS_DIR_UP;
                *out_target = WFS_TILE_HOME;
                return true;
            }
            *out_fb = horiz ? WFS_FB_WRONG_DIR : WFS_FB_VERTICAL_SCROLL;
            return false;
        case WFS_TILE_CC:
            if (!horiz && dy > 0) {
                *out_dir = WFS_DIR_DOWN;
                *out_target = WFS_TILE_HOME;
                return true;
            }
            *out_fb = WFS_FB_WRONG_DIR;
            return false;
        default:
            *out_fb = WFS_FB_INELIGIBLE_SCREEN;
            return false;
    }
}

bool wfs_arb_on_touch(wfs_arb_t *a, bool pressed, int16_t x, int16_t y, uint32_t ts_us,
                      bool eligible_screen, wfs_tile_t active_tile, bool notif_at_bottom,
                      uint8_t caches_mask, bool *out_cancel_lvgl) {
    if (out_cancel_lvgl) *out_cancel_lvgl = false;
    if (!a) return false;

    if (a->mode != WFS_MODE_CACHED) {
        a->last_fallback = WFS_FB_MODE_LIVE;
        a->was_pressed = pressed;
        a->state = WFS_IDLE;
        return false;
    }

    if (a->state == WFS_SETTLING) {
        a->was_pressed = pressed;
        return true;
    }

    if (!a->was_pressed && pressed) {
        a->was_pressed = true;
        a->start_x = x;
        a->start_y = y;
        a->cur_x = x;
        a->cur_y = y;
        a->prev_x = x;
        a->prev_y = y;
        a->start_ts_us = ts_us;
        a->cur_ts_us = ts_us;
        a->prev_ts_us = ts_us;
        a->origin_tile = active_tile;
        if (!eligible_screen || active_tile >= WFS_TILE_COUNT) {
            a->state = WFS_NATIVE_LOCKED;
            a->last_fallback = WFS_FB_INELIGIBLE_SCREEN;
            return false;
        }
        a->state = WFS_CANDIDATE;
        return false;
    }

    if (a->was_pressed && pressed) {
        if (x != a->cur_x || y != a->cur_y) {
            a->prev_x = a->cur_x;
            a->prev_y = a->cur_y;
            a->prev_ts_us = a->cur_ts_us;
            a->cur_x = x;
            a->cur_y = y;
            a->cur_ts_us = ts_us;
        }

        if (a->state == WFS_NATIVE_LOCKED) {
            return false;
        }
        if (a->state == WFS_CANDIDATE) {
            if (!eligible_screen || active_tile >= WFS_TILE_COUNT) {
                a->state = WFS_NATIVE_LOCKED;
                a->last_fallback = WFS_FB_INELIGIBLE_SCREEN;
                return false;
            }
            int32_t dx = (int32_t)x - (int32_t)a->start_x;
            int32_t dy = (int32_t)y - (int32_t)a->start_y;
            int32_t adx = (dx < 0) ? -dx : dx;
            int32_t ady = (dy < 0) ? -dy : dy;
            if (adx < WFS_INTENT_PX && ady < WFS_INTENT_PX) {
                return false;
            }

            wfs_dir_t dir = WFS_DIR_LEFT;
            wfs_tile_t target = WFS_TILE_HOME;
            wfs_fallback_t fb = WFS_FB_NONE;
            if (!resolve_transition(a->origin_tile, dx, dy, notif_at_bottom, &dir, &target, &fb)) {
                a->state = WFS_NATIVE_LOCKED;
                a->last_fallback = fb;
                return false;
            }

            uint8_t req_mask = (uint8_t)((1U << a->origin_tile) | (1U << target));
            if ((caches_mask & req_mask) != req_mask) {
                a->state = WFS_NATIVE_LOCKED;
                a->last_fallback = WFS_FB_CACHE_NOT_READY;
                a->cache_misses++;
                return false;
            }

            a->dir = dir;
            a->target_tile = target;
            a->span_px = (dir <= WFS_DIR_RIGHT) ? WFS_WIDTH : WFS_HEIGHT;
            a->cache_hits++;
            a->last_fallback = WFS_FB_NONE;
            a->state = WFS_DRAGGING;
            a->cur_disp_px = compute_disp(a, x, y);
            a->last_disp_px = -1;
            if (out_cancel_lvgl) *out_cancel_lvgl = true;
            return true;
        }
        if (a->state == WFS_DRAGGING) {
            a->cur_disp_px = compute_disp(a, x, y);
            return true;
        }
        return false;
    }

    if (a->was_pressed && !pressed) {
        a->was_pressed = false;
        if (a->state == WFS_DRAGGING) {
            a->cur_disp_px = compute_disp(a, x, y);
            start_settle(a, ts_us);
            return true;
        }
        a->state = WFS_IDLE;
        return false;
    }

    return false;
}

bool wfs_arb_step_frame_ex(wfs_arb_t *a, uint32_t now_us, bool force_redraw, int16_t *out_disp_px,
                           bool *out_finished, wfs_tile_t *out_final_tile) {
    if (out_finished) *out_finished = false;
    if (!a) return false;

    if (a->state == WFS_DRAGGING) {
        if (force_redraw || a->cur_disp_px != a->last_disp_px) {
            if (out_disp_px) *out_disp_px = a->cur_disp_px;
            a->last_disp_px = a->cur_disp_px;
            return true;
        }
        return false;
    }

    if (a->state == WFS_SETTLING) {
        uint32_t elapsed = (uint32_t)(now_us - a->settle_start_us);
        int16_t px = a->settle_target_px;
        bool done = (a->settle_dur_us == 0) || (elapsed >= a->settle_dur_us);
        if (!done) {
            uint32_t t_fp = (elapsed * 1024U) / a->settle_dur_us;
            if (t_fp > 1024U) t_fp = 1024U;
            uint32_t inv = 1024U - t_fp;
            uint32_t inv3 = (((inv * inv) >> 10) * inv) >> 10;
            uint32_t ease = 1024U - inv3;
            int32_t delta = (int32_t)a->settle_target_px - (int32_t)a->settle_start_px;
            px = clamp_span((int32_t)a->settle_start_px + ((delta * (int32_t)ease) >> 10), a->span_px);
            if (px == a->settle_target_px) done = true;
        }
        bool draw = (px != a->last_disp_px);
        if (draw) {
            if (out_disp_px) *out_disp_px = px;
            a->last_disp_px = px;
        }
        if (done) {
            if (out_finished) *out_finished = true;
            if (out_final_tile) *out_final_tile = a->settle_commit ? a->target_tile : a->origin_tile;
            a->state = WFS_IDLE;
        }
        return draw;
    }

    return false;
}

bool wfs_arb_step_frame(wfs_arb_t *a, uint32_t now_us, int16_t *out_disp_px,
                        bool *out_finished, wfs_tile_t *out_final_tile) {
    return wfs_arb_step_frame_ex(a, now_us, false, out_disp_px, out_finished, out_final_tile);
}

void wfs_arb_abort(wfs_arb_t *a, wfs_fallback_t reason, wfs_tile_t *out_restore_tile) {
    if (!a) return;
    if (out_restore_tile) {
        *out_restore_tile = (a->origin_tile < WFS_TILE_COUNT) ? a->origin_tile : WFS_TILE_HOME;
    }
    if (wfs_arb_is_busy(a) || a->state == WFS_CANDIDATE) {
        a->last_fallback = reason;
    }
    a->state = WFS_IDLE;
    a->was_pressed = false;
    a->last_disp_px = -1;
}
