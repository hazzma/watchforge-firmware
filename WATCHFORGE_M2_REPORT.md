# WatchForge M2 Report — Cached 60 FPS Finger Swipe Across All 5 Tiles

**Branch:** `feat/60fps-m0-trace`  
**Target:** ESP32-S3 (`esp32s3_n16r8`, 240 MHz, 8 MB OPI PSRAM, CO5300 410×502 QSPI @ 80 MHz, LVGL 8.4.0)  
**Host Tests:** `tests/test_wf_trace.exe` & `tests/test_wf_swipe.exe` (`gcc -std=c11 -O2 -Wall -Wextra -Werror`) — **PASS**  
**Firmware Builds:** `esp32s3_n16r8` (`WF_FRAME_TRACE=0`) and `esp32s3_n16r8_trace` (`WF_FRAME_TRACE=1`) — **BOTH SUCCESS**

---

## 1. Active-Path Audit & Architecture

- **Why the original interactive finger drag was ~25–30 FPS:**  
  Every frame of LVGL's native `lv_tileview` drag re-rendered live widgets across 7 bands (`6×80 + 1×22` rows), introducing `2.9–6.5 ms` CPU gaps between bands (`f2l = 25.5 ms` > `16.65 ms` TE period).
- **M2 Reversible Opt-In Pipeline (`wfswipe <live|cached|status>`):**
  - **Boot default:** `wfswipe live` (`own=0`, `te=smart6000`, `diag_phase=3` interactive).
  - **Touch timestamping (`main/touch_cst9217.c`):** `touch_read_ts()` captures `esp_timer_get_time()` at each I2C CST9217 read (`~160 Hz`), allowing exact measurement of touch-to-launch sample age.
  - **5-Tile PSRAM Cache (`main/ui_integration.c`):** Allocates 5 packed `410×502` RGB565 buffers in PSRAM (`2,058,200 bytes` total, `0 bytes` Internal/DMA RAM) and warms 1 dirty tile per idle pass via `lv_snapshot_take_to_buf(..., LV_IMG_CF_TRUE_COLOR, ...)` without switching tiles on screen. Clock ticks only dirty `Home`; `Widgets` and `Launcher` re-snapshot only on scroll/data updates.
  - **Single-Owner Gesture Arbitration (`main/wf_swipe_arb.c`):**
    - Preserves Edge Back / Edge Home (`ui_gesture_process_touch()`), taps, brightness slider (`Control Center` horizontal), and vertical scrolling inside `Widgets`, `Launcher`, and `Notifications` (`ui_notif_at_bottom()`).
    - Resolves swipe intent at `8 px` before LVGL's `10 px` scroll threshold, cancels pending LVGL presses via `lv_indev_reset()` without click leaks, suppresses redundant SPI frames while holding still, and uses cubic ease-out time-based settling (`60–180 ms`) from the last displayed pixel.
    - Reuses M1's `wf_slide_band()` across all 4 directions (`WF_LEFT`, `WF_RIGHT`, `WF_UP`, `WF_DOWN`) and `display_draw_bitmap_async_tagged()`, borrowing LVGL's existing `buf1`/`buf2` DMA buffers under serialized ownership.
    - On commit/cancel/abort (call, sleep, fault), drains DMA, sets the destination tile once with `LV_ANIM_OFF`, reconciles `cur_h_tile_idx`, and restores live LVGL rendering.

---

## 2. Side-by-Side Finger Drag Comparison (`COM24`, Real Hand Swipes)

