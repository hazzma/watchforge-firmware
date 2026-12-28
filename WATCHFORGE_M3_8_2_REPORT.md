# WatchForge M3.8.2 Report — Reliable Launcher Handoff & Opt-In Widgets Direct Scroll

- **Branch**: `feat/watchforge-native-graphics`
- **Commits (strictly separate & reversible)**:
  - **Part A (`f4a3464`)**: `fix(m3.8.2-a): fix nonrecursive mutex, cancel direct on panel transition, track presented_y and unify histogram profiler`
  - **Part B (`88af652`)**: `feat(m3.8.2-b): extract shared vscroll compositor and add opt-in Widgets direct scroll pilot`
- **Production Defaults**: `wflauncher off`, `wfwidgets off` (both restored to `off` after testing via `ack seq=2`).
- **Rollback Points Preserved**:
  - `backup-20261228-150938/app0.bin` (`WatchForge-M3.7.4-rc1`, `elf=431cbcb84fcda752`)
  - M3.8.1 commit `4c6f33a` (`elf=44b33b1110b5ca82`)

---

## 1. Host Tests & Dual-Env Build

- **Host Suites (`tests/run_host_tests.py`)**: **11 / 11 PASS** (both after Commit A `f4a3464` and Commit B `88af652`).
- **PlatformIO Dual-Env Build (`88af652`)**:
| Environment | Status | Duration | RAM | Flash | `firmware.bin` SHA256 |
| --- | --- | --- | --- | --- | --- |
| `esp32s3_n16r8` | SUCCESS | `40.71s` | `66,816 / 327,680` (`20.4%`) | `2,963,015 / 8,388,608` (`35.3%`) | `195881FA2E3E08F90AEE011192587C09991A8076FDDC737220830A0790EE8320` |
| `esp32s3_n16r8_trace` | SUCCESS | `38.01s` | `67,872 / 327,680` (`20.7%`) | `2,965,963 / 8,388,608` (`35.4%`) | `C96F05A2AB5A1966BF5BF13701676BD8D71E73D1CB99BC6657B04683441119A2` |
- **Flashed Device Identity (`COM24`)**: `app=m0-baseline-19-gec6fdfc-dirty` / `elf=bc9e808c9373c0e3`

---

## 2. Part A Fixes (`f4a3464`)

1. **Nonrecursive `lvgl_mutex` fix**: split `wflauncher_cancel_direct_locked()` (caller already holds `lvgl_mutex`) from `wflauncher_cancel_direct()`. Mode changes check `display_wait_flush_done()` before changing or acking; on drain/lock failure, `s_wf_lc_req` is preserved and retried safely.
2. **Transition safety**: `panel_execute()` now explicitly cancels direct vertical motion (`HOLDING`, `DRAGGING`, `COASTING`) before sleep/AOD/wake transitions.
3. **`presented_y` separation & failure counters**: `wf_ld_mark_presented()` advances `presented_y` only after full blit + submit + final drain success; separate counters for `blit_fails`, `te_timeouts`, `submit_fails`, `drain_fails`, and `stale_completions`; real `touch_age_us` measured from `sample_ts_us`.
4. **Unified final-band profiler**: `s_wf_scr_prof[4]` (`wf_sp_tracker_t` 1 ms histogram, no 64-sample cap, `p50/p95/p99/max`, `>25ms`, `>33ms`, `>250ms`, `unch`, `miss`) across all 4 routes using `display_get_last_final_completion()`.

---

## 3. Part B Shared Compositor & Widgets Pilot (`88af652`)

- Extracted shared `wf_vscroll_render_direct_frame()` reusing `buf1`/`buf2`, single display owner, 1 fresh TE per frame, CPU/DMA overlap, live orange scrollbar (`wf_lc_draw_scrollbar()`), skipping static decorative right-edge scrollbar rects during `Widgets` capture.
- Independent `wfwidgets off|direct|status|sweep|rebuild` (default `off`) tied to `s_wfs_tile_dep_rev[WFS_TILE_WIDGETS]` — stale `Widgets` cache rebuilds cleanly outside motion (`gen=15` observed live during testing) and falls back to live LVGL whenever stale/unready.

---

## 4. Hardware Verification Results (`COM24`, `elf=bc9e808c9373c0e3`)

