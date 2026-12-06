# ESP32-S3 AMOLED High-FPS Optimization Report & Blueprint (`v1-optimization-high-fps`)

> **Target Hardware:** ESP32-S3 N16R8 (Xtensa LX7 Dual-Core @ 240 MHz, 320 KB Internal SRAM, 8 MB OPI PSRAM @ 80 MHz, 16 MB Flash, no 2D GPU/PPA)  
> **Display / Touch:** CO5300 410×502 AMOLED (QSPI @ 80 MHz, async DMA `queue_size=8`, `MAX_DMA_CHUNK=32000`, Hardware TE V-Sync on GPIO 21 @ 60 Hz) + CST9217 (`I2C_MASTER_FREQ_HZ 100000`)  
> **UI Target:** 11-screen CMF Watch Pro OS (`LVGL_ONLINE_HK` -> `CMF_WATCH_PRO_OS_TEMPLATE`)  
> **Branch / Checkpoint:** `v1-optimization-high-fps`

---

## 1. Executive Summary

At the start of this optimization pass, the QSPI display bus was **not** the bottleneck: full-screen 410×502 QSPI DMA transfer already completed in **10.93 ms** (`94.2%` theoretical line rate efficiency) with only **0.28 ms** buffer ownership wait. **91.4% (`45.90 ms`)** of every frame was spent inside LVGL v8 software CPU rendering (`11.7 - 18.2 FPS` during full-screen 2-tile swipes).

Through 4 controlled hardware-in-the-loop (`COM24`, `N = 500` frames) experiments, we reduced LVGL CPU render time by **40.5%** (`45.90 ms` ➔ `27.32 ms`) and total frame time by **36.1%** (`50.24 ms` ➔ `32.12 ms`), pushing full-screen 2-tile swipe performance to **`16.6 - 26.3 FPS`** with **`0.0 FPS / 0% CPU`** during idle.

---

## 2. Measured Benchmark Progression (`COM24`, `N = 500` Swipe Frames)

| Stage | Configuration | LVGL CPU Render | TE Sync Wait | Total Frame (`FRAME END`) | Real Flush FPS (Swipe) | Idle FPS / CPU |
| --- | --- | --- | --- | --- | --- | --- |
| **Baseline** (`task-481`) | `LV_USE_LOG=1`, shadowed `lv_conf.h` (no `IRAM_ATTR`), 60-line DMA | `45.90 ms` (91.4%)<br>`[min: 7.50, max: 67.19, std: 10.20]` | `3.08 ms` (6.1%) | `50.24 ms` | `11.7 - 18.2 FPS` | `0.0 FPS / 0%` |
| **Exp 1** (`task-686`) | `LV_MEM_CUSTOM 0` (64 KB Internal SRAM TLSF) + 24-line DMA | — | — | — | `11.4 - 15.2 FPS` *(regressed)* | `0.0 - 29.0 FPS` |
| **Exp 2** (`task-706`) | Active `components/lvgl/src/lv_conf.h` fixed (`IRAM_ATTR`, `LV_USE_LOG 0`, `LV_MEM_CUSTOM 1`) + 64-line DMA | `33.83 ms` (87.8%)<br>`(-26.3% vs Baseline)` | `3.63 ms` (9.4%) | `38.54 ms`<br>`(-23.3%)` | `13.9 - 21.8 FPS` | `0.0 - 29.0 FPS` |
| **Exp 3** (`task-733`) | Exp 2 + `border_width = 0` on cards (eliminated 45 double-mask borders) | `30.08 ms` (86.9%)<br>`(-11.1% vs Exp 2)` | `3.48 ms` (10.0%) | `34.61 ms`<br>`(-10.2%)` | `15.6 - 24.7 FPS` | `0.0 FPS / 0%` |
| **Exp 4** (`task-761`) | Exp 3 + `map_normal` in `IRAM_ATTR` + card `radius = 14px` | **`27.32 ms` (85.0%)**<br>**`(-40.5% vs Baseline)`** | `3.72 ms` (11.6%) | **`32.12 ms`**<br>**`(-36.1%)`** | **`16.6 - 26.3 FPS`** | **`0.0 FPS / 0%`** |

