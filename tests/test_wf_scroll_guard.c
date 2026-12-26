#include <assert.h>
#include <stdio.h>
#include "wf_scroll_guard.h"

int main(void) {
    wf_scroll_guard_t g;
    wf_sg_init(&g);
    const uint32_t settle = WF_SG_DEFAULT_SETTLE_US;

    /* Idle at boot -> allowed */
    assert(wf_sg_can_warm(&g, 1000000, settle, false, false));

    /* Child coasting with parent idle -> blocked */
    wf_sg_on_touch(&g, true, 1000000);
    wf_sg_on_scroll_begin(&g, 0, 10, 1005000);
    assert(!wf_sg_can_warm(&g, 1010000, settle, false, false));
    wf_sg_on_scroll(&g, 0, 80, 1020000);
    /* Finger released, momentum still running -> still blocked */
    wf_sg_on_touch(&g, false, 1030000);
    assert(!wf_sg_can_warm(&g, 1040000, settle, true, true));
    assert(!wf_sg_can_warm(&g, 1250000, settle, false, true));
    assert(g.pending_warm);

    /* Scroll ends at 1260000 -> blocked during settle window */
    wf_sg_on_scroll_end(&g, 0, 320, 1260000);
    assert(!wf_sg_can_warm(&g, 1300000, settle, false, false));

    /* Re-touch during settle -> blocked again */
    wf_sg_on_touch(&g, true, 1350000);
    assert(!wf_sg_can_warm(&g, 1500000, settle, false, false));
    wf_sg_on_touch(&g, false, 1510000);
    assert(!wf_sg_can_warm(&g, 1600000, settle, false, false));

    /* After settle window passes with no activity -> allowed */
    assert(wf_sg_can_warm(&g, 1670000, settle, false, false));
    assert(!g.pending_warm);
    assert(g.suppressed_count > 0);

    /* Object delete / screen change resets active flag cleanly */
    wf_sg_on_scroll_begin(&g, 2, 100, 2000000);
    assert(!wf_sg_can_warm(&g, 2010000, settle, false, false));
    wf_sg_reset_slot(&g, 2);
    assert(wf_sg_can_warm(&g, 2020000, settle, false, false));

    wf_sg_on_scroll_begin(&g, 1, 50, 3000000);
    wf_sg_on_touch(&g, true, 3005000);
    wf_sg_on_screen_change(&g);
    assert(wf_sg_can_warm(&g, 3010000, settle, false, false));

    puts("PASS: M3.7.2 wf_scroll_guard tests (child coast, re-touch, settle, reset, screen change)");
    return 0;
}
