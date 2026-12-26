# WatchForge M3 Report — Native Graphics Foundation (`wf_graphics`) & M3.0–M3.6 Validation

**Branch:** `feat/watchforge-native-graphics` (branched from `feat/60fps-m0-trace` @ `a473383` with M2.1 + Dev Mode preserved)  
**Target:** ESP32-S3 (`esp32s3_n16r8`, 240 MHz, 8 MB OPI PSRAM, 16 MB Flash, CO5300 410×502 QSPI @ 80 MHz, `LV_COLOR_16_SWAP=1`)  
**Build Flags:** `-D LV_CONF_INCLUDE_SIMPLE -D LV_KCONFIG_IGNORE -I main -O3 -ffast-math -fomit-frame-pointer -finline-functions -Werror=return-type -Werror=format` (+ `-D WF_FRAME_TRACE=1` on `esp32s3_n16r8_trace`)  
**Binary Sizes:**
- `esp32s3_n16r8`: `RAM 16.6%` (`54,336 / 327,680 B`), `Flash 34.8%` (`2,917,031 B`)
- `esp32s3_n16r8_trace`: `RAM 17.0%` (`55,616 / 327,680 B`), `Flash 34.9%` (`2,926,599 B`)

---

## 1. M3.0 Control & Wi-Fi `ESP_ERR_NO_MEM` Heap Audit (`COM24`, BLE Connected)

Measured on `COM24` with BLE connected (`BLE CONN_UPDATE status=0: itvl=200.00ms lat=4`) and `wfswipe live` (`mask=0x00`, zero swipe PSRAM caches):

| Phase | Internal Free / Min / MaxBlk (`0x00000804`) | DMA Free / Min / MaxBlk (`0x00000008`) | PSRAM Free | Result |
| --- | --- | --- | --- | --- |
| **Before `wifi on`** | `28,852 / 24,816 / 16,384 B` | `21,120 / 17,084 / 16,384 B` | `8,259,484 B` | Baseline (`allocated = 262,104 B`) |
| **During/After `wifi on`** | `19,652 / 1,704 / 7,680 B` | `11,920 / 516 / 6,656 B` | `8,259,484 B` | `W wifi:esf_buf_setup_static: alloc eb fail(10)` -> **`ESP_ERR_NO_MEM`** |

**Confirmed Cause:** NimBLE + LVGL's two 80-row DMA buffers (`131,200 B`) + RTOS task stacks (`262,104 B` total Internal) leave `< 29 KB` Internal SRAM (`max block 16,384 B`), which is below `esp_wifi_init()`'s static internal RX/TX buffer requirement (`~40–50 KB`).

---

## 2. Architecture (`components/wf_graphics/` + Adapter)

- **Portable Core (`components/wf_graphics/`, zero LVGL / ESP-IDF / FreeRTOS / SPI headers):**
  - `include/wf_surface.h`, `src/wf_surface.c`: `wf_surface_t` (pixels, width, height, explicit `stride_px`, `WF_PX_RGB565_LE` / `WF_PX_RGB565_BE_SWAP`, `band_y0`, half-open `clip`), overflow-safe init, half-open ↔ LVGL inclusive rect conversion.
  - `include/wf_blend.h`, `src/wf_blend.c`: RGB565 alpha blending with `alpha=0` / `alpha=255` fast paths and single-pass `WF_PX_RGB565_BE_SWAP` channel decode/encode (zero double-swaps).
  - `include/wf_draw.h`, `src/wf_draw.c`: Clipped pixel, hline, vline, fill_rect, fill_round_rect, Bresenham line, fill_circle, and 1/4/8-bpp glyph-mask blitter (`wf_draw_glyph_mask`).
  - `include/wf_font.h`, `src/wf_font.c`: `wf_font_t` for `'0'..'9'` and `'%'` with built-in host fallback and right-aligned baseline text drawing.
  - `include/wf_row_bright.h`, `src/wf_row_bright.c`: Control Center brightness row (`x=0..409, y=56..107`, `#000000` backing, `#141416` track, `#FF4F00` fill, `#FFFFFF` thumb + `%` label) supporting `native_live` (`use_cache=false`) and `native_hybrid` (`use_cache=true`, `42,640 B` static backing, dirty union tracking, fallback counters).
- **WatchForge Adapter (`main/wf_gfx_adapter.h`, `main/wf_gfx_adapter.c`):** Extracts exact glyph metrics & 4-bpp bitmaps from `ui_font_inter_med_28` once at init outside the hot path.
- **4-Mode Unified Integration (`main/ui_integration.c`, `main/diag_cli.c`):**
  - `wfrender lvgl` (`wfswipe live`): Native LVGL TileView.
  - `wfrender cached` (`wfswipe cached`, **boot default**): M2.1 5-tile PSRAM compositor + LVGL brightness patch.
  - `wfrender native`: Same 5-tile composition + uncached native brightness row drawn per band (`use_cache=false`).
  - `wfrender hybrid`: Same 5-tile composition + cached native static backing (`42,640 B` PSRAM) + dynamic fill/thumb/text per band.

---

## 3. Memory Ledger

