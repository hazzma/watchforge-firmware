# WatchForge M3.7 Report — Source Audit Fixes, Tests & COM24 Hardware Log

- **Branch**: `feat/watchforge-native-graphics` (based on audited commit `e444e1e`)
- **Commit status**: Working tree (not yet committed/pushed)
- **Flashed env**: `esp32s3_n16r8` (COM24, verified flash hash, 39.77 s)
- **Immutable rules**: Preserved (`main.c` GPIO, `touch_cst9217.c`, BLE GATT UUIDs `0xFFE0`–`0xFFE4`, TE V-Sync / Light Sleep, 80 MHz QSPI bus unchanged)

---

## 1. Diff Summary (8 Files, `+492 / -140`)

| File | Finding(s) | Change |
|---|---|---|
| `main/display_co5300.h`, `main/display_co5300.c` | Finding 5 (SPI safety) | `display_draw_bitmap_async_tagged()` returns `bool`; validates chunk count (`1..4`), queue headroom, and free `s_async_tag_pool` slots before `CS_LOW()`. On mid-band queue failure, stops submitting and reaps accepted chunks via `display_reap_done(50)`. On `timeout_ms > 0` timeout/error, `display_reap_done()` sets `s_tx_faulted = true` and preserves tags/buffer state/`CS_LOW` until descriptors actually complete. `display_wait_flush_done()` returns `bool` with bounded 2x50 ms reap. |
| `main/ui/ui_notif.h`, `main/ui/ui_notif.c` | Finding 2 (viewport) | Added `ui_notif_get_scroll_obj()` exposing `s_list_cont`. |
| `main/wf_swipe_arb.h`, `main/wf_swipe_arb.c` | Findings 1 & 2 | Re-checks `eligible_screen` and `active_tile` at intent (`WFS_CANDIDATE`). Added `wfs_arb_step_frame_ex(..., bool force_redraw, ...)` to re-render held stationary drags on model change. |
| `components/wf_graphics/src/wf_row_bright.c` | Finding 3 (knob math) | Fixed `pct_to_knob_x()` to match LVGL `10..100` slider range: `WF_BRIGHT_SL_X + ((pct - 10) * WF_BRIGHT_SL_W) / 90` (`10% -> 16`, `50% -> 149`, `66% -> 202`, `100% -> 316`). |
| `main/ui_integration.c` | Findings 1–5 | Enabled confirmed SPI completion ownership (`s_wf_ownership_en = true`, `wf_on_flush_ready`, `my_disp_wait_cb`) in both normal and trace builds. Replaced global `lv_anim_count_running() == 0` with `wfs_is_gesture_eligible()` (checks sleep/call/app, `lv_scr_act() == ui_scr_main`, `prev_scr == NULL`, `ui_main_tileview` not scrolling/animating, active obj != `ui_cc_bright_slider`). Added `LV_EVENT_SCROLL` / `LV_EVENT_SCROLL_END` tracking for Widgets, Launcher, and Notifications (`s_wfs_cache_scroll_y[]`). Pre-claim and pre-render validation now checks BOTH `origin_tile` and `target_tile` (`wfs_tile_needs_sync()`), aborting cleanly via `wfs_abort_cached_sync_fail()` if mutex or refresh fails. Snapshot `dm_get_ui_rev()` & `scroll_y` taken BEFORE draw; dirty flags cleared only if unchanged after draw. Idle warm prioritizes active tile + neighbors. Added `s_wfs_hist[8]`, separate `rendered_frames` counter, both-axis live scroll tracking, and fully isolated scratch `wfs_run_row_benchmark()`. |

---

## 2. Before vs After Test Evidence

### Before (Audit `reproduce.py` against `e444e1e`)
```text
Animation on contact only | reason ineligible_screen | misses 0
Next contact | dirty outgoing Widgets accepted as a cache hit
Dirty Widgets leaving | refresh calls 0 | pixel marker 80 (old 80, current 66)
Dirty CC leaving | refresh calls 0 | pixel marker 80 (old 80, current 66)
CC entering, lock denied | refresh calls 0 | pixel marker 80 (old 80, current 66)
CC entering, refresh failed | refresh calls 1 | pixel marker 80 (old 80, current 66)
CC entering, refreshed control | refresh calls 1 | pixel marker 66 (old 80, current 66)
```

### After (Host Tests, GCC C11 `-Wall -Wextra`)
- `tests/test_wf_trace.c`: PASS (`f2l_p50=1260 us, worst_gap=0 us, band_trunc=11`)
- `tests/test_wf_swipe.c`: PASS
- `tests/test_wf_graphics.c`: PASS
- `tests/test_wf_m37.c` (new production-linked regression test): PASS (`eligibility`, `held redraw`, `10..100 slider knob` at 10/50/66/100%)

