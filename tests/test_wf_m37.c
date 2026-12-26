#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "wf_swipe_arb.h"
#include "wf_slide.h"
#include "wf_row_bright.h"

/* Production-linked M3.7 regression tests (Findings 1, 2, 3) */

static void test_arbiter_intent_eligibility_and_held_redraw(void) {
    wfs_arb_t a;
    wfs_arb_init(&a);
    wfs_arb_set_mode(&a, WFS_MODE_CACHED);

    /* 1. True screen transition on press locks that contact */
    bool cancel = false;
    assert(!wfs_arb_on_touch(&a, true, 100, 200, 1000, false, WFS_TILE_HOME, true, 0x1F, &cancel));
    assert(a.state == WFS_NATIVE_LOCKED);
    assert(a.last_fallback == WFS_FB_INELIGIBLE_SCREEN);
    assert(!wfs_arb_on_touch(&a, false, 100, 200, 2000, true, WFS_TILE_HOME, true, 0x1F, &cancel));
    assert(a.state == WFS_IDLE);

    /* 2. Eligible on press, becomes ineligible at intent -> rejected safely */
    assert(!wfs_arb_on_touch(&a, true, 200, 200, 3000, true, WFS_TILE_HOME, true, 0x1F, &cancel));
    assert(a.state == WFS_CANDIDATE);
    assert(!wfs_arb_on_touch(&a, true, 160, 200, 4000, false, WFS_TILE_HOME, true, 0x1F, &cancel));
    assert(a.state == WFS_NATIVE_LOCKED);
    assert(a.last_fallback == WFS_FB_INELIGIBLE_SCREEN);
    assert(!wfs_arb_on_touch(&a, false, 160, 200, 5000, true, WFS_TILE_HOME, true, 0x1F, &cancel));

    /* 3. Eligible contact -> claim -> held gesture with force_redraw */
    cancel = false;
    assert(!wfs_arb_on_touch(&a, true, 300, 250, 6000, true, WFS_TILE_HOME, true, 0x1F, &cancel));
    assert(wfs_arb_on_touch(&a, true, 250, 250, 7000, true, WFS_TILE_HOME, true, 0x1F, &cancel));
    assert(cancel);
    assert(a.state == WFS_DRAGGING);

    int16_t disp = 0;
    bool fin = false;
    wfs_tile_t ft = WFS_TILE_HOME;
    assert(wfs_arb_step_frame_ex(&a, 7500, false, &disp, &fin, &ft));
    assert(disp > 0);
    /* Stationary hold without model change -> no redundant redraw */
    assert(!wfs_arb_step_frame_ex(&a, 8000, false, &disp, &fin, &ft));
    /* Stationary hold WITH model change -> forces redraw at same disp */
    int16_t disp2 = -1;
    assert(wfs_arb_step_frame_ex(&a, 8500, true, &disp2, &fin, &ft));
    assert(disp2 == disp);
}

static void test_knob_geometry_lvgl_range_10_to_100(void) {
    /* LVGL ui_cc_bright_slider uses range [10, 100], x=16, w=300:
     * 10%  -> 16 + (0*300)/90  = 16
     * 50%  -> 16 + (40*300)/90 = 149
     * 66%  -> 16 + (56*300)/90 = 202
     * 100% -> 16 + (90*300)/90 = 316
     */
    static uint16_t row_buf[WF_BRIGHT_ROW_W * WF_BRIGHT_ROW_H];
    wf_surface_t s;
    assert(wf_surface_init(&s, row_buf, sizeof(row_buf), WF_BRIGHT_ROW_W, WF_BRIGHT_ROW_H,
                           WF_BRIGHT_ROW_W, WF_PX_RGB565_BE_SWAP, WF_BRIGHT_ROW_Y));
    wf_font_t font;
    memset(&font, 0, sizeof(font));

    const uint8_t pcts[4] = { 10, 50, 66, 100 };
    const int16_t exp_kx[4] = { 16, 149, 202, 316 };
    for (int i = 0; i < 4; i++) {
        wf_row_bright_state_t st = { .brightness_pct = pcts[i], .rev = (uint32_t)(i + 1), .translate_x = 0, .translate_y = 0 };
        assert(wf_row_bright_render(&s, &font, &st, NULL, false));
        /* Center of knob at (exp_kx[i], WF_BRIGHT_SL_Y + WF_BRIGHT_SL_H/2) must be white (0xFFFF) */
        int16_t ky_local = (WF_BRIGHT_SL_Y + WF_BRIGHT_SL_H / 2) - WF_BRIGHT_ROW_Y;
        uint16_t px = row_buf[ky_local * WF_BRIGHT_ROW_W + exp_kx[i]];
        assert(px == 0xFFFFU);
    }
}

int main(void) {
    test_arbiter_intent_eligibility_and_held_redraw();
    test_knob_geometry_lvgl_range_10_to_100();
    puts("PASS: M3.7 production-linked regression tests (eligibility, held redraw, 10..100 slider knob)");
    return 0;
}
