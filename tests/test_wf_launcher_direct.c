#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "../main/wf_launcher_direct.h"
#include "../main/wf_launcher_cache.h"

int main(void) {
    /* 1. Tap vs vertical drag claim */
    wf_ld_t ld;
    wf_ld_init(&ld);
    wf_ld_set_max_scroll(&ld, 452);
    int32_t out_y = -1;

    assert(wf_ld_touch(&ld, true, 100, 200, 50, 1000, &out_y) == WF_LD_ACT_NONE);
    assert(wf_ld_touch(&ld, true, 102, 205, 50, 10000, &out_y) == WF_LD_ACT_NONE); /* <10px = tap */
    assert(wf_ld_touch(&ld, false, 102, 205, 50, 20000, &out_y) == WF_LD_ACT_NONE);
    assert(!ld.suppress_click && ld.state == WF_LD_IDLE && ld.claims == 0);

    /* 2. Horizontal intent yields to swipe arbiter */
    assert(wf_ld_touch(&ld, true, 100, 200, 50, 30000, &out_y) == WF_LD_ACT_NONE);
    assert(wf_ld_touch(&ld, true, 120, 204, 50, 40000, &out_y) == WF_LD_ACT_YIELD_HORIZ);
    assert(ld.yields_horiz == 1 && ld.state == WF_LD_IDLE);
    assert(wf_ld_touch(&ld, false, 120, 204, 50, 50000, &out_y) == WF_LD_ACT_NONE);

    /* 3. Vertical drag claim, fling -> coast, re-touch during coast stops without click */
    assert(wf_ld_touch(&ld, true, 100, 300, 100, 100000, &out_y) == WF_LD_ACT_NONE);
    assert(wf_ld_touch(&ld, true, 100, 280, 100, 116000, &out_y) == WF_LD_ACT_CLAIM_DRAG);
    assert(ld.suppress_click && out_y == 120 && ld.claims == 1);
    assert(wf_ld_touch(&ld, true, 100, 240, 100, 132000, &out_y) == WF_LD_ACT_RENDER);
    assert(out_y == 160);
    assert(wf_ld_touch(&ld, false, 100, 240, 100, 136000, &out_y) == WF_LD_ACT_NONE);
    assert(ld.state == WF_LD_COASTING);

    /* Coast advances smoothly */
    int32_t coast_y = out_y;
    assert(wf_ld_step(&ld, 152000, &coast_y) == WF_LD_ACT_RENDER);
    assert(coast_y > 160);

    /* Re-touch during coast stops motion cleanly & suppresses click */
    assert(wf_ld_touch(&ld, true, 100, 240, coast_y, 160000, &out_y) == WF_LD_ACT_STOP_COAST);
    assert(ld.coast_stops == 1 && ld.suppress_click && ld.state == WF_LD_DRAGGING);

    /* 4. Cancel preserves last FULLY presented_y (never advances to unrendered cur_scroll_y) */
    ld.presented_y = -40;
    ld.cur_scroll_y = 200;
    int32_t fy = wf_ld_cancel(&ld);
    assert(fy == 0 && ld.state == WF_LD_IDLE && ld.cancels == 1 && !ld.suppress_click);
    ld.presented_y = 600;
    ld.state = WF_LD_HOLDING;
    fy = wf_ld_cancel(&ld);
    assert(fy == 452 && ld.state == WF_LD_IDLE && ld.cancels == 2);

    /* 5. Elastic overscroll spring-back settles to [0, max] */
    ld.state = WF_LD_COASTING;
    ld.pos_f = -25.0f;
    ld.cur_scroll_y = -25;
    ld.last_step_us = 0;
    bool settled = false;
    for (uint32_t t = 16000; t <= 1000000; t += 16000) {
        wf_ld_action_t a = wf_ld_step(&ld, t, &out_y);
        if (a == WF_LD_ACT_SETTLE_HANDOFF) { settled = true; break; }
    }
    assert(settled && out_y == 0 && ld.state == WF_LD_IDLE);

    /* 6. Histogram profiler: >64 samples, >250ms stall, wrap-safe delta, unchanged/missing */
    wf_sp_tracker_t sp;
    wf_sp_reset(&sp);
    uint32_t ts = 0xFFFF0000U; /* near 32-bit wrap! */
    for (int i = 0; i < 200; i++) {
        uint32_t dt = (i == 50) ? 300000U : 16667U;
        ts += dt;
        wf_sp_record(&sp, 1, i * 2, ts, (uint32_t)(i + 1), true, true);
    }
    /* Duplicate unchanged & missing sample */
    wf_sp_record(&sp, 1, 199 * 2, ts, 200, true, true);
    wf_sp_record(&sp, 1, 400, 0, 201, false, true);
    assert(sp.drag.count == 199); /* zero 64-sample truncation! */
    assert(sp.drag.gt_25ms == 1 && sp.drag.gt_250ms == 1 && sp.drag.max_us == 300000U);
    assert(sp.unchanged_cnt == 1 && sp.missing_cnt == 1);
    assert(wf_sp_pct_us(&sp.drag, 50) >= 16000U && wf_sp_pct_us(&sp.drag, 50) <= 17000U);
    assert(wf_sp_pct_us(&sp.drag, 100) == 300000U);

    /* 7. Live scrollbar helper clips cleanly across overscroll */
    uint16_t band[410 * 40];
    memset(band, 0, sizeof(band));
    wf_lc_draw_scrollbar(band, 410, 0, 40, 502, 452, -20, 0x1111, 0x2222);
    assert(band[24 * 410 + 402] == 0x2222); /* clamped thumb top */
    assert(band[20 * 410 + 402] == 0x0000); /* above track untouched */

    puts("PASS: M3.8.1 wf_launcher_direct tests (tap/drag/yield/coast/re-touch/cancel/wrap-prof/scrollbar)");
    return 0;
}
