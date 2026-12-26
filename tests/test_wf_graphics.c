#include "wf_surface.h"
#include "wf_blend.h"
#include "wf_draw.h"
#include "wf_font.h"
#include "wf_row_bright.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void test_surface_and_guard_pixels(void) {
    uint16_t buf[64 * 10];
    memset(buf, 0xA5, sizeof(buf));
    wf_surface_t s;
    assert(!wf_surface_init(&s, NULL, sizeof(buf), 10, 10, 10, WF_PX_RGB565_LE, 0));
    assert(!wf_surface_init(&s, buf, sizeof(buf), 0, 10, 10, WF_PX_RGB565_LE, 0));
    assert(!wf_surface_init(&s, buf, sizeof(buf), 10, 10, 8, WF_PX_RGB565_LE, 0));
    assert(!wf_surface_init(&s, buf, 100, 10, 10, 10, WF_PX_RGB565_LE, 0));

    /* Padded stride = 32 px for width = 16 px, height = 8 px */
    assert(wf_surface_init(&s, buf, sizeof(buf), 16, 8, 32, WF_PX_RGB565_BE_SWAP, 0));
    wf_draw_fill_rect(&s, wf_rect_from_xywh(-4, -2, 24, 12), 0x1234, 255);
    /* Verify pixels inside [0..15] written, padding [16..31] untouched (0xA5A5) */
    for (int y = 0; y < 8; y++) {
        for (int x = 0; x < 16; x++) assert(buf[y * 32 + x] == 0x1234);
        for (int x = 16; x < 32; x++) assert(buf[y * 32 + x] == 0xA5A5);
    }
    for (int y = 8; y < 10; y++) {
        for (int x = 0; x < 32; x++) assert(buf[y * 32 + x] == 0xA5A5);
    }
}

static void test_rect_and_blend(void) {
    wf_rect_t r = wf_rect_from_inclusive(10, 20, 19, 29);
    assert(r.x0 == 10 && r.y0 == 20 && r.x1 == 20 && r.y1 == 30);
    int16_t x1, y1, x2, y2;
    assert(wf_rect_to_inclusive(r, &x1, &y1, &x2, &y2));
    assert(x1 == 10 && y1 == 20 && x2 == 19 && y2 == 29);

    uint16_t bg_sw = wf_rgb888_to_565(0x000000, WF_PX_RGB565_BE_SWAP);
    uint16_t fg_sw = wf_rgb888_to_565(0xFF0000, WF_PX_RGB565_BE_SWAP);
    assert(wf_blend_rgb565(bg_sw, fg_sw, 0, WF_PX_RGB565_BE_SWAP) == bg_sw);
    assert(wf_blend_rgb565(bg_sw, fg_sw, 255, WF_PX_RGB565_BE_SWAP) == fg_sw);

    uint16_t mid_sw = wf_blend_rgb565(bg_sw, fg_sw, 128, WF_PX_RGB565_BE_SWAP);
    uint16_t mid_le = wf_blend_rgb565(0x0000, wf_rgb888_to_565(0xFF0000, WF_PX_RGB565_LE), 128, WF_PX_RGB565_LE);
    assert(wf_bswap16(mid_sw) == mid_le);
}

static void test_primitives_clipping(void) {
    uint16_t buf[32 * 32];
    memset(buf, 0, sizeof(buf));
    wf_surface_t s;
    assert(wf_surface_init(&s, buf, sizeof(buf), 32, 32, 32, WF_PX_RGB565_LE, 0));
    wf_draw_fill_round_rect(&s, wf_rect_from_xywh(-5, -5, 20, 20), 99, 0xFFFF, 255);
    wf_draw_fill_circle(&s, 30, 30, 8, 0xF800, 255);
    wf_draw_line(&s, -2, 0, 35, 31, 0x07E0, 255);
    assert(buf[0] != 0);
}

static void test_band_and_cache_equivalence(void) {
    const int W = 410, H = 502;
    size_t full_bytes = (size_t)W * H * sizeof(uint16_t);
    uint16_t *ref = (uint16_t *)calloc(1, full_bytes);
    uint16_t *band_out = (uint16_t *)calloc(1, full_bytes);
    uint16_t *cache_buf = (uint16_t *)malloc((size_t)WF_BRIGHT_ROW_W * WF_BRIGHT_ROW_H * sizeof(uint16_t));
    assert(ref && band_out && cache_buf);

    wf_font_t font;
    wf_font_init_builtin(&font);

    /* Translated row at +100px so it crosses y=160 (64, 80) and y=192 (32, 64) band boundaries */
    wf_row_bright_state_t st = { .brightness_pct = 66, .rev = 2, .translate_x = 0, .translate_y = 100 };

    wf_surface_t s_ref;
    assert(wf_surface_init(&s_ref, ref, full_bytes, W, H, W, WF_PX_RGB565_BE_SWAP, 0));
    assert(wf_row_bright_render(&s_ref, &font, &st, NULL, false));

    /* Test band heights 16, 32, 64, 80 */
    const int heights[4] = { 16, 32, 64, 80 };
    wf_row_bright_cache_t cache;
    wf_row_bright_cache_init(&cache, cache_buf, (size_t)WF_BRIGHT_ROW_W * WF_BRIGHT_ROW_H * sizeof(uint16_t));

    for (int hi = 0; hi < 4; hi++) {
        int bh = heights[hi];
        memset(band_out, 0, full_bytes);
        for (int y0 = 0; y0 < H; y0 += bh) {
            int rows = (y0 + bh <= H) ? bh : (H - y0);
            wf_surface_t sb;
            assert(wf_surface_init(&sb, band_out + (size_t)y0 * W, (size_t)W * rows * sizeof(uint16_t),
                                   W, (int16_t)rows, W, WF_PX_RGB565_BE_SWAP, (int16_t)y0));
            assert(wf_row_bright_render(&sb, &font, &st, &cache, true));
        }
        assert(memcmp(ref, band_out, full_bytes) == 0);
    }
    assert(cache.rebuilds == 1);
    assert(cache.hits > 0 && cache.bytes_copied > 0);

    /* Dirty union 100% -> 66% must cover old thumb (at 100%) and shrinking text */
    st.brightness_pct = 100;
    assert(wf_row_bright_render(&s_ref, &font, &st, &cache, true));
    wf_rect_t du = wf_row_bright_dirty_union(&cache, 66);
    assert(du.x0 <= WF_BRIGHT_SL_X && du.x1 >= WF_BRIGHT_LBL_X + WF_BRIGHT_LBL_W);

    /* Fallback when cache backing is NULL */
    wf_row_bright_cache_t no_cache;
    wf_row_bright_cache_init(&no_cache, NULL, 0);
    assert(wf_row_bright_render(&s_ref, &font, &st, &no_cache, true));
    assert(no_cache.fallbacks == 1);

    free(ref);
    free(band_out);
    free(cache_buf);
}

int main(void) {
    test_surface_and_guard_pixels();
    test_rect_and_blend();
    test_primitives_clipping();
    test_band_and_cache_equivalence();
    printf("PASS: M3 wf_graphics portable tests (surface/stride, RGB565 BE/LE blend, clipping, 16/32/64/80 band equivalence, hybrid cache, dirty union, fallback)\n");
    return 0;
}
