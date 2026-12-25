# WATCHFORGE M0 BASELINE — Frame Boundary Instrumentation & Runbook

> **Branch:** `feat/60fps-m0-trace`  
> **Return Point (Pre-M0 Tag):** `pre-m0-baseline` (commit `648d02c` on `feat/v2-low-power-firmware`)  
> **Hardware Board Status:** **MEASURED ON `COM24`** (`2026-12-25`, `ls off`, `on`, `timeout 60`, BLE connected)

---

## 1. Return Point & Git Safety
To revert all M0 changes at any time:
```bash
git checkout pre-m0-baseline
# or: git checkout feat/v2-low-power-firmware
```

## 2. Modified & Created Files
- **Created:**
  - `main/wf_frame_trace.h` / `main/wf_frame_trace.c` — Portable, host-testable M0 frame accounting (`WF_FRAME_TRACE`, default `0`), TE period/gap tracking, percentile summarization (`p50/p95/p99/max`), and PSRAM-backed record storage (`WF_TRACE_MAX_RECORDS = 512`).
  - `tests/test_wf_trace.c` — Synthetic host unit test suite.
  - `WATCHFORGE_M0_BASELINE.md` — This baseline & runbook.
- **Modified:**
  - `platformio.ini` — Added `[env:esp32s3_n16r8_trace]` extending `esp32s3_n16r8` with `-D WF_FRAME_TRACE=1`.
  - `main/CMakeLists.txt` — Registered `wf_frame_trace.c`.
  - `main/display_co5300.h` / `main/display_co5300.c` — Added spinlock-protected TE sequence + timestamp snapshot (`display_get_te_snapshot`), `display_get_spi_freq_khz()`, immutable `s_async_tag_pool[4]` correlation through `spi_device_get_trans_result()`, and ISR completion timestamping in `spi_post_transfer_cb`.
  - `main/ui_integration.h` / `main/ui_integration.c` — Wired `disp_drv.render_start_cb`, `lv_disp_flush_is_last(drv)` snapshot before `lv_disp_flush_ready()`, PSRAM trace buffer allocation, and `lvgl_task`-serialized workloads (`idle`, `sweep`, `lower`, `multi`, `dump`).
  - `main/diag_cli.c` — Added opt-in `wftrace <idle|sweep|lower|multi|dump|status>` CLI command.

---

## 3. Build & Synthetic Test Verification

### Build Matrix (PlatformIO + ESP-IDF 6.0.1 + LVGL 8.4.0)
| Environment | Command | Status | Static RAM | Flash (`firmware.bin`) |
| --- | --- | --- | --- | --- |
| `esp32s3_n16r8` (`WF_FRAME_TRACE=0`) | `pio run -e esp32s3_n16r8` | **SUCCESS** | `16.0%` (`52,496 B`) | `34.6%` (`2,904,447 B`) |
| `esp32s3_n16r8_trace` (`WF_FRAME_TRACE=1`) | `pio run -e esp32s3_n16r8_trace` | **SUCCESS** | `16.2%` (`53,072 B`, +576 B) | `34.6%` (`2,904,735 B`, +288 B) |