| Metric | `wfswipe live` (Native LVGL, 20+ drags) | `wfswipe cached` (2-Tile Home↔Widgets, 35 drags) | `wfswipe cached` (All 5 Tiles / 4 Dirs, 25 drags) |
| --- | --- | --- | --- |
| **Effective Path & TE Policy** | `live(native)`, `own=0`, `te=smart6000` | `cached(commit)`, `own=0`, `te=fresh_te` | `cached(commit)`, `own=0`, `te=fresh_te` |
| **Cache Hits / Misses / Fallback** | `0 / 0 / none` | `35 / 0 / none` | `25 / 0 / none` |
| **Unique Updates / Sec (`upd`)** | `20.1 – 30.0 /s` | `44.2 – 54.4 /s` | `48.8 – 57.0 /s` |
| **Frame Spacing `inter` p50** | `32.6 – 36.7 ms` | **`16.60 – 16.65 ms`** | **`16.60 – 16.65 ms`** |
| **Frame Spacing `inter` p95** | `36.9 – 60.9 ms` | **`16.66 – 16.73 ms`** (< 20 ms gate) | **`16.66 – 16.73 ms`** (< 20 ms gate) |
| **First-to-Last SPI `f2l` p50 / max** | `N/A` (LVGL multi-band) | **`11.31 ms / 11.34 – 11.62 ms`** | **`11.33 ms / 11.36 – 11.57 ms`** |
| **Worst Inter-Band Gap** | `N/A` | `1.72 – 1.96 ms` (PSRAM→DMA copy) | `1.72 – 1.87 ms` (PSRAM→DMA copy) |
| **Sample Age at Launch** | `N/A` | `8.17 – 10.43 ms` | `7.93 – 9.75 ms` |
| **First Motion → First Band** | `32.4 – 232.6 ms` | **`9.1 – 24.8 ms`** | **`7.8 – 21.8 ms`** |
| **Release → Live UI** | `205 – 438 ms` | **`90.6 – 157.0 ms`** | **`91.1 – 161.9 ms`** |
| **Skipped Refresh Targets** | `N/A` | `0` (27/28), `1` (1 drag) | `0` (24/25), `11` (1 long 82-hold drag) |
| **Visual Observer (User)** | Rougher vs cached | *"Damn smooth"* (Home ↔ Widgets) | *"Damn smooth"* across all 5 pages |
| **Memory (`int_min` / `dma_max` / `psram_free`)** | `24,872 / 16,384 / 8,285,428 B` | `24,872 / 16,384 / 7,448,860 B` | `24,864 / 16,384 / 6,195,472 B` |

---

## 3. CLI Commands

```text
wfswipe live      # Restore native LVGL TileView path & free PSRAM caches (rejected if busy)
wfswipe cached    # Enable 5-tile PSRAM cached swipe across Home/Widgets/Launcher/Notif/CC
wfswipe status    # Print mode, ownership, TE policy, cache mask/gens, hits/misses, last drag & heap
```

---

## 4. M2.1 Addendum — First-Frame Model Consistency (`rev` Sync)

- **Confirmed Causes Fixed:**
  1. `ui_core_refresh_live()` (`main/ui/ui_core.c`) updated `s_cc_bright_lbl` only and never called `lv_slider_set_value(ui_cc_bright_slider, bri, LV_ANIM_OFF)`.
  2. `ui_core_init()` and `ui_integration_init()` hardcoded `80` / `210` instead of reading `dm_get_brightness_pct()` after NVS restore, and `bright_slider_event_cb()` used a stale `static s_last_val` cache.
  3. Offscreen `WFS_TILE_CC` cache was not marked dirty from `disp_bright_cb()` (`main/ui/ui_apps.c`), and an immediate swipe could expose stale pixels before idle warming ran.
- **Fix:** Added `dm_get_ui_rev()` & `dm_bright_pct_to_hw()` (`main/data_model.h`/`.c`), unified `10..100%` clamping, synced `ui_cc_bright_slider` with `LV_ANIM_OFF`, marked offscreen tiles dirty via `ui_swipe_on_model_refresh()`, and added `wfs_patch_cc_bright_row()` (`410×52` px, `< 1 ms`) / pre-band-0 revision check in `wfs_render_band_frame()`.
- **Verified on `COM24` (`m2_1_repro.txt`):**
  - Boot NVS restore: `rev=2/2`, `bri=66%`.
  - After slider changes (`rev=2 -> 11 -> 25`): first visible composite frame matched `rev=11/11` and `rev=25/25`, `mot2band = 6.4 – 26.4 ms`, `inter p50/p95 = 16.61 / 16.70 ms`, `f2l = 11.31 ms`, `skip = 0`.