### Final Timeline Budget Breakdown (Exp 4, `N = 500` frames)
- **LVGL handler / render CPU:** `27.32 ms` (`85.0%`, `min: 0.00`, `max: 36.67`, `std: 5.32`)
- **Hardware TE sync wait:** `3.72 ms` (`11.6%`, `min: 0.00`, `max: 10.59`, `std: 3.25`)
- **Flush submission / cmd setup:** `0.55 ms` (`1.7%`, `0x2A/0x2B/0x2C`)
- **Queue blocking / wait space:** `0.30 ms` (`0.9%`)
- **Buffer ownership wait:** `0.23 ms` (`0.7%`)
- **FRAME END (RECONCILED TOTAL):** `32.12 ms` (`100.0%`)
- **Concurrent Hardware QSPI DMA Transfer:** `10.78 ms` full frame (`95.5%` bus efficiency)
- **Free Internal SRAM / DMA Heap:** `27 KB / 20 KB`

---

## 3. Root Causes Found & Exact Fixes

### 3.1 Shadowed `lv_conf.h` (4 Duplicate Headers)
- **Finding:** The firmware repository had 4 copies of `lv_conf.h`:
  - `main/lv_conf.h`
  - `components/lv_conf.h`
  - `components/lvgl/lv_conf.h`
  - `components/lvgl/src/lv_conf.h`
- Because `components/lvgl/src/lv_conf_internal.h` executes `#include "lv_conf.h"` from `components/lvgl/src/`, the compiler **always** included `components/lvgl/src/lv_conf.h` first, completely ignoring edits in `main/lv_conf.h` and `components/lv_conf.h`.
- Furthermore, PlatformIO's SCons object cache in `.pio/build/esp32s3_n16r8/components/lvgl/` did not automatically recompile LVGL `.c.o` files on header edits until `.pio/build/esp32s3_n16r8/components/lvgl` was removed.
- **Fix:** Synced `components/lvgl/src/lv_conf.h` (and the other copies) with:
  - `#include "esp_attr.h"` and `#define LV_ATTRIBUTE_FAST_MEM IRAM_ATTR`
  - `#define LV_USE_LOG 0` (wrapping `LV_LOG_LEVEL` inside `#if LV_USE_LOG` to avoid `-Werror` redefinition against `lv_conf_internal.h:2517`)
  - Clean rebuild of `components/lvgl` reduced Flash by ~11 KB and cut CPU render time by **26.3%** (combined with 64-line DMA buffers).

### 3.2 Internal SRAM Trade-Off: DMA Draw Buffers > LVGL Object Heap
- **Finding:** Switching `LV_MEM_CUSTOM` to `0` (Internal SRAM TLSF heap):
  - At `32 KB`, `ui_init()` ran out of heap and panicked (`LoadProhibited` in `lv_obj_mark_layout_as_dirty` during `ui_scr_cmfpro_main_screen_init`).
  - At `64 KB`, static RAM usage increased to `121,136 bytes` (`37.0%`), starving contiguous Internal DMA SRAM so the double-buffer allocator fell back from `60 lines` to **`24 lines`** (`19,680 bytes × 2` = **21 bands per frame**). Traversing the widget tree 21 times per frame regressed FPS to `11.4 - 15.2 FPS`.
- **Fix:** Kept `LV_MEM_CUSTOM 1` (allocating LVGL object/style structs in 80 MHz Octal PSRAM) and set `#define LVGL_BUF_LINES 80` in `main/ui_integration.c`. Runtime allocation settled at **`64 lines`** (`52,480 bytes × 2` in Internal DMA SRAM = **8 bands per frame**), delivering a dramatic speedup over 24-line buffers.

### 3.3 `IRAM_ATTR` Placement & Section Conflict Rule
- **Finding:** Putting `LV_ATTRIBUTE_FAST_MEM` (`IRAM_ATTR`) on **both** a `static` forward declaration and its definition triggers GCC `-Werror=attributes` (`ignoring attribute 'section (".iram1.X")' because it conflicts with previous 'section (".iram1.Y")'`) because `IRAM_ATTR` uses `__COUNTER__`.
- **Fix:** Keep `/* LV_ATTRIBUTE_FAST_MEM */` commented on prototypes and enable `LV_ATTRIBUTE_FAST_MEM` **only on the function definitions** (`fill_normal` and `map_normal` in `components/lvgl/src/draw/sw/lv_draw_sw_blend.c`). Verified that `lv_draw_mask_apply`, `lv_draw_mask_radius`, `lv_color_fill`, `draw_letter_normal`, `lv_draw_sw_line`, and `lv_draw_sw_img_decoded` already carry `LV_ATTRIBUTE_FAST_MEM`.

