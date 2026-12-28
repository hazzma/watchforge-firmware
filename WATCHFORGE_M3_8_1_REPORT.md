# WatchForge M3.8.1 Report — Direct Async DMA Launcher Scrolling

- **Branch**: `feat/watchforge-native-graphics`
- **Source Baseline**: `d174512` (M3.8 pilot), `ec6fdfc` (M3.8 report), `8f9d8d2` (M3.7.4-rc1 integrated)
- **M3.8.1 Commit**: `4c6f33a` (`feat(m3.8.1): direct async DMA Launcher scrolling, sweep, scrollbar, and profiler fixes`)
- **Production Default**: `wflauncher off` (reverted to `off` after hardware tests)
- **Rollback Points Preserved**:
  - `backup-20261228-150938/app0.bin` (`WatchForge-M3.7.4-rc1`, `elf=431cbcb84fcda752`, `firmware.bin` SHA256 `348c57ad054ab8141e26ea323101279847462027c4490f68ea15897767c03202`)
  - M3.8 pilot commit `d174512` (`elf=ccb4204c287ae604`)

---

## 1. Key Changes in `4c6f33a`

1. **Profiler & Completion Accounting Fixes**:
   - `main/display_co5300.h/.c`: tracked `s_last_final_rid`, `s_last_final_done_us`, `s_last_final_dur_us` strictly when `tag->is_last_band && tag->is_last_chunk`; exposed `display_get_last_final_completion()`.
   - `main/wf_launcher_direct.h/.c`: added pure-C histogram scroll profiler (`wf_sp_tracker_t`, 1 ms bins `0..100+ ms`, exact `max_us`, `>25ms`, `>33ms`, `>250ms`, wrap-safe 32-bit deltas, `unchanged_cnt`, `missing_cnt`, pair reset on route/gesture change) — eliminates the old 64-sample cap.
   - Sequence-acked CLI commands: `wflauncher off|on|direct|sweep|status|rebuild` (`ack seq=<N> req= eff=`) and `wfscroll reset` (`ack seq=<N>`).
2. **Visual & Draw-Callback Fixes**:
   - Removed the white 30% `LV_STATE_PRESSED` fill overlay from `wflauncher_apply_visual_mode()` (eliminates grey pressed-card flash during drag).
   - Moved `wflauncher_measure_spec()` out of `LV_EVENT_DRAW_MAIN` (O(1) comparison against pre-captured `s_wf_lc_snap_spec`) and deferred fallback restoration via `s_wf_lc_pending_fallback` outside draw.
3. **Direct Vertical Scroll Compositor (`wflauncher direct` & `wflauncher sweep`)**:
   - Reuses the existing `410 × 954` PSRAM surface (`782,280 B`, built once in `62.9 ms`) and the **exact same alternating double-buffered async DMA band compositor** (`buf1`/`buf2`, 1 fresh TE wait per frame, compose N+1 overlapped with DMA N, final drain before handoff, `WF_NON_LVGL_RID`).
   - Added `wf_lc_draw_scrollbar()` drawing the 4 px orange scrollbar (`#FF4F00` on `#2C2C30` track) directly into each band.
   - Pure-C `wf_ld_t` gesture/inertia engine: vertical claim (`>= 10 px`), horizontal yield (`>= 12 px`), elastic overscroll, exponential coast, **re-touch during coast stops motion without opening an app**, clean cancel/clamp/sync on app/overlay/mode/sleep/wake.

---

## 2. Host Tests & Dual-Env Builds

- **Host Suites (`tests/run_host_tests.py`)**: **11 / 11 PASS** (including new `tests/test_wf_launcher_direct.c`).
- **PlatformIO Dual-Env Build**:
| Environment | Status | Duration | RAM | Flash | `firmware.bin` SHA256 |
| --- | --- | --- | --- | --- | --- |
| `esp32s3_n16r8` | SUCCESS | `07:03` | `62,224 / 327,680` (`19.0%`) | `2,955,635 / 8,388,608` (`35.2%`) | `C56935602734D5D8D982F2F9F3117DD3FF69892DAD4C9D53F7C22D4B71F9920C` |
| `esp32s3_n16r8_trace` | SUCCESS | `06:36` | `63,280 / 327,680` (`19.3%`) | `2,958,815 / 8,388,608` (`35.3%`) | `25A37EEDF8DABDCB26C41DCE25E57A936FED41965102423555819CD287F34692` |
- **Flashed Device Identity (`COM24`)**: `app=m0-baseline-19-gec6fdfc-dirty` / `elf=44b33b1110b5ca82`

---

## 3. Hardware Benchmark Results (`COM24`, Normal Build)

