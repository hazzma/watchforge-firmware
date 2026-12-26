# WatchForge M3.7.2 Report

**Branch:** `feat/watchforge-native-graphics` (baseline `e4536bb` — M3.7.1)
**Device:** ESP32-S3 N16R8 (`COM24`, `410 x 502` CO5300 @ 80 MHz QSPI, TE enabled, BLE connected during runs)
**Date:** 2026-12-27

---

## 1. Commits (Separately Reviewable)

| Commit | Purpose | Key Files |
| --- | --- | --- |
| `d4ac2e4` | **Commit A — Driver Fix:** Single exactly-once LVGL flush acknowledgement obligation across partial submit, timeout, and late drain; CS/tag/buffer ownership guard; `tx_pm:` postmortem; production-linked fault-injection suite. | `main/display_co5300.h`, `main/display_co5300.c`, `main/ui_integration.c`, `tests/test_display_tx.c`, `tests/mock_esp/*` |
| `924f947` | **Commit B — Cache Diagnostics & Scroll Guard/Profiler:** Separate `claim`/`prep`/`warm` snapshot ring (`s_wfs_snap_log[16]`), scoped per-tile invalidation (`dep_rev`/`applied_rev`), shared `wfs_tile_needs_sync()`, `wf_scroll_guard` (150 ms settle), `wfscroll` CLI profiler with `250 ms` idle-gap filter. | `main/CMakeLists.txt`, `main/wf_scroll_guard.h/.c`, `tests/test_wf_scroll_guard.c`, `main/ui_integration.h/.c`, `main/diag_cli.c` |
| `d8d0d65` | **Safety Net:** 10s `lvgl_wdt` freeze auto-reboot with `RTC_NOINIT_ATTR` postmortem (`wdt_pm:`) + `rtctrace 249`; Core 0 physical emergency hard-reset combo (`BTN_5 + BTN_16` hold 3s, `rtctrace 250`). No GPIO pinout or `sdkconfig` changes. | `main/main.c`, `main/ui_integration.c` |
| `e1849a0` | **Stage Breadcrumbs:** `display_get_spi_stage()` + `lvgl_stage`, `band_idx`, `disp_px` persisted into `wdt_pm:` to pinpoint exact line of the `cs=0, in=0, q==r` compositor freeze. | `main/display_co5300.h`, `main/display_co5300.c`, `main/ui_integration.c` |

> **Immutable Rules Check:** Zero changes to GPIO pinouts (`main.c`), TE V-Sync, 80 MHz QSPI clock, `touch_cst9217.c`, BLE GATT UUIDs (`0xFFE0`–`0xFFE4`), Light Sleep policy, `cached` boot default, or all 4 render modes. `PROJECT_REVIEW.zip` and `tests/*.exe` are excluded from git.

---

## 2. Host Test Suites (All 6 PASS)

Compiled with MinGW `gcc -std=c11 -O2 -Wall -Wextra`:

| Test Suite | Result |
| --- | --- |
| `tests/test_wf_trace.c` | **PASS** (`f2l_p50=1260 us`, `worst_gap=0 us`, `band_trunc=11`) |
| `tests/test_wf_swipe.c` | **PASS** (5-tile 4-dir arbitration) |
| `tests/test_wf_graphics.c` | **PASS** (surface/stride, RGB565 BE/LE blend, clipping, band eq, hybrid cache) |
| `tests/test_wf_m37.c` | **PASS** (eligibility, held redraw, 10..100 slider knob) |
| `tests/test_display_tx.c` | **PASS** (normal, late, reject-first, partial immediate/late A+B, permanent timeout, compositor, recovery) — re-verified after `display_get_spi_stage()` |
| `tests/test_wf_scroll_guard.c` | **PASS** (child coast, re-touch, settle, reset, screen change) |

---

## 3. PlatformIO Build Results

At Commit B (`924f947`), zero new warnings (only pre-existing `main/diag_cli.c:323: task_state_str` unused warning):

| Environment | Status | Duration | RAM | Flash |
| --- | --- | --- | --- | --- |
| `esp32s3_n16r8` | **SUCCESS** | `00:06:24.913` | `18.5%` (`60,480 / 327,680 B`) | `35.0%` (`2,933,059 / 8,388,608 B`) |
| `esp32s3_n16r8_trace` | **SUCCESS** | `00:32:29.133` | `18.8%` (`61,536 / 327,680 B`) | `35.0%` (`2,936,123 / 8,388,608 B`) |

