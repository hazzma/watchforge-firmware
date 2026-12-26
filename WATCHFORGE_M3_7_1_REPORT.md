# WatchForge M3.7.1 Report — Restore 60 FPS Asynchronous DMA Pipeline

- **Branch**: `feat/watchforge-native-graphics`
- **Checkpoints**:
  - `e444e1e` — M1–M3 baseline (`feat(m1-m3)`)
  - `91352f1` — M3.7 checkpoint (`fix(m3.7): gesture eligibility, viewport scroll tracking, rev coherence, and SPI ownership safety`)
  - M3.7.1 commit — focused async DMA overlap restoration + ISR completion/overlap instrumentation + `WF_NON_LVGL_RID` flush guard
- **Flashed env**: `esp32s3_n16r8` on `COM24` (80 MHz QSPI, TE V-Sync active, `own=1`, default `wfrender cached`)
- **Immutable rules**: Preserved (`main.c` GPIO, `touch_cst9217.c`, BLE GATT UUIDs `0xFFE0`–`0xFFE4`, TE synchronization, 80 MHz SPI2 clock unchanged)

---

## 1. Root Cause & Exact Fix (`3 files, +136 / -23`)

Comparing `91352f1` (`M3.7`) against `e444e1e` (`M3`) confirmed that `wfs_render_band_frame()` in `main/ui_integration.c` had introduced a blocking `if (!display_wait_flush_done())` **immediately after** `display_draw_bitmap_async_tagged()` inside the band loop. That serialized CPU band composition and SPI DMA across all 7 bands, pushing `f2l` to `17.41 ms` (`> 16.67 ms` TE period) and collapsing cadence to `33.31 ms` (~30 Hz, `skip=7`).

### Execution Order Restored in `wfs_render_band_frame()`
1. Acquire free DMA buffer (`buf_id = b & 1`, wait only if `DISP_BUF_QUEUED`).
2. Compose current band (`wf_slide_band` + optional `wf_row_bright_render`) while DMA transmits band `b-1`.
3. Reap previous transfer (`if (b > 0) display_wait_flush_done()`) before issuing the next panel window (`0x2A/0x2B/0x2C`) or SPI transactions; record actual hardware ISR completion (`display_get_last_tx_completion()`), `prev_wait_us`, and exact CPU/DMA `overlap_us`.
4. Submit current band asynchronously (`display_draw_bitmap_async_tagged(..., WF_NON_LVGL_RID, ...)`).
5. Loop immediately to compose band `b+1` into the alternate free buffer.
6. Drain the final transfer after the loop and record `f_done` from the ISR completion timestamp (never queue-return time).

### Files Modified
- `main/display_co5300.h` / `main/display_co5300.c` (`+24/-1`):
  - Added `display_get_last_tx_completion(uint32_t *out_done_us, uint32_t *out_dur_us)` backed by `spi_post_transfer_cb()` ISR timestamps (`s_last_tx_valid` cleared on submit, set on `tag->is_last_chunk` reap).
  - Added `WF_NON_LVGL_RID` (`0xFFFFFFFFU`) so compositor bands never invoke LVGL's `lv_disp_flush_ready(&disp_drv)`.
  - Added one-shot `ESP_LOGW(TAG, "TX reap fault: ...")` when `s_tx_faulted` transitions `false -> true`.
- `main/ui_integration.c` (`+112/-22`):
  - Removed the post-submit `display_wait_flush_done()` inside the band loop; drained any prior flush **before** `display_wait_fresh_te()`.
  - Added per-drag `[WFSWIPE][PIPE]` telemetry (`pre`, `pre_max`, `te`, `compose`, `prev_wait`, `overlap`, `dma_dur`, `true_gap_max`) and added `f2l p95` to `[WFSWIPE][DRAG]`.
  - Compositor submits with `WF_NON_LVGL_RID`; `my_disp_wait_cb()` yields `vTaskDelay(pdMS_TO_TICKS(1))` if `display_wait_flush_done()` returns `false`.

---

## 2. Hot-Path Audit

