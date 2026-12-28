# WatchForge M3.8 Report — Launcher-Only Cached RGB565 Scroll Pilot

- **Branch**: `feat/watchforge-native-graphics`
- **Base / RC1 Checkpoint**: `8f9d8d2` (`WatchForge-M3.7.4-rc1.patch` integrated cleanly on `1386649`)
- **M3.8 Pilot Commit**: `d174512` (`feat(m3.8): add reversible Launcher-only cached RGB565 vertical scroll pilot (default off)`)
- **Default Runtime State**: `wflauncher off` (pilot reverted back to **`off`** on device after test)
- **Rollback Point Preserved**: `backup-20261228-150938/app0.bin` (`WatchForge-M3.7.4-rc1`, `elf=431cbcb84fcda752`, `firmware.bin` SHA256 `348c57ad054ab8141e26ea323101279847462027c4490f68ea15897767c03202`)

---

## 1. Firmware Build & Verification

- **Host test suites (`tests/run_host_tests.py`)**: **10 / 10 PASS** (including new `tests/test_wf_launcher_cache.c` covering bounds/overflow, OOM fallback, stale generation/rev invalidation, route/layout mismatch, negative top overscroll, bottom overscroll, padded stride guard pixels, byte-order preservation, and clean free).
- **PlatformIO dual-env build**:
| Environment | Status | RAM | Flash | `firmware.bin` SHA256 |
| --- | --- | --- | --- | --- |
| `esp32s3_n16r8` | SUCCESS (`07:41`) | `61,216 / 327,680` (`18.7%`) | `2,948,943 / 8,388,608` (`35.2%`) | `756A30437075ED1703E701D5A5EBE1711BDDDDA127E188BA7A93CCA7A0673D9D` |
| `esp32s3_n16r8_trace` | SUCCESS (`06:59`) | `62,272 / 327,680` (`19.0%`) | `2,951,979 / 8,388,608` (`35.2%`) | `B202F10BDC13D8C5A040D05231FC04FFFC75A63DB647D6651DD9D335E98593A7` |
- **Flashed Device Identity (`COM24`)**: `app=m0-baseline-17-g8f9d8d2-dirty` / `elf=ccb4204c287ae604`
- **PSRAM Allocation on Hardware**: `410 × 954` (`782,280 B` PSRAM), built in **`62,301 us`** (`psram_free`: `6,211,644` → `5,422,192 B`).

---

## 2. Live Hardware Comparison (`wflauncher on` vs Prior Baseline)

### Launcher Vertical Scroll (`wfscroll dump`, `nowarm=0`)
| Metric | Prior Baseline (`M3.7.2`, `nowarm=0`) | M3.8 Pilot (`wflauncher on`, `hits=2552, fb=0`) | Horizontal Cached Swipe (Reference, `M3.8`) |
| --- | --- | --- | --- |
| Frames (`n`) | `170` (`drag=64, coast=106`) | `341` (`drag=132, coast=209`) | `9` (`last_drag`, `hits=32, miss=0`) |
| `>25 ms` / `>33 ms` | `167` / `104` | `266` / `142` | `0` skips |
| Drag `p50 / p95 / max` | `33.31 / 37.32 / 116.90 ms` | **`32.77 / 60.59 / 158.28 ms`** | `16.59 / 16.70 / 16.70 ms` |
| Coast `p50 / p95 / max` | `33.30 / 35.06 / 36.71 ms` | **`32.97 / 34.48 / 52.83 ms`** | — |
| Per-frame `h` / `te` | `h=28–35 ms`, `te=5–10 ms` | `h=32.6–34.8 ms`, `te=5.9–8.3 ms` | `f2l=11.97–12.02 ms`, `te=3.91 ms`, `gap=44 us` |
| Visual Result | No grey overlay | **Tearing + grey pressed-card overlay during drag** | Smooth 60 FPS |

*(Note: During the earlier horizontal swipe batch inside this same boot, `wdt_pm: none`, `ui: stack_min_bytes=8412`, `tx_pm: fault=0`, `int_min=23,904 B`, `dma_max=15,872 B`, `last_drag`: `inter=16.59/16.70ms`, `f2l=11.97/12.02ms`, `skip=0`. Also note the first manual scroll run was accidentally executed while `wflauncher` was still `off`, and its counter dump was cleared by the queued `wfscroll reset` on wake.)*

---

## 3. Root-Cause Diagnosis (Why LVGL-Hosted Cached Image Did Not Unlock 60 FPS)

1. **LVGL refresh overhead + mid-refresh TE wait dominates**:
   - Even with `hits=2,552, fb=0` (~7.5 bands/frame), LVGL's own vertical scroll refresh loop still consumed `h=32.6–34.8 ms` (`te=5.9–8.3 ms`, `age=37–41 ms` on drag), pinning sustained cadence at **~30 FPS** (`32.8 ms` p50).
   - Simply swapping static widget painting for `memcpy` inside `LV_EVENT_DRAW_MAIN` leaves the ~33 ms LVGL refresh loop and `te` wait intact — **not enough to hit 16.7 ms**.
2. **Visual bugs observed with pilot `on`**:
   - **Vertical tearing** reported by user during scroll (frame crossing TE scan at `33 ms` cadence).
   - **Grey pressed-card overlay** during drag: `LV_STATE_PRESSED` on the transparent clickable hit-target cards (`bg_opa=LV_OPA_30, bg_color=0xFFFFFF`) stays visibly lit while dragging before LVGL cancels the press on scroll.
3. **Decision**: Keep **`wflauncher off`** (already reverted on the watch). **Do NOT enable this LVGL-hosted pilot by default.**

---

## 4. Recommended Next Step (Direct Band Compositor for Vertical Scroll)

To achieve true **60 FPS (`~16.7 ms`, `f2l ~11.9 ms`)** in Launcher vertical scrolling (matching the proven M2/M3 horizontal swipe path):
1. Reuse the **existing `410 × 954` PSRAM `wf_launcher_cache_t`** directly inside the **double-buffered async DMA band compositor** (`display_draw_bitmap_async_tagged()`, **1 fresh TE wait per frame**, **zero LVGL refresh overhead** during active vertical drag/coast).
2. Remove the grey `LV_STATE_PRESSED` background overlay (show pressed feedback only cleanly on actual tap, or remove completely during drag).
3. Keep LVGL solely for **settled hit-testing**, app launches, and horizontal swipe handoff (`scroll_y` synchronized on commit/release).

---

## 5. Pending / Untested Cases
- Direct band-compositor vertical scroll (not yet implemented — pilot tested LVGL-hosted path first per M3.8 brief).
- Populated `Notifications` and `Settings` vertical scroll benchmarks.
- Physical `80% -> 66%` brightness visual check and AOD wake-during-fling check on `d174512`.
- Full unplugged Light Sleep ON soak (`DEV MODE` OFF).

---

## 6. Rollback Instructions
1. **Runtime (instant, already done)**: `wflauncher off`
2. **Firmware rollback to verified `M3.7.4-rc1` (`elf=431cbcb84fcda752`)**:
   ```powershell
   $py = "$env:USERPROFILE\.platformio\penv\Scripts\python.exe"
   Set-Location "C:\Users\hanse\.gemini\antigravity\brain\adc252b9-71c7-4b61-b96c-ef1d8ebdaf3a\scratch\m374_recovery\WatchForge_Recovery"
   & $py .\recover.py --port COM24 --restore .\backup-20261228-150938
   ```
   *(Enter ROM Download Mode first via `esptool --before default_reset --after no_reset chip_id` or physical `BOOT + EN`.)*