Incremental build at `d8d0d65` (`esp32s3_n16r8`): **SUCCESS** (`57.32s` incl. flash), RAM `18.5%` (`60,512 B`), Flash `35.0%` (`2,934,067 B`).

Runtime heap (`COM24`, BLE connected): `Internal Free ~16,980–17,088 B (Min 12,784–12,856 B)`, `DMA Free ~9,248–9,356 B (largest 4,864 B)`, `PSRAM Free ~6,189,556–6,190,556 B`.

---

## 4. Hardware Validation Results (`COM24`, BLE Connected, `ls off`)

### 4.1 Vertical Scroll A/B (`nowarm=0` vs `nowarm=1`)

| Owner | Mode | `n` (`drag`/`coast`) | `>25ms` | `>33ms` | `drag p50/p95/max` | `coast p50/p95/max` |
| --- | --- | --- | --- | --- | --- | --- |
| `Widgets` | `nowarm=0` (`wf_scroll_guard` ON) | `168` (`66`/`102`) | `136` | `62` | `32.91 / 51.28 / 205.54 ms` | `31.65 / 34.21 / 36.41 ms` |
| `Widgets` | `nowarm=1` (idle warm OFF) | `114` (`50`/`64`) | `89` | `39` | `31.47 / 34.74 / 99.02 ms` | `32.41 / 34.90 / 35.30 ms` |
| `Launcher` | `nowarm=0` (`wf_scroll_guard` ON) | `170` (`64`/`106`) | `167` | `104` | `33.31 / 37.32 / 116.90 ms` | `33.30 / 35.06 / 36.71 ms` |
| `Launcher` | `nowarm=1` (idle warm OFF) | `175` (`78`/`97`) | `166` | `87` | `33.17 / 35.38 / 119.00 ms` | `32.99 / 34.98 / 35.71 ms` |
| `Notif` | both | `0` | — | — | — | — *(empty list during test)* |
| `App` | both | `0` | — | — | — | — *(no scrollable screen delta)* |

**Conclusion:** `wf_scroll_guard` blocked **`398` idle warm checks** in Batch 1 (and **`841` cumulative** by Batch 2). `Widgets` (`dep=299`) and `Launcher` (`dep=367`) were each snapshotted only **once** after scrolling settled (`gens=[30,2,2,1,4]`). Vertical scrolling median (~32–33 ms, `h=28–35 ms`, `te=5–10 ms`) is therefore **LVGL CPU+TE bound (~30 FPS)** rather than idle-warm interrupted. Note `Widgets drag p95/max` was lower in `nowarm=1` (`34.74/99.02 ms` vs `51.28/205.54 ms`), consistent with fewer gesture-edge collisions.

### 4.2 Cached Horizontal Swipes & Root Cause of `47–48 ms` Pauses

From 42 cached drags (`hits=42, miss=0, sync_fail=0, fb=none`):
- **Steady-state pipeline:** `inter = 16.54 / 16.71 / 16.71 ms`, `f2l = 11.42 / 11.47 / 11.51 ms`, `gap = 54 us`, `overlap = 6.29 ms`, `pre = 57 us (max 172 us)`, `skip = 0`.
- **Single-drag tail (`last_drag`):** `mot2band = 88.43 ms`, `rel2live = 128.73 ms` (caused by `claim` `t=1 scroll` = `36.48 ms` + `prep` `t=0 time` = `47.75 ms`).
- **Measured full snapshot costs:**
  - `t=0` (`HOME`): `46.0–49.7 ms`
  - `t=4` (`CC`): `37.6–38.5 ms`
  - `t=1` (`WIDGETS`): `35.8–37.2 ms`
  - `t=2` (`LAUNCHER`): `31.6–36.5 ms`
  - `t=3` (`NOTIF`): `22.4–22.7 ms`
- **Smoking gun:**
  - Scoped invalidation eliminated spurious rebuilds on `Widgets`/`Launcher`/`Notif`/`CC` (`gens=[11,1,1,1,1]` at boot).
  - **100% of the `47–48 ms` pauses** came from `ui_update_time()` calling `wfs_mark_tile_dirty(WFS_TILE_HOME, "time")` **every second**, triggering full Home snapshots even mid-drag (`f=2, 4, 5, 8, 9, 12`).
  - `lk = 0–3 us`, `dr = 0 us` across all logged snaps — zero mutex contention or drain stall.
- **Scrolled returns verified:** `hist` entries `#81–#83, #86` returned cleanly with `ok=1, sf=0, fb=none` across `sy=0/51`, `sy=51/0`, `sy=-11/0`.

---