| Function | Blocking Ops Found | Verdict |
|---|---|---|
| `wfs_render_band_frame()` | Removed post-submit `display_wait_flush_done()`. Now only waits for prior transfer before Step 4 window cmds and drains once after loop. Pre-band `wfs_sync_tile_cache()` only fires when dirty/mismatch (~47–48 ms spike on those frames; see §6). | Fixed |
| `wfs_tile_needs_sync()` | Pure O(1) flags/scroll-Y check; zero locks, zero snapshots. | Clean |
| `wfs_sync_tile_cache()` | Calls `lv_snapshot_take_to_buf()` (~47–48 ms) only on dirty/rev/scroll mismatch. | Unchanged (remaining bottleneck) |
| `wf_slide_band()` | Bounded `memcpy` loops only (PSRAM -> Internal DMA SRAM). | Clean |
| `display_draw_bitmap_async_tagged()` | Short 1-1-1 polling window cmds (`0x2A/0x2B/0x2C`, ~30–60 µs) + O(1) tag scan + `spi_device_queue_trans(..., 50ms)`. | Clean |
| `display_wait_flush_done()` | Bounded 2×50 ms `spi_device_get_trans_result()` reap; preserves ownership on timeout/error. | Clean |

---

## 3. Before / After Hardware Comparison (`COM24`, 80 MHz QSPI)

| Metric | Target | M3 `cached` (prev) | M3.7 `cached` (regraded) | **M3.7.1 `cached`** (36 drags) | **M3.7.1 `native`** (34 drags) | **M3.7.1 `hybrid`** (25 drags) | **M3.7.1 `lvgl`** (12 drags) |
|---|---:|---:|---:|---:|---:|---:|---:|
| First swipe `inter` p50/p95 | ~16.65 / <18 ms | — | — | **16.58 / 16.71 ms** | **16.58 / 16.85 ms** | **16.62 / 16.73 ms** | 33.31 / 45.34 ms |
| First swipe `f2l` p50/p95/max | <12.5 / <15 ms | — | — | **11.43 / 11.47 / 11.49 ms** | **11.44 / 11.54 / 11.58 ms** | **11.43 / 11.50 / 11.56 ms** | — (LVGL live) |
| Warm `inter` p50 med | ~16.65 ms | 16.61 ms | 33.31 ms | **16.62 ms** | **16.62 ms** | **16.62 ms** | 33.74 ms |
| Warm `inter` p95 med (max) | <18 ms | — | 33.48 ms | **16.76 ms (17.41 ms)** | **16.77 ms (49.89 ms\*)** | **16.73 ms (17.08 ms)** | 37.22 ms (46.59 ms) |
| Warm `f2l` p50 med | <12.5 ms | 11.31 ms | 17.41 ms | **11.44 ms** | **11.45 ms** | **11.45 ms** | — |
| Warm `f2l` p95 med (max) | <15 ms | — | 17.72 ms | **11.51 ms (11.60 ms)** | **11.53 ms (12.11 ms)** | **11.52 ms (13.83 ms)** | — |
| `age` med (clean drags) | <12 ms | — | 19.63 ms | **9.06 ms (max 10.66 ms)** | **9.10 ms** | **9.25 ms (max 9.82 ms)** | — |
| True `gap` med (max) | low µs | — | 1,245 µs | **45 µs (max 66 µs)** | **47 µs (CC: 443–594 µs)** | **58 µs (CC: 606–958 µs)** | — |
| `upd` med | ~50/s | — | 25.5/s | **48.4/s** | **48.5/s** | **47.3/s** | 27.5/s |
| `miss` / `rev_mismatch` | 0 / 0 | 0 | 0 / 0 | **0 / 0** | **0 / 0** | **0 / 0** | 0 / n/a |
| `skip` drags (`hits: skip`) | 0 | 0 | 7/8 | 7 drags: `(5,3),(7,3),(9,3),(11,3),(13,3),(15,3),(21,3)` | 3 drags: `(6,3),(8,3),(15,26\*)` | 3 drags: `(43,3),(53,3),(58,3)` | 0 (live) |

*\*Note: `native hits=15` was a long slow drag/hold (`n=112, hold=198`, `f2l=11.72/11.95/12.11 ms`, `age=8.31 ms`, `skip=26` from stationary holds).*