### A. Deterministic Transport Sweep (`wflauncher sweep`, `0 → 452 → 0 px`)
```
[WFLAUNCHER] built 410x954 max_y=452 (782280 B PSRAM) in 62937us gen=1
[WFLAUNCHER SWEEP] n=114 max_y=452 dur=1898ms fps=60.1 inter=16500/16500/17128us f2l=12024/12185us >25ms=0 skip=0 te=3427us ov=6331us gap_max=64us fault=0
```
- **Sustained `60.1 FPS`**, `inter = 16.50 / 16.50 / 17.13 ms`, `f2l = 12.02 / 12.19 ms`, **`>25 ms = 0`**, **`skip = 0`**, **`fault = 0`**, **`overlap = 6.33 ms`**, **`gap_max = 64 µs`**.

### B. Real-Finger Comparison
| Route / Mode | `n` (drag / coast) | Drag `p50 / p95 / max` | Coast `p50 / p95 / max` | `>25 ms` (drag / coast) | `>250 ms` |
| --- | --- | --- | --- | --- | --- |
| **Launcher `live` (`M3.7.2` ref)** | `170` (`64 / 106`) | `33.31 / 37.32 / 116.90 ms` | `33.30 / 35.06 / 36.71 ms` | `167/170` (`98.2%`) | — |
| **Launcher `hosted` (`M3.8` ref)** | `341` (`132 / 209`) | `32.77 / 60.59 / 158.28 ms` | `32.97 / 34.48 / 52.83 ms` | `266/341` (`78.0%`) | — |
| **Launcher `direct` sweep (`M3.8.1`)** | `114` | **`16.50 / 16.50 / 17.13 ms`** | — | **`0/114` (`0.0%`)** | **`0`** |
| **Launcher `direct` finger (`M3.8.1`)** | `343` (`254 / 89`, `hits=474, fb=0, claims=17, yh=1, canc=0`) | **`16.50 / 33.50 / 66.57 ms`** | **`16.50 / 16.50 / 33.26 ms`** | **`18/254` (`7.1%`) / `1/89` (`1.1%`)** | **`0`** |
| **Widgets `live` (untouched, same run)** | `530` (`278 / 252`) | `31.41 / 37.28 / 135.52 ms` | `33.02 / 34.58 / 35.96 ms` | `437/530` (`82.5%`) | — |

### C. Stability & Side-Effect Checks
- `wdt_pm: none`, `tx_pm: fault=0`, `ui: stack_min_bytes=8044`, `mem: int_min=22,972 B, dma_max=13,312 B, psram_free=5,421,644 B`.
- Horizontal swipe cadence preserved: `last_drag: inter=16.62/16.70ms, f2l=12.09/12.12ms, gap=59us, skip=0, fb=none`.
- User qualitative verdict: *"yg di app nya cukup ok lmyn smooth. di yg page kananya yg ada health nya kacau sih"* — matches the exact data (**Launcher `direct` doubled from 30→60 FPS**, while **Widgets [Health] remains live LVGL ~30 FPS** as scoped).

---

## 4. Remaining Untested Cases & Next Candidate
- **Pending / Manual Sequence** (all on `4c6f33a` via `wflauncher off|on|direct`):
  - Same-build controlled `off` vs `on` vs `direct` 10-run sweep (user's `direct` test already recorded `claims=17`, `254` drag + `89` coast frames; `off` and `on` on `4c6f33a` still pending).
  - Verify re-touch during coast (`stops=0` in this run), intentional app tap after fling, `80% -> 66%` brightness first-visible check, and AOD wake during fling.
  - Visual edge-scan tear confirmation in both directions on high-contrast content.
- **Next High-Value Candidate**: Extend the same **direct async DMA band compositor** to **`Widgets` (Health)** (which the user specifically called out as rough at `31.4–33.0 ms`, `437/530 > 25 ms`), then `Notifications` with per-item invalidation.

---

## 5. Rollback Instructions
1. **Runtime (already set)**: `wflauncher off`
2. **Firmware rollback to `WatchForge-M3.7.4-rc1` (`elf=431cbcb84fcda752`)**:
   ```powershell
   $py = "$env:USERPROFILE\.platformio\penv\Scripts\python.exe"
   Set-Location "C:\Users\hanse\.gemini\antigravity\brain\adc252b9-71c7-4b61-b96c-ef1d8ebdaf3a\scratch\m374_recovery\WatchForge_Recovery"
   & $py .\recover.py --port COM24 --restore .\backup-20261228-150938
   ```
   *(Enter ROM mode first via `esptool --before default_reset --after no_reset chip_id` or physical `BOOT + EN`.)*
