#include "wf_launcher_direct.h"
#include <math.h>
#include <string.h>

#define WF_LD_VERT_CLAIM_PX  10
#define WF_LD_HORIZ_YIELD_PX 12
#define WF_LD_OVERSCROLL_PX  64
#define WF_LD_FRICTION_PER_S 4.8f
#define WF_LD_SPRING_K       18.0f
#define WF_LD_STOP_VEL       22.0f

static int32_t clamp_i32(int32_t v, int32_t lo, int32_t hi) {
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

static int32_t elastic_map(int32_t raw_y, int32_t max_y) {
    if (raw_y < 0) {
        int32_t over = -raw_y;
        int32_t d = (int32_t)(over * 0.35f);
        if (d > WF_LD_OVERSCROLL_PX) d = WF_LD_OVERSCROLL_PX;
        return -d;
    }
    if (raw_y > max_y) {
        int32_t over = raw_y - max_y;
        int32_t d = (int32_t)(over * 0.35f);
        if (d > WF_LD_OVERSCROLL_PX) d = WF_LD_OVERSCROLL_PX;
        return max_y + d;
    }
    return raw_y;
}

void wf_ld_init(wf_ld_t *ld) {
    if (!ld) return;
    memset(ld, 0, sizeof(*ld));
}

void wf_ld_set_max_scroll(wf_ld_t *ld, int32_t max_scroll_y) {
    if (!ld) return;
    ld->max_scroll_y = (max_scroll_y > 0) ? max_scroll_y : 0;
}

bool wf_ld_is_active(const wf_ld_t *ld) {
    return ld && (ld->state == WF_LD_DRAGGING || ld->state == WF_LD_COASTING);
}

void wf_ld_mark_presented(wf_ld_t *ld, int32_t y) {
    if (!ld) return;
    ld->presented_y = y;
}

wf_ld_action_t wf_ld_touch(wf_ld_t *ld, bool pressed, int32_t x, int32_t y,
                           int32_t lvgl_scroll_y, uint32_t now_us,
                           int32_t *out_y) {
    if (!ld) return WF_LD_ACT_NONE;
    if (out_y) *out_y = ld->cur_scroll_y;

    if (pressed && !ld->was_pressed) {
        ld->was_pressed = true;
        ld->start_x = x;
        ld->start_y = y;
        ld->last_touch_y = y;
        ld->last_touch_us = now_us;
        ld->vel_px_per_s = 0.0f;
        if (ld->state == WF_LD_COASTING) {
            /* Re-touch during coast stops motion cleanly without opening an app. */
            ld->state = WF_LD_DRAGGING;
            ld->start_scroll_y = ld->presented_y;
            ld->cur_scroll_y = ld->presented_y;
            ld->pos_f = (float)ld->presented_y;
            ld->suppress_click = true;
            ld->reset_te_seq = true;
            ld->coast_stops++;
            if (out_y) *out_y = ld->cur_scroll_y;
            return WF_LD_ACT_STOP_COAST;
        }
        ld->state = WF_LD_HOLDING;
        ld->start_scroll_y = clamp_i32(lvgl_scroll_y, 0, ld->max_scroll_y);
        ld->cur_scroll_y = ld->start_scroll_y;
        ld->presented_y = ld->start_scroll_y;
        ld->pos_f = (float)ld->cur_scroll_y;
        ld->suppress_click = false;
        return WF_LD_ACT_NONE;
    }

    if (pressed && ld->was_pressed) {
        int32_t dx = x - ld->start_x;
        int32_t dy = y - ld->start_y;
        int32_t adx = (dx < 0) ? -dx : dx;
        int32_t ady = (dy < 0) ? -dy : dy;

        if (ld->state == WF_LD_HOLDING) {
            if (adx >= WF_LD_HORIZ_YIELD_PX && adx >= ady) {
                ld->state = WF_LD_IDLE;
                ld->yields_horiz++;
                return WF_LD_ACT_YIELD_HORIZ;
            }
            if (ady >= WF_LD_VERT_CLAIM_PX && (float)ady > (float)adx * 1.15f) {
                ld->state = WF_LD_DRAGGING;
                ld->suppress_click = true;
                ld->reset_te_seq = true;
                ld->claims++;
                int32_t target = elastic_map(ld->start_scroll_y - dy, ld->max_scroll_y);
                ld->cur_scroll_y = target;
                ld->pos_f = (float)target;
                ld->last_touch_y = y;
                ld->last_touch_us = now_us;
                if (out_y) *out_y = target;
                return WF_LD_ACT_CLAIM_DRAG;
            }
            return WF_LD_ACT_NONE;
        }

        if (ld->state == WF_LD_DRAGGING) {
            uint32_t dt_us = (uint32_t)(now_us - ld->last_touch_us);
            if (dt_us >= 1000U && dt_us <= 200000U) {
                float inst_v = (float)(ld->last_touch_y - y) * 1000000.0f / (float)dt_us;
                ld->vel_px_per_s = ld->vel_px_per_s * 0.45f + inst_v * 0.55f;
            }
            ld->last_touch_y = y;
            ld->last_touch_us = now_us;
            int32_t raw_target = ld->start_scroll_y - dy;
            int32_t target = elastic_map(raw_target, ld->max_scroll_y);
            bool changed = (target != ld->cur_scroll_y);
            ld->cur_scroll_y = target;
            ld->pos_f = (float)target;
            if (out_y) *out_y = target;
            return changed ? WF_LD_ACT_RENDER : WF_LD_ACT_NONE;
        }
        return WF_LD_ACT_NONE;
    }

    if (!pressed && ld->was_pressed) {
        ld->was_pressed = false;
        if (ld->state == WF_LD_HOLDING) {
            ld->state = WF_LD_IDLE;
            return WF_LD_ACT_NONE;
        }
        if (ld->state == WF_LD_DRAGGING) {
            uint32_t stale_us = (uint32_t)(now_us - ld->last_touch_us);
            if (stale_us > 100000U) {
                ld->vel_px_per_s = 0.0f;
            }
            bool out_of_bounds = (ld->cur_scroll_y < 0 || ld->cur_scroll_y > ld->max_scroll_y);
            if (out_of_bounds || fabsf(ld->vel_px_per_s) > WF_LD_STOP_VEL) {
                ld->state = WF_LD_COASTING;
                ld->last_step_us = now_us;
                if (out_y) *out_y = ld->cur_scroll_y;
                return WF_LD_ACT_NONE;
            }
            ld->cur_scroll_y = clamp_i32(ld->cur_scroll_y, 0, ld->max_scroll_y);
            ld->pos_f = (float)ld->cur_scroll_y;
            ld->state = WF_LD_IDLE;
            if (out_y) *out_y = ld->cur_scroll_y;
            return WF_LD_ACT_SETTLE_HANDOFF;
        }
    }
    return WF_LD_ACT_NONE;
}

wf_ld_action_t wf_ld_step(wf_ld_t *ld, uint32_t now_us, int32_t *out_y) {
    if (!ld || ld->state != WF_LD_COASTING) return WF_LD_ACT_NONE;
    uint32_t dt_us = (uint32_t)(now_us - ld->last_step_us);
    ld->last_step_us = now_us;
    if (dt_us == 0) return WF_LD_ACT_NONE;
    if (dt_us > 50000U) dt_us = 50000U; /* bound catch-up after hiccup */
    float dt = (float)dt_us / 1000000.0f;

    if (ld->pos_f < 0.0f) {
        ld->pos_f += (0.0f - ld->pos_f) * (WF_LD_SPRING_K * dt);
        ld->vel_px_per_s = 0.0f;
        if (ld->pos_f > -0.75f) {
            ld->pos_f = 0.0f;
            ld->cur_scroll_y = 0;
            ld->state = WF_LD_IDLE;
            if (out_y) *out_y = 0;
            return WF_LD_ACT_SETTLE_HANDOFF;
        }
    } else if (ld->pos_f > (float)ld->max_scroll_y) {
        ld->pos_f += ((float)ld->max_scroll_y - ld->pos_f) * (WF_LD_SPRING_K * dt);
        ld->vel_px_per_s = 0.0f;
        if (ld->pos_f < (float)ld->max_scroll_y + 0.75f) {
            ld->pos_f = (float)ld->max_scroll_y;
            ld->cur_scroll_y = ld->max_scroll_y;
            ld->state = WF_LD_IDLE;
            if (out_y) *out_y = ld->cur_scroll_y;
            return WF_LD_ACT_SETTLE_HANDOFF;
        }
    } else {
        ld->pos_f += ld->vel_px_per_s * dt;
        ld->vel_px_per_s *= expf(-WF_LD_FRICTION_PER_S * dt);
        if (ld->pos_f < 0.0f) {
            ld->pos_f = 0.0f;
            ld->vel_px_per_s = 0.0f;
        } else if (ld->pos_f > (float)ld->max_scroll_y) {
            ld->pos_f = (float)ld->max_scroll_y;
            ld->vel_px_per_s = 0.0f;
        }
        if (fabsf(ld->vel_px_per_s) <= WF_LD_STOP_VEL) {
            ld->cur_scroll_y = clamp_i32((int32_t)lroundf(ld->pos_f), 0, ld->max_scroll_y);
            ld->pos_f = (float)ld->cur_scroll_y;
            ld->state = WF_LD_IDLE;
            if (out_y) *out_y = ld->cur_scroll_y;
            return WF_LD_ACT_SETTLE_HANDOFF;
        }
    }

    int32_t ny = (int32_t)lroundf(ld->pos_f);
    if (out_y) *out_y = ny;
    bool changed = (ny != ld->cur_scroll_y);
    ld->cur_scroll_y = ny;
    if (changed) ld->frames++;
    return changed ? WF_LD_ACT_RENDER : WF_LD_ACT_NONE;
}

int32_t wf_ld_cancel(wf_ld_t *ld) {
    if (!ld) return 0;
    int32_t final_y = clamp_i32(ld->presented_y, 0, ld->max_scroll_y);
    if (ld->state != WF_LD_IDLE) ld->cancels++;
    ld->state = WF_LD_IDLE;
    ld->was_pressed = false;
    ld->suppress_click = false;
    ld->reset_te_seq = true;
    ld->vel_px_per_s = 0.0f;
    ld->cur_scroll_y = final_y;
    ld->presented_y = final_y;
    ld->pos_f = (float)final_y;
    return final_y;
}

void wf_sp_reset(wf_sp_tracker_t *t) {
    if (!t) return;
    memset(t, 0, sizeof(*t));
    t->last_owner = -1;
}

void wf_sp_break_pair(wf_sp_tracker_t *t) {
    if (!t) return;
    t->has_last = false;
    t->last_ts_us = 0;
    t->last_frame_id = 0;
}

void wf_sp_record(wf_sp_tracker_t *t, int32_t owner, int32_t y,
                  uint32_t final_done_us, uint32_t frame_id,
                  bool has_final_ts, bool is_drag) {
    if (!t) return;
    if (owner != t->last_owner) {
        wf_sp_break_pair(t);
        t->last_owner = owner;
    }
    if (!has_final_ts || final_done_us == 0) {
        t->missing_cnt++;
        return;
    }
    if (t->has_last && y == t->last_y && frame_id == t->last_frame_id) {
        t->unchanged_cnt++;
        return;
    }
    if (t->has_last && y != t->last_y) {
        uint32_t sp = (uint32_t)(final_done_us - t->last_ts_us);
        wf_sp_hist_t *h = is_drag ? &t->drag : &t->coast;
        uint32_t bin = sp / 1000U;
        if (bin >= WF_SP_BINS) bin = WF_SP_BINS - 1;
        h->bins[bin]++;
        h->count++;
        if (sp > h->max_us) h->max_us = sp;
        if (sp > 25000U) h->gt_25ms++;
        if (sp > 33000U) h->gt_33ms++;
        if (sp > 250000U) h->gt_250ms++;
    }
    t->has_last = true;
    t->last_y = y;
    t->last_ts_us = final_done_us;
    t->last_frame_id = frame_id;
}

uint32_t wf_sp_pct_us(const wf_sp_hist_t *h, uint32_t pct) {
    if (!h || h->count == 0) return 0;
    if (pct >= 100) return h->max_us;
    uint32_t target = (h->count * pct + 99U) / 100U;
    if (target < 1U) target = 1U;
    uint32_t acc = 0;
    for (uint32_t i = 0; i < WF_SP_BINS; i++) {
        acc += h->bins[i];
        if (acc >= target) {
            return (i == WF_SP_BINS - 1) ? h->max_us : (i * 1000U + 500U);
        }
    }
    return h->max_us;
}