### CC-Row Subset (8 drags each)
- **`native` (`native_live`, direct DMA writes)**: `inter p50 = 16.62 ms`, `f2l p50/p95 = 11.63 / 11.86 ms`, `compose = 8.03 ms`, `overlap = 6.65 ms`, `gap med/max = 443 / 594 µs`.
- **`hybrid` (`native_hybrid`, PSRAM backing copy)**: `inter p50 = 16.66 ms`, `f2l p50/p95 = 11.71 / 12.02 ms`, `compose = 8.04 ms`, `overlap = 6.58 ms`, `gap med/max = 606 / 958 µs`.

---

## 4. CPU/DMA Overlap Evidence (Hardware ISR Completion Timestamps)

| Mode | `pre` med (max) | `te` med | `compose` med | `prev_wait` med | **`overlap` med** | `dma_dur` med | `true_gap` med |
|---|---:|---:|---:|---:|---:|---:|---:|
| **`cached`** | 40 µs (48,306 µs) | 4.31 ms | 7.41 ms | 4.12 ms | **6.16 ms (~83%)** | 10.85 ms | **45 µs** |
| **`native`** | 40 µs (47,968 µs) | 4.37 ms | 7.79 ms | 3.76 ms | **6.51 ms (~84%)** | 10.85 ms | **47 µs** |
| **`hybrid`** | 40 µs (47,972 µs) | 4.12 ms | 7.81 ms | 3.77 ms | **6.51 ms (~83%)** | 10.85 ms | **58 µs** |

DMA transfer duration matches physical 80 MHz QSPI efficiency (~10.85 ms vs 10.29 ms raw pixel wire time), with **>83% of CPU band composition hidden behind active DMA**.

---

## 5. Host Tests & Build Identities

### Host Tests (GCC C11 `-std=c11 -O2 -Wall -Wextra`)
- `tests/test_wf_trace.c`: **PASS** (`f2l_p50=1260 us, worst_gap=0 us, band_trunc=11`)
- `tests/test_wf_swipe.c`: **PASS**
- `tests/test_wf_graphics.c`: **PASS**
- `tests/test_wf_m37.c`: **PASS** (`eligibility`, `held redraw`, `10..100 slider knob`)

### PlatformIO Builds (ESP-IDF 6.0.1)
- `esp32s3_n16r8`: **SUCCESS** (`RAM 16.9%`, `55,312 / 327,680 B`, `Flash 34.9%`, `2,927,311 / 8,388,608 B`)
- `esp32s3_n16r8_trace`: **SUCCESS** (`RAM 17.2%`, `56,368 / 327,680 B`, `Flash 34.9%`, `2,930,639 / 8,388,608 B`)

---

## 6. Remaining / Unresolved Observations

1. **Freeze reported once during `hybrid` test (UNRESOLVED)**: After `hits=59` (`[TOUCH] PRESS at (258, 270)`), the watch froze halfway between Home and Widgets split top/bottom with zero panic/reboot on `COM24` (`CONFIG_ESP_TASK_WDT_CHECK_IDLE_TASK_CPU1` is disabled in `sdkconfig`). Added `WF_NON_LVGL_RID` flush-ready guard, one-shot `TX reap fault` logging, and `vTaskDelay(1)` on fault in `my_disp_wait_cb()`. Re-flash completed cleanly; monitor next extended stress test to confirm whether the freeze recurs.
2. **Pre-band full-tile snapshot spikes (`pre_max = 47–48 ms`, `skip=3`)**: Whenever a tile is marked dirty immediately before/during a drag, `wfs_render_band_frame()` runs a synchronous full `lv_snapshot_take_to_buf()` on frame 0 (`7/35` `cached`, `2/33` `native`, `3/24` `hybrid` drags). Subsequent frames within those drags still hit 16.6 ms / 11.4 ms.
3. **`hybrid` PSRAM backing copy slightly slower than `native`**: On CC row drags, `hybrid` gap (`606 / 958 µs`) exceeded `native` (`443 / 594 µs`) because reading the static row backing from PSRAM costs more bandwidth than direct fills into Internal DMA SRAM.
4. **Pending manual confirmations**: Visual `80% -> 66%` knob check, scrolled Notifications bottom offset, Settings return via Back/Home → immediate swipe, and a dedicated host fault-injection test for `display_co5300.c`.