### Build Identities (PlatformIO / ESP-IDF 6.0.1)
- `esp32s3_n16r8`: SUCCESS (`RAM 16.8%`, `54,912 / 327,680 B`, `Flash 34.9%`, `2,926,055 / 8,388,608 B`)
- `esp32s3_n16r8_trace`: SUCCESS (`RAM 17.1%`, `55,968 / 327,680 B`, `Flash 34.9%`, `2,929,263 / 8,388,608 B`)

---

## 3. Actual COM24 Hardware Log (`esp32s3_n16r8`)

```text
=== wfswipe status ===
[WFSWIPE] mode=cached state=0 own=1 te=fresh_te trace_active=0 mask=0x1F gens=[47,4,5,2,2] hits=38 rendered=454 miss=0 sync_fail=0 fb=none
  rev: model=4 cc_cache=4 sy(w=428,l=0,n=0) sync_us(widget=130447518,cache=185513058)
  last_drag: path=cached(commit) own=1 te=fresh_te hits=38 miss=0 fb=none rev=4/4 upd=25.5/s(n=8,hold=0) inter=33311/33476/33476us f2l=17410/17720us gap=1245us age=19634us mot2band=23959us rel2live=171962us skip=7
  hist (latest 8): [#43 m=1 4->0 ok=1 sf=0 fb=none rf=8 sy=0/0 rev=4/4] [#44 m=1 0->4 ok=1 sf=0 fb=none rf=7 sy=0/0 rev=4/4] [#45 m=1 4->0 ok=1 sf=0 fb=none rf=8 sy=0/0 rev=4/4] [#46 m=1 0->4 ok=1 sf=0 fb=none rf=6 sy=0/0 rev=4/4] [#47 m=1 0->4 ok=1 sf=0 fb=none rf=9 sy=0/0 rev=4/4] [#48 m=1 4->0 ok=1 sf=0 fb=none rf=8 sy=0/0 rev=4/4] [#49 m=1 0->4 ok=1 sf=0 fb=none rf=8 sy=0/0 rev=4/4] [#50 m=1 4->0 ok=1 sf=0 fb=none rf=8 sy=0/0 rev=4/4]
  mem: int_min=18496 dma_max=9216 psram_free=6210508

=== wfrender status ===
[WFRENDER] selected=cached effective=cached route=4->0 row_backend=lvgl_patch cache_policy=lvgl_5tile
  revs: model=4 cc_cache=4 | native_cache: hits=0 misses=0 rebuilds=0 bytes=0 fb=0
```

---

## 4. Known Regression Spotted in COM24 Log (Not Yet Fixed)

- **Symptom**: `f2l = 17,410 / 17,720 us` (> `16,670 us` TE period) → `skip=7` out of `n=8` frames, `inter = 33,311 / 33,476 us` (**~30 Hz** instead of ~60 Hz), `upd=25.5/s`, `gap=1,245 us`.
- **Root cause** (in `main/ui_integration.c` `wfs_render_band_frame()`): A blocking `if (!display_wait_flush_done())` was placed **immediately after** `display_draw_bitmap_async_tagged()` inside the band loop, serializing CPU `wf_slide_band()` and SPI DMA instead of overlapping band `b+1` composition with band `b` transfer.
- **Proposed fix (1 surgical edit)**: Remove the post-submit `display_wait_flush_done()` inside the band loop (keep the reap check before reusing `dst` when `display_buf_get_state(buf_id) == DISP_BUF_QUEUED`, check `display_draw_bitmap_async_tagged()` return value, and perform the final `display_wait_flush_done()` once after the loop), then rebuild, re-flash, and re-measure `f2l`/`inter`/`skip`.

---

## 5. Pending Hardware Acceptance Items

- Re-measure `cached` cadence after removing the extra per-band wait (target `f2l < 16.7 ms`, `inter ~16.7 ms`, `skip ~0`).
- Test `wfrender native`, `wfrender hybrid`, and `wfrender lvgl` on hardware (current log only exercised `cached`).
- Visually verify `80% -> 66%` text and knob alignment on `CC` (including halfway hold, reversal, and slider drag).
- Verify scrolled `Notifications` bottom (`sy.n != 0`) and `Settings` return via Back/Home → immediate swipe.
- Host fault-injection test for `main/display_co5300.c` (timeout + late completion + partial queue failure) still pending as a dedicated test file.
