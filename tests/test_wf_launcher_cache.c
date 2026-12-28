#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../main/wf_launcher_cache.h"

static bool g_fail_alloc = false;
static int  g_alloc_cnt = 0;
static int  g_free_cnt = 0;

static void *mock_alloc(size_t bytes, void *ctx) {
    (void)ctx;
    if (g_fail_alloc) return NULL;
    g_alloc_cnt++;
    return malloc(bytes);
}

static void mock_free(void *ptr, void *ctx) {
    (void)ctx;
    g_free_cnt++;
    free(ptr);
}

static wf_lc_spec_t make_spec(int32_t w, int32_t h) {
    wf_lc_spec_t s = {
        .content_w = w,
        .content_h = h,
        .stride_px = w,
        .content_rev = 1,
        .layout_rev = 1,
        .style_rev = 1,
        .theme_rev = 1
    };
    return s;
}

int main(void) {
    wf_launcher_cache_t c;
    wf_lc_init(&c);
    assert(!c.enabled && !c.ready && !c.buf);

    /* 1. Bounds & overflow checks */
    size_t bytes = 0;
    assert(!wf_lc_calc_bytes(0, 100, 100, &bytes));
    assert(!wf_lc_calc_bytes(100, -1, 100, &bytes));
    assert(!wf_lc_calc_bytes(100, 100, 50, &bytes));
    assert(!wf_lc_calc_bytes(410, 1400, 410, &bytes)); /* > 1 MiB cap */
    assert(wf_lc_calc_bytes(410, 954, 410, &bytes) && bytes == (size_t)410 * 954 * 2);

    /* 2. Disabled default rejects draw without incrementing fallback */
    wf_lc_spec_t sp = make_spec(16, 20);
    assert(!wf_lc_validate_for_draw(&c, &sp, true, true));
    assert(strcmp(c.last_reason, "disabled") == 0);

    /* 3. Allocation failure falls back cleanly */
    wf_lc_set_enabled(&c, true);
    g_fail_alloc = true;
    assert(!wf_lc_prepare_buf(&c, &sp, mock_alloc, mock_free, NULL));
    assert(!c.ready && !c.buf && strcmp(c.last_reason, "alloc_fail") == 0);
    assert(c.fallback_count == 1);
    g_fail_alloc = false;

    /* 4. Normal prepare + fill pattern (verifies byte order preservation) */
    assert(wf_lc_prepare_buf(&c, &sp, mock_alloc, mock_free, NULL));
    assert(c.buf != NULL && !c.ready);
    for (int32_t y = 0; y < sp.content_h; y++) {
        for (int32_t x = 0; x < sp.content_w; x++) {
            c.buf[y * sp.stride_px + x] = (uint16_t)(((y & 0xFF) << 8) | (x & 0xFF));
        }
    }

    /* 5. Stale publish rejected */
    wf_lc_spec_t bad = sp;
    bad.layout_rev = 2;
    assert(!wf_lc_publish(&c, &bad, 123));
    assert(!c.ready && strcmp(c.last_reason, "stale") == 0);

    /* 6. Matching publish succeeds */
    assert(wf_lc_publish(&c, &sp, 456));
    assert(c.ready && c.generation == 1 && c.build_us == 456 && c.build_count == 1);
    assert(wf_lc_validate_for_draw(&c, &sp, true, true));
    assert(c.hit_count == 1);

    /* 7. Route switch & unsupported layout fall back immediately */
    assert(!wf_lc_validate_for_draw(&c, &sp, false, true));
    assert(strcmp(c.last_reason, "route_mismatch") == 0);
    assert(!wf_lc_validate_for_draw(&c, &sp, true, false));
    assert(strcmp(c.last_reason, "unsupported_layout") == 0);

    /* 8. Stale revision check invalidates cache */
    wf_lc_spec_t rev_chg = sp;
    rev_chg.theme_rev = 9;
    assert(!wf_lc_validate_for_draw(&c, &rev_chg, true, true));
    assert(!c.ready && strcmp(c.last_reason, "stale") == 0);
    assert(wf_lc_publish(&c, &sp, 100)); /* re-publish valid */

    /* 9. Blit clipping + negative top overscroll + bottom overscroll + guard pixels */
    enum { DW = 20, DH = 10, GUARD = 0xBEEF };
    uint16_t dst[DW * DH];
    for (int i = 0; i < DW * DH; i++) dst[i] = GUARD;

    /* Normal scroll_y = 5, viewport x=[0..15], y=[0..7], padded stride=20 */
    assert(wf_lc_blit_rgb565(&c, 5, 0, 0, 15, 7, 2, 1, 13, 6, dst, DW, 0x0000));
    /* Guard cols 0,1,14..19 and guard rows 0,7..9 untouched */
    assert(dst[0 * DW + 2] == GUARD);
    assert(dst[1 * DW + 1] == GUARD);
    assert(dst[1 * DW + 14] == GUARD);
    assert(dst[7 * DW + 5] == GUARD);
    /* Sample pixel at view (x=4, y=3) must equal surface (x=4, y=3+5=8) */
    assert(dst[3 * DW + 4] == (uint16_t)((8 << 8) | 4));

    /* Negative top overscroll: scroll_y = -3 -> rows 0..2 filled with bg(0x1111), row 3 == surface row 0 */
    assert(wf_lc_blit_rgb565(&c, -3, 0, 0, 15, 7, 0, 0, 15, 7, dst, DW, 0x1111));
    assert(dst[0 * DW + 5] == 0x1111);
    assert(dst[2 * DW + 5] == 0x1111);
    assert(dst[3 * DW + 5] == (uint16_t)((0 << 8) | 5));
    assert(dst[7 * DW + 5] == (uint16_t)((4 << 8) | 5));

    /* Bottom overscroll: scroll_y = 18 on height=20 -> rows 0..1 from surface 18..19, rows 2..7 bg(0x2222) */
    assert(wf_lc_blit_rgb565(&c, 18, 0, 0, 15, 7, 0, 0, 15, 7, dst, DW, 0x2222));
    assert(dst[0 * DW + 7] == (uint16_t)((18 << 8) | 7));
    assert(dst[1 * DW + 7] == (uint16_t)((19 << 8) | 7));
    assert(dst[2 * DW + 7] == 0x2222);
    assert(dst[7 * DW + 7] == 0x2222);

    /* Oversize prepare rejected cleanly */
    wf_lc_spec_t big = make_spec(410, 1500);
    assert(!wf_lc_prepare_buf(&c, &big, mock_alloc, mock_free, NULL));
    assert(strcmp(c.last_reason, "oversize") == 0);

    /* Clean free */
    wf_lc_free(&c, mock_free, NULL);
    assert(!c.buf && !c.ready && c.alloc_bytes == 0);
    assert(g_alloc_cnt == g_free_cnt);

    puts("PASS: M3.8 wf_launcher_cache tests (bounds, OOM, stale rev, route/layout fallback, clipping, overscroll, byte order, free)");
    return 0;
}