| Buffer / Pool | Location | Size | Lifetime / Condition |
| --- | --- | --- | --- |
| LVGL `buf1` + `buf2` (`2 × 410 × 80 × 2`) | Internal DMA SRAM | `131,200 B` | Permanent (reused by `wf_slide_band` & `wf_row_bright_render`) |
| 5-Tile Swipe Surfaces (`5 × 410 × 502 × 2`) | OPI PSRAM | `2,058,200 B` | Allocated in `cached`/`native`/`hybrid`; freed in `lvgl` |
| LVGL Patch Scratch (`410 × 60 × 2`) | OPI PSRAM | `49,200 B` | Allocated in `cached`/`native`/`hybrid`; freed in `lvgl` |
| Hybrid Static Row Backing (`410 × 52 × 2`) | OPI PSRAM | `42,640 B` | Allocated only in `hybrid` / `benchmark`; freed in `lvgl` |
| **Additional Internal / DMA SRAM** | — | **`0 B`** | Verified unchanged across modes |

---

## 4. Test & Benchmark Results

### A. Host Tests (`gcc -std=c11 -O2 -Wall -Wextra -Werror`)
- `tests/test_wf_trace.exe`: **PASS** (`f2l_p50=1260 us`, `worst_gap=0 us`, `band_trunc=11`)
- `tests/test_wf_swipe.exe`: **PASS** (5-tile 4-dir arbitration, fallback, hold suppression, reversal, settle, abort)
- `tests/test_wf_graphics.exe`: **PASS** (surface/stride guard pixels, RGB565 BE/LE blend, clipping, **byte-for-byte equivalence across 16/32/64/80-row bands** on translated row, hybrid cache, dirty union `100% -> 66%`, null-backing fallback)

### B. Isolated Hardware Row Benchmark (`COM24`, `wfrender benchmark`, `410×52` row, 20 iters each)

| Backend | First Draw | Unchanged Avg | Changing (`100% -> 66% -> 80%`) Avg | Rebuilds / Bytes Copied | Speedup vs `lvgl_patch` |
| --- | --- | --- | --- | --- | --- |
| **`lvgl_patch`** (M2.1 LVGL `lv_obj_redraw`) | `7,649 us` | `7,428 us` | *(same redraw path)* | `—` | `1.00×` |
| **`native_live`** (Uncached `wf_graphics`) | **`1,555 us`** | **`1,564 us`** | **`1,584 us`** | `0 / 0 B` | **`4.75×` faster** |
| **`native_hybrid`** (PSRAM static backing + dyn) | `3,844 us` | `2,353 us` | `2,419 us` | `1 / 1,748,240 B` | `3.16×` faster |

### C. End-to-End Finger Swipe Comparison (`COM24`, `Home <-> Control Center`, Real Hand Swipes)

| Mode | Hits / Miss / FB | `inter` p50 / p95 (ms) | `f2l` p50 / max (ms) | `worst_gap` (ms) | `mot2band` (ms) | `rel2live` (ms) | `sample_age` (ms) | `skip` |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| **`wfrender cached`** (M2.1) | `19 / 0 / none` | `16.61 / 16.70` | `11.31 / 11.41` | `1.72 – 1.75` | `6.4 – 26.4` | `108.1 – 162.9` | `8.3 – 13.3` | `0` |
| **`wfrender native`** (uncached row) | `30 / 0 / none` | `16.61 – 16.70 / 16.79 – 16.80` | `11.36 – 11.39 / 11.63 – 11.71` | `1.98 – 2.03` | `6.7 – 15.1` | `128.5` | `8.5 – 8.9` | `0` |
| **`wfrender hybrid`** (PSRAM backing) | `56 / 0 / none` | `16.53 – 16.81 / 16.78 – 17.18` | `11.46 – 11.71 / 11.87 – 12.61` | `2.22 – 2.60` | `9.4 – 24.5` | `111.8 – 161.5` | `7.8 – 9.6` | `0` |

---

## 5. Recommendation (Evidence-Based)
- **Measured Winner for Flat-Backed Dynamic Rows: `native_live` (`wfrender native`).**  
  On this `#000000` + `#141416` brightness row, redrawing the flat background and rounded track live (`1,564 us`) is **`4.75×` faster than `lvgl_patch` (`7,428 us`)** and **`34%` faster than `native_hybrid` (`2,353 us`)** because OPI PSRAM `memcpy` (`42,640 B`) costs more than simple RGB565 span fills—while using **`0 B` extra cache memory**.
- **Boot Default:** Retained **`wfrender cached` (M2.1)** as boot default per M3 guardrail until you visually confirm `wfrender native` on a physical finger swipe.

---

## 6. Manual Test Sequence & Rollback

```text
# 1. Confirm default & run isolated benchmark
wfrender status
wfrender benchmark

# 2. Test each mode with physical Home <-> Control Center swipes (after changing brightness in Settings)
wfrender lvgl     # Native LVGL control -> swipe Home <-> CC
wfrender native   # Native uncached brightness row -> swipe Home <-> CC, hold halfway, reverse, release
wfrender hybrid   # Cached static backing + dynamic row -> swipe Home <-> CC
wfrender status   # Confirm effective mode, route, row_backend, revs, hits/misses

# 3. Safe Rollback
wfrender cached   # Immediately restores M2.1 cached compositor (also boot default)
# Or git rollback: git checkout feat/60fps-m0-trace
```