### 3.4 Eliminating `draw_border()` Double-Mask Passes (`border_width = 0`)
- **Finding:** `main/ui/ui.c` had **45** `lv_obj_set_style_border_width(..., 1, LV_PART_MAIN)` calls on dark cards (`#141416` on `#000000`). In LVGL v8, a 1px rounded border creates **two** `lv_draw_mask_radius` masks (outer + inner) and scans the entire card bounding box per band.
- **Fix:** Set `border_width = 0` on cards in `main/ui/ui.c`. CPU render dropped from `33.83 ms` to `30.08 ms` (**-11.1%**).

### 3.5 Clamping Card Corner Radius (`radius = 14px`)
- **Finding:** `main/ui/ui.c` had **66** rounded objects with `radius` of `22`, `24`, or `999`. LVGL's `draw_bg()` computes `lv_draw_mask_radius` on `2 * rout` scanlines per object per band (e.g., 48 mask rows on a 100px card, or 100% of rows on 48px pills).
- **Fix:** Clamped large card/button radii (`22|24|999`) to `14` in `main/ui/ui.c`. CPU render dropped further from `30.08 ms` to **`27.32 ms`** (**-9.2%** more, **-40.5%** total vs baseline).

### 3.6 Dirty-Check Caching & Interactive Mode Restoration
- `main/ui_integration.c` uses dirty-check caching in `ui_update_time()`, `ui_update_battery()`, and `ui_update_health()` so idle seconds produce `0.0 FPS / 0% CPU` instead of redundant screen redraws.
- Restored `int diag_phase = 3;` in `main/ui_integration.c` for immediate interactive boot after benchmarking.

---

## 4. Hardware Ceiling & Recommendations for `LVGL_ONLINE_HK`

### Why Full-Screen Swipe Peaks at ~26 FPS on ESP32-S3
During a horizontal/vertical `lv_tileview` swipe, LVGL renders **2 full `410×502` tiles simultaneously** (~30–40 widgets × 8 bands, including 96px/72px/56px fonts and `lv_arc` widgets) on a single 240 MHz Xtensa LX7 core without a 2D hardware accelerator. Partial updates (clock ticks, button states, arc updates) already run comfortably within the 16.67 ms (60 Hz) budget.

### Blueprint to Bake This Recipe Permanently into `LVGL_ONLINE_HK`
1. **Exporter (`src/engine/codegen/widgetGenerator.js`):**
   - Enforce `border_width = 0` on solid dark cards over `#000000` (or when `borderColor` matches card tone).
   - Clamp card `borderRadius` to `<= 14` in performance mode to halve `lv_draw_mask_radius` rows.
   - Keep `LV_OPA_COVER` pre-baked colors, zero software shadows, `LV_OBJ_FLAG_EVENT_BUBBLE`, and transparent `tileview`/tile backgrounds.
2. **Firmware Template (`lv_conf.h` + `ui_integration.c`):**
   - Ship a **single** authoritative `lv_conf.h` with `LV_ATTRIBUTE_FAST_MEM IRAM_ATTR`, `LV_USE_LOG 0`, and `LV_MEM_CUSTOM 1` so Internal DMA SRAM holds 64+ line double buffers.
3. **UI/UX Design Guidelines for New Watch Faces:**
   - Keep `8–12` widgets per tile (instead of 20–30) to push full-screen swipes into `35–45+ FPS`.
   - Avoid full-screen bitmap wallpapers during swipe transitions; use pure `#000000` AMOLED black.
   - For complex static cards (gradients/borders), use `LVGL_ONLINE_HK`'s `TRUE_COLOR` RGB565 pre-baked `lv_img` path (`LV_OPA_COVER`) so rendering reduces to IRAM `map_normal` blit.
