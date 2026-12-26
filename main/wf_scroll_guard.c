#include "wf_scroll_guard.h"
#include <string.h>

void wf_sg_init(wf_scroll_guard_t *g) {
    if (!g) return;
    memset(g, 0, sizeof(*g));
}

void wf_sg_on_touch(wf_scroll_guard_t *g, bool pressed, uint32_t now_us) {
    if (!g) return;
    if (g->touch_pressed != pressed) {
        g->touch_pressed = pressed;
        g->last_touch_us = now_us;
    } else if (pressed) {
        g->last_touch_us = now_us;
    }
}

void wf_sg_on_scroll_begin(wf_scroll_guard_t *g, int idx, int32_t y, uint32_t now_us) {
    if (!g || idx < 0 || idx >= WF_SG_MAX_SCROLLERS) return;
    wf_sg_slot_t *s = &g->slots[idx];
    s->active = true;
    s->has_y = true;
    s->last_y = y;
    s->last_activity_us = now_us;
}

void wf_sg_on_scroll(wf_scroll_guard_t *g, int idx, int32_t y, uint32_t now_us) {
    if (!g || idx < 0 || idx >= WF_SG_MAX_SCROLLERS) return;
    wf_sg_slot_t *s = &g->slots[idx];
    if (!s->has_y || s->last_y != y) {
        s->has_y = true;
        s->last_y = y;
        s->last_activity_us = now_us;
    }
    s->active = true;
}

void wf_sg_on_scroll_end(wf_scroll_guard_t *g, int idx, int32_t y, uint32_t now_us) {
    if (!g || idx < 0 || idx >= WF_SG_MAX_SCROLLERS) return;
    wf_sg_slot_t *s = &g->slots[idx];
    s->active = false;
    s->has_y = true;
    s->last_y = y;
    s->last_activity_us = now_us;
}

void wf_sg_reset_slot(wf_scroll_guard_t *g, int idx) {
    if (!g || idx < 0 || idx >= WF_SG_MAX_SCROLLERS) return;
    memset(&g->slots[idx], 0, sizeof(g->slots[idx]));
}

void wf_sg_on_screen_change(wf_scroll_guard_t *g) {
    if (!g) return;
    for (int i = 0; i < WF_SG_MAX_SCROLLERS; i++) {
        memset(&g->slots[i], 0, sizeof(g->slots[i]));
    }
    g->touch_pressed = false;
    g->last_touch_us = 0;
    g->pending_warm = false;
}

bool wf_sg_can_warm(wf_scroll_guard_t *g, uint32_t now_us, uint32_t settle_us,
                    bool child_scrolling, bool child_anim_active) {
    if (!g) return true;
    if (g->touch_pressed || child_scrolling || child_anim_active) {
        g->pending_warm = true;
        g->suppressed_count++;
        return false;
    }
    if (g->last_touch_us != 0 && (uint32_t)(now_us - g->last_touch_us) < settle_us) {
        g->pending_warm = true;
        g->suppressed_count++;
        return false;
    }
    for (int i = 0; i < WF_SG_MAX_SCROLLERS; i++) {
        const wf_sg_slot_t *s = &g->slots[i];
        if (s->active) {
            g->pending_warm = true;
            g->suppressed_count++;
            return false;
        }
        if (s->has_y && s->last_activity_us != 0 &&
            (uint32_t)(now_us - s->last_activity_us) < settle_us) {
            g->pending_warm = true;
            g->suppressed_count++;
            return false;
        }
    }
    g->pending_warm = false;
    return true;
}
