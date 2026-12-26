#ifndef WF_SCROLL_GUARD_H
#define WF_SCROLL_GUARD_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

#define WF_SG_MAX_SCROLLERS 4
#define WF_SG_DEFAULT_SETTLE_US 150000U

typedef struct {
    bool     active;
    bool     has_y;
    int32_t  last_y;
    uint32_t last_activity_us;
} wf_sg_slot_t;

typedef struct {
    wf_sg_slot_t slots[WF_SG_MAX_SCROLLERS];
    bool         touch_pressed;
    bool         pending_warm;
    uint32_t     last_touch_us;
    uint32_t     suppressed_count;
} wf_scroll_guard_t;

void wf_sg_init(wf_scroll_guard_t *g);
void wf_sg_on_touch(wf_scroll_guard_t *g, bool pressed, uint32_t now_us);
void wf_sg_on_scroll_begin(wf_scroll_guard_t *g, int idx, int32_t y, uint32_t now_us);
void wf_sg_on_scroll(wf_scroll_guard_t *g, int idx, int32_t y, uint32_t now_us);
void wf_sg_on_scroll_end(wf_scroll_guard_t *g, int idx, int32_t y, uint32_t now_us);
void wf_sg_reset_slot(wf_scroll_guard_t *g, int idx);
void wf_sg_on_screen_change(wf_scroll_guard_t *g);
bool wf_sg_can_warm(wf_scroll_guard_t *g, uint32_t now_us, uint32_t settle_us,
                    bool child_scrolling, bool child_anim_active);

#ifdef __cplusplus
}
#endif

#endif // WF_SCROLL_GUARD_H