## 5. Freeze Investigation — **CRITICAL EVIDENCE CAPTURED**

During Batch 3 (`cached` mode), a display freeze occurred **and `lvgl_wdt` automatically recovered the watch via `esp_restart()`**, preserving the postmortem in `RTC_NOINIT`:

```text
wdt_pm: count=1 age=11585ms m=1 st=4 0->4 owner=2 q=36957 r=36957 in=0 ack=0 fault=0 cs=0 cb=9500
rtctrace: [18] stage=25 @ 296031 ms -> [19] stage=249 @ 329909 ms
```

**What this proves:**
1. The freeze is **NOT** limited to `hybrid` mode — it occurred in **`cached` (`m=1`)** during **`WFS_SETTLING` (`st=4`)** on **`HOME -> CC` (`0->4`)**.
2. The freeze is **NOT** the `e4536bb` lost `lv_disp_flush_ready()` bug: **`q == r == 36957`**, **`in=0`**, **`ack=0`**, **`fault=0`** (every queued SPI chunk returned cleanly).
3. **`cs=0` while `in=0`, `q==r`, and `owner=2` (compositor)** narrows the hang to inside a `CS_LOW()` section in `main/display_co5300.c`:
   - `write_cmd*()` (`0x2A`/`0x2B`/`0x2C`) → `spi_device_polling_transmit()`, **or**
   - `display_draw_bitmap_async_tagged()` between `CS_LOW()` (line 664) and `s_in_flight_chunks++` (line 730) → `spi_device_queue_trans()`.
4. Earlier `tx_pm:` during healthy active operation showed `q=24842 r=24841 in=1 ack=1 fault=0 part=0 cnt=0 err=0 cb=5835` (`cs=1` is normal right after `spi_post_transfer_cb` raises CS before `display_reap_done()` decrements `in_flight_chunks`).

**Emergency Controls:**
- Physical Hard Reset (Core 0, independent of LVGL/mutex): hold **`BTN_5` (Vol Up) + `BTN_16` (Vol Down)** together for **3 seconds**.
- Auto-recovery: `lvgl_wdt` reboots after **10 seconds** of stalled `lvgl_display_task` while active (disabled during sleep/AOD).

---

## 6. Pending Verification & Recommended Next Steps (Next Session)

1. **Reproduce with Stage Breadcrumbs (`l=`, `s=`, `b=`, `px=`):**
   - `lvgl_stage`: `1=loop`, `2=touch`, `3=prep`, `4=drain0`, `5=wait_te`, `6=wait_buf`, `7=compose`, `8=reap_prev`, `9=submit`, `10=final_drain`, `11=handoff`, `12=lv_timer_handler`.
   - `spi_stage`: `0=idle`, `1=reap`, `2=write_cmd`, `3=write_cmd_data8`, `4=write_cmd_data16_data16`, `5=draw_bitmap`, `6=async_window_cmds`, `7=async_cs_low_queue_trans`.
2. **Complete Remaining Batch 3/4 Checks:**
   - `80% -> 66%` brightness both ways (`Settings -> Display` ↔ `Control Center`) and verify `cc_bri` patch (`P`) vs full (`F`) in `wfswipe diag`.
   - `native` and `hybrid` stress passes (`Home <-> Widgets` and `Home <-> CC`, visual seam check — unobserved in this session).
   - Populated `Notifications` list and inner scrollable `Settings` screen vertical scroll profiling.
3. **Eliminate the `47–48 ms` `"time"` Stall (High-Impact Fix):**
   - Stop marking full `WFS_TILE_HOME` dirty every second in `ui_update_time()`; either patch only the clock bounding box or update only on minute change / keep seconds out of the full-tile snapshot invalidation.
4. **Proposed M3.8 Scroll-Cache Design (Documentation Only — Not Implemented):**
   - Keep `Launcher` and `Notifications` in pre-rendered PSRAM vertical strip caches (similar to `wf_slide_band()` horizontal composition) so vertical drags shift rows at 60 FPS (`~11.4 ms` DMA band transfer) instead of LVGL's `32–34 ms` CPU redraw.
   - Maintain a small dirty-row ring for `Notifications` updates and invalidate only on `dm_notif_generation()` change.
5. **Sync Branch to GitHub (User PowerShell):**
   Sandbox proxy TLS blocks `git push`; run locally:
   ```powershell
   cd "c:\Users\hanse\Documents\PlatformIO\Projects\ESP32s3_ESPIDF_Amoled_v1"
   git push origin feat/watchforge-native-graphics
   ```