### A. Deterministic Sweeps (Both Caches Resident: `psram_free = 4,636,348 B`)
| Route | `n` | `dur` | `fps` | `inter p50 / p95 / max` | `f2l avg / max` | `>25 ms` | `skip` | `ov` | `gap_max` | `fault` |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| **Launcher** (`410×954`, `782,280 B`, build `63.3 ms`) | `114` | `1,935 ms` | **`58.9`** | `16.50 / 18.50 / 28.69 ms` | `12.07 / 15.67 ms` | `2` | `2` | `6.41 ms` | `1,194 µs` | **`0`** |
| **Widgets** (`410×954`, `782,280 B`, build `58.4 ms`) | `114` | `1,941 ms` | **`58.7`** | `16.50 / 16.50 / 27.91 ms` | `12.04 / 16.08 ms` | `2` | `2` | `6.39 ms` | `922 µs` | **`0`** |

### B. Real-Finger Direct Results (`fail(b=0, te=0, sub=0, drn=0, st=0)` on BOTH)
| Route / Mode | `n` (drag / coast) | Drag `p50 / p95 / p99 / max` | Coast `p50 / p95 / p99 / max` | `>25 ms` | `>250 ms` | Touch Age |
| --- | --- | --- | --- | --- | --- | --- |
| **Launcher `live` (`M3.7.2` ref)** | `170` (`64 / 106`) | `33.31 / 37.32 / — / 116.90 ms` | `33.30 / 35.06 / — / 36.71 ms` | `167/170` (`98.2%`) | — | `37–41 ms` |
| **Launcher `direct` (`M3.8.2`)** | `91` (`38 / 53`, `claims=6, yh=2, hits=211`) | **`16.50 / 16.50 / 17.50 / 17.10 ms`** | **`16.50 / 16.50 / 33.50 / 33.36 ms`** | **`0/38` (`0.0%`) / `1/53` (`1.9%`)** | **`0`** | **`7.81 ms`** |
| **Widgets `live` (`M3.8.1` ref)** | `530` (`278 / 252`) | `31.41 / 37.28 / — / 135.52 ms` | `33.02 / 34.58 / — / 35.96 ms` | `437/530` (`82.5%`) | — | `32–43 ms` |
| **Widgets `direct` (`M3.8.2`)** | `229` (`136 / 93`, `claims=11, stops=2, yh=2, hits=356, gen=15`) | **`16.50 / 33.50 / 49.50 / 49.96 ms`** | **`16.50 / 16.50 / 49.50 / 49.65 ms`** | **`9/136` (`6.6%`) / `2/93` (`2.2%`)** | **`0`** | **`7.47 ms`** |

- **Stability**: `wdt_pm: none`, `tx_pm: fault=0`, `stack_min_bytes=7,756`, `mem: int_min=18,380 B, dma_max=9,216 B, psram_free=4,633,988 B`.
- **Horizontal swipe preserved**: `inter=16.56 / 16.78 ms`, `f2l=11.97 / 12.16 ms`, `gap=51 µs`, `skip=0`, `fb=none`.
- **User qualitative feedback**: *"jauh lebih bagus"*.

---

## 5. Pending / Untested Cases & Next Candidate
- **Pending**:
  - Formal 10-run same-binary `off` vs `direct` comparison table with varied order and cold launch reported separately.
  - Physical check of `80% -> 66%` first-visible brightness on Control Center, AOD wake during active fling, forced OOM injection on watch, and Linux ASan/UBSan run (no Linux toolchain on Windows host).
  - Unplugged Light Sleep ON battery trials (`DEV MODE` OFF).
- **Note**: In `wfscroll status`, `unch=446/533/464` reflects stationary LVGL handler polls accurately separated from moved frames.
- **Next Candidate**: `Notifications` with per-item invalidation (once ready).

---

## 6. Rollback Instructions
1. **Runtime (already applied)**: `wflauncher off` and `wfwidgets off`.
2. **Firmware rollback to `WatchForge-M3.7.4-rc1` (`elf=431cbcb84fcda752`)**:
   ```powershell
   $py = "$env:USERPROFILE\.platformio\penv\Scripts\python.exe"
   Set-Location "C:\Users\hanse\.gemini\antigravity\brain\adc252b9-71c7-4b61-b96c-ef1d8ebdaf3a\scratch\m374_recovery\WatchForge_Recovery"
   & $py .\recover.py --port COM24 --restore .\backup-20261228-150938
   ```
