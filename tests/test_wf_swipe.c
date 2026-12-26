#include "../main/wf_swipe_arb.h"
#include <assert.h>
#include <stdio.h>

int main(void) {
    wfs_arb_t arb;
    wfs_arb_init(&arb);
    assert(arb.mode == WFS_MODE_LIVE);
    assert(arb.state == WFS_IDLE);

    bool cancel_lvgl = false;
    const uint8_t ALL_MASK = 0x1F;
    // 1. Live mode stays native
    assert(!wfs_arb_on_touch(&arb, true, 350, 250, 1000, true, WFS_TILE_HOME, true, ALL_MASK, &cancel_lvgl));
    assert(!cancel_lvgl);
    assert(arb.last_fallback == WFS_FB_MODE_LIVE);

    assert(wfs_arb_set_mode(&arb, WFS_MODE_CACHED));

    // 2. Vertical scroll on Widgets -> WFS_NATIVE_LOCKED
    assert(!wfs_arb_on_touch(&arb, true, 200, 250, 2000, true, WFS_TILE_WIDGETS, true, ALL_MASK, &cancel_lvgl));
    assert(!wfs_arb_on_touch(&arb, true, 198, 230, 8000, true, WFS_TILE_WIDGETS, true, ALL_MASK, &cancel_lvgl));
    assert(arb.state == WFS_NATIVE_LOCKED);
    assert(arb.last_fallback == WFS_FB_VERTICAL_SCROLL);
    wfs_arb_on_touch(&arb, false, 198, 230, 14000, true, WFS_TILE_WIDGETS, true, ALL_MASK, &cancel_lvgl);

    // 3. Home -> Launcher (dx > 0) -> WFS_DIR_RIGHT, WFS_TILE_LAUNCHER
    assert(!wfs_arb_on_touch(&arb, true, 100, 250, 20000, true, WFS_TILE_HOME, true, ALL_MASK, &cancel_lvgl));
    assert(wfs_arb_on_touch(&arb, true, 120, 250, 26000, true, WFS_TILE_HOME, true, ALL_MASK, &cancel_lvgl));
    assert(cancel_lvgl == true);
    assert(arb.state == WFS_DRAGGING && arb.dir == WFS_DIR_RIGHT && arb.target_tile == WFS_TILE_LAUNCHER);
    wfs_arb_on_touch(&arb, false, 300, 250, 32000, true, WFS_TILE_HOME, true, ALL_MASK, &cancel_lvgl);
    int16_t px = -1;
    bool finished = false;
    wfs_tile_t final_tile = WFS_TILE_HOME;
    wfs_arb_step_frame(&arb, 300000, &px, &finished, &final_tile);
    assert(finished && final_tile == WFS_TILE_LAUNCHER);

    // 4. Launcher -> Home (dx < 0) -> WFS_DIR_LEFT
    assert(!wfs_arb_on_touch(&arb, true, 320, 250, 310000, true, WFS_TILE_LAUNCHER, true, ALL_MASK, &cancel_lvgl));
    assert(wfs_arb_on_touch(&arb, true, 300, 250, 316000, true, WFS_TILE_LAUNCHER, true, ALL_MASK, &cancel_lvgl));
    assert(arb.state == WFS_DRAGGING && arb.dir == WFS_DIR_LEFT && arb.target_tile == WFS_TILE_HOME);
    wfs_arb_step_frame(&arb, 318000, &px, &finished, &final_tile);
    wfs_arb_on_touch(&arb, true, 150, 250, 322000, true, WFS_TILE_LAUNCHER, true, ALL_MASK, &cancel_lvgl);
    wfs_arb_step_frame(&arb, 324000, &px, &finished, &final_tile);
    wfs_arb_on_touch(&arb, false, 150, 250, 330000, true, WFS_TILE_LAUNCHER, true, ALL_MASK, &cancel_lvgl);
    wfs_arb_step_frame(&arb, 600000, &px, &finished, &final_tile);
    assert(finished && final_tile == WFS_TILE_HOME);

    // 5. Home -> Notifications (dy > 0, span 502)
    assert(!wfs_arb_on_touch(&arb, true, 200, 100, 610000, true, WFS_TILE_HOME, true, ALL_MASK, &cancel_lvgl));
    assert(wfs_arb_on_touch(&arb, true, 200, 120, 616000, true, WFS_TILE_HOME, true, ALL_MASK, &cancel_lvgl));
    assert(arb.state == WFS_DRAGGING && arb.dir == WFS_DIR_DOWN && arb.target_tile == WFS_TILE_NOTIF && arb.span_px == WFS_HEIGHT);
    wfs_arb_on_touch(&arb, false, 200, 350, 622000, true, WFS_TILE_HOME, true, ALL_MASK, &cancel_lvgl);
    wfs_arb_step_frame(&arb, 900000, &px, &finished, &final_tile);
    assert(finished && final_tile == WFS_TILE_NOTIF && px == WFS_HEIGHT);

    // 6. Notifications list scroll when NOT at bottom -> WFS_NATIVE_LOCKED
    assert(!wfs_arb_on_touch(&arb, true, 200, 350, 910000, true, WFS_TILE_NOTIF, false, ALL_MASK, &cancel_lvgl));
    assert(!wfs_arb_on_touch(&arb, true, 200, 330, 916000, true, WFS_TILE_NOTIF, false, ALL_MASK, &cancel_lvgl));
    assert(arb.state == WFS_NATIVE_LOCKED && arb.last_fallback == WFS_FB_VERTICAL_SCROLL);
    wfs_arb_on_touch(&arb, false, 200, 330, 922000, true, WFS_TILE_NOTIF, false, ALL_MASK, &cancel_lvgl);

    // 7. Home -> Control Center (dy < 0) and CC horizontal slider stays native
    assert(!wfs_arb_on_touch(&arb, true, 200, 400, 930000, true, WFS_TILE_HOME, true, ALL_MASK, &cancel_lvgl));
    assert(wfs_arb_on_touch(&arb, true, 200, 380, 936000, true, WFS_TILE_HOME, true, ALL_MASK, &cancel_lvgl));
    assert(arb.state == WFS_DRAGGING && arb.dir == WFS_DIR_UP && arb.target_tile == WFS_TILE_CC);
    wfs_arb_on_touch(&arb, false, 200, 150, 942000, true, WFS_TILE_HOME, true, ALL_MASK, &cancel_lvgl);
    wfs_arb_step_frame(&arb, 1200000, &px, &finished, &final_tile);
    assert(finished && final_tile == WFS_TILE_CC);
    assert(!wfs_arb_on_touch(&arb, true, 100, 75, 1210000, true, WFS_TILE_CC, true, ALL_MASK, &cancel_lvgl));
    assert(!wfs_arb_on_touch(&arb, true, 120, 75, 1216000, true, WFS_TILE_CC, true, ALL_MASK, &cancel_lvgl));
    assert(arb.state == WFS_NATIVE_LOCKED && arb.last_fallback == WFS_FB_WRONG_DIR);
    wfs_arb_on_touch(&arb, false, 120, 75, 1222000, true, WFS_TILE_CC, true, ALL_MASK, &cancel_lvgl);

    // 8. Cache missing for target -> fallback
    assert(!wfs_arb_on_touch(&arb, true, 350, 250, 1300000, true, WFS_TILE_HOME, true, 0x01, &cancel_lvgl));
    assert(!wfs_arb_on_touch(&arb, true, 330, 250, 1306000, true, WFS_TILE_HOME, true, 0x01, &cancel_lvgl));
    assert(arb.state == WFS_NATIVE_LOCKED && arb.last_fallback == WFS_FB_CACHE_NOT_READY);
    wfs_arb_on_touch(&arb, false, 330, 250, 1312000, true, WFS_TILE_HOME, true, 0x01, &cancel_lvgl);

    printf("PASS: M2 5-tile 4-dir swipe arbitration tests (Home/Widgets/Launcher/Notif/CC)\n");
    return 0;
}