### Host Synthetic Frame Accounting Test
- **Command:** `gcc -std=c11 -O2 -Wall -Wextra -Werror main/wf_frame_trace.c tests/test_wf_trace.c -o tests/test_wf_trace.exe && ./tests/test_wf_trace.exe`
- **Result:** `PASS: M0 synthetic frame accounting tests (multi-slice, nonzero y1, repeated y0, async post-handler, timeout, 32-bit wrap, drop)`
- **Covered Cases:**
  1. 8-band full-screen refresh where final SPI completion arrives asynchronously after `wf_trace_on_render_end()` (`completed_refreshes` increments only on final band's final chunk).
  2. Nonzero first-row partial update (`y=360..440`) counted under `partial_refreshes`, not `full_refreshes`.
  3. Repeated `y==0` across 2 disjoint bands (`y0_flush_count` increments twice, `completed_refreshes` increments once).
  4. Timeout/error propagation (`failed_refreshes=1`, `timeout_count=1`, `completed_refreshes` unchanged).
  5. 32-bit microsecond timestamp wrap (`0xFFFFFF00` -> `0x00001000` = `0x1100` us).
  6. Buffer capacity exhaustion (`dropped_records` incremented without memory corruption).

---

## 4. Board Runbook (Pending Hardware Execution)
1. Flash trace build:
   ```powershell
   esptool.py --chip esp32s3 --port COM24 --baud 460800 write_flash 0x10000 .pio/build/esp32s3_n16r8_trace/firmware.bin
   ```
2. Open serial at `115200` baud and run each workload under **BLE Idle**, **BLE Connected**, and **Wi-Fi Scan** (`wifi on` / scan):
   - `wftrace idle` (3 s unchanged Home screen — verifies 0 refreshes)
   - `wftrace sweep` (4 s continuous Home `(1,1)` <-> Widgets `(2,1)` sweep)
   - `wftrace lower` (60 lower-screen partial invalidations `y=360..440`)
   - `wftrace multi` (60 multi-area disjoint invalidations)
   - `wftrace dump` (prints `LVGL` / `lv_conf.h` audit, actual buffer lines, `spi_device_get_actual_freq()`, DMA/PSRAM heap minima, and all workload summaries)
3. **Live Board Results (`COM24`, `2026-12-25`):**
   - **Config & Memory:** `Res=410x502 | LVGL=8.4.0 | 16_SWAP=1 | LV_MEM_CUSTOM=1 | SNAPSHOT=1 | BufLines=80 | SPI=80000 kHz`
   - **Heap:** `Internal Free=31,340 B (Min=27,136 B, MaxBlk=17,408 B) | DMA Free=23,608 B (MaxBlk=17,408 B) | PSRAM Free=8,322,240 B (Min=8,318,076 B, MaxBlk=8,257,536 B)`
   - **TE Period (GPIO 21):** `16,648 us` (`60.07 Hz`, `min=16,619 us`, `max=16,673 us`)

| Workload | Duration | Started / Done / Fail | Full / Part / y0 | Bands / Pixels | Tagged FPS | Inter-Done p50 / p95 / Max (us) | Render-to-Done p50 / p95 / Max (us) | Est. Handler Residual Avg |
| --- | ---: | --- | --- | --- | ---: | --- | --- | ---: |
| `idle` (3s) | `3000.0 ms` | `3 / 3 / 0` | `0 / 3 / 0` | `15 / 191,748` | `1.00 FPS` | `999,549 / 999,549 / 1,000,082` | `14,557 / 14,557 / 14,637` | `13,324 us` |
| `sweep` (4s, Home↔Widgets) | `4015.4 ms` | `126 / 126 / 0` | `126 / 0 / 126` | `882 / 25,933,320` | **`31.38 FPS`** | `32,678 / 38,743 / 45,940` | **`32,679 / 38,553 / 45,881`** | **`25,456 us`** |
| `lower` (60x + touch) | `806.1 ms` | `60 / 60 / 0` | `19 / 41 / 19` | `215 / 5,272,190` | `74.43 FPS` | `5,857 / 33,263 / 40,241` | `5,315 / 33,268 / 39,221` | `10,650 us` |
| `multi` (60x + touch) | `856.4 ms` | `60 / 60 / 0` | `20 / 40 / 20` | `220 / 4,899,760` | `70.06 FPS` | `5,274 / 33,310 / 38,503` | `4,548 / 33,232 / 38,031` | `11,587 us` |

   - **Key M0 Findings:**
     1. `y1 == 0` old counter missed all 3 clock-tick refreshes in `idle` (`y0=0`), whereas M0 caught all 3.
     2. In `sweep`, all 126 frames reconciled cleanly (`fail=0`, `drop=0`, `tmo=0`), running at **`31.38 FPS`** (`r2d p50 = 32.68 ms`, ~2 TE periods) driven by **`25.46 ms`** average LVGL CPU render time (`dma_span = 10.92 ms/frame`).
     3. Partial updates (`lower`/`multi`) complete in **`4.5–5.3 ms` (p50)**, well inside the 16.67 ms budget.

---

## 5. Transfer Ownership Hazards Identified for M1
1. **Premature `lv_disp_flush_ready(drv)` (`main/ui_integration.c`):** `my_disp_flush()` calls `lv_disp_flush_ready(drv)` immediately after `spi_device_queue_trans()`, relying on double-buffer alternation and a later `display_wait_flush_done()` at the start of the *next* slice. M1 should move buffer readiness to confirmed completion (`wait_cb` + end-of-refresh drain).
2. **Timeout State Clearing Without Reaping (`main/display_co5300.c:120-138`):** If `spi_device_get_trans_result()` times out, `s_in_flight_chunks` was previously reset to `0` while DMA/SPI hardware might still hold the buffer. M1 needs explicit buffer state tracking (`FREE -> FILLING -> QUEUED -> FREE`) and safe fault recovery.
3. **Shared `s_async_trans_pool[4]`:** Currently sized for 1 band (`<= 128 KB`). M1 must reject oversized transfers before `CS_LOW()` and guarantee descriptors remain immutable until `spi_device_get_trans_result()` returns.
4. **Next Experiment (Justified by M0):** Flash `esp32s3_n16r8_trace`, capture `wftrace dump` across BLE Idle / Connected / Wi-Fi Scan, and use the tagged completion FPS & TE period data to gate **M1** (SPI2 driver ownership refactor).
