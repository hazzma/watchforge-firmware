# WatchForge M1 Report — Isolate the Swipe Tear

**Branch:** `feat/60fps-m0-trace`  
**Target:** ESP32-S3 (`esp32s3_n16r8`, 240 MHz, 8 MB OPI PSRAM, CO5300 410×502 QSPI @ 80 MHz, LVGL 8.4.0)  
**Test Port:** `COM24` (`esp32s3_n16r8_trace`, `ls off`, `on`, `timeout 60`)  
**Host Tests:** `tests/test_wf_trace.exe` (`gcc -std=c11 -O2 -Wall -Wextra -Werror`) — **PASS**

---

## 1. Control Audit & Three-Way Timing Distinction

The CO5300 full-screen frame (`410 × 502 × 2 = 411,640 bytes`) is flushed by LVGL using two 80-line Internal DMA buffers (`6 × 80` rows + `1 × 22` rows = **7 LVGL bands**). Because `MAX_DMA_CHUNK = 32,000` bytes in `main/display_co5300.c`, each 80-row band (`65,600 bytes`) splits into 3 SPI chunks (`32000 + 32000 + 1600`) and the final 22-row band (`18,040 bytes`) takes 1 SPI chunk, totaling **19 SPI pixel transactions per full frame**.

The three timing quantities in `wf_frame_trace` are strictly separated:

| Metric | Definition | What It Includes | Control (`orig`) Measured |
| --- | --- | --- | --- |
| **`dma_sum`** (`dma_sum / frames`) | Sum of each band's SPI DMA transaction durations (`post_transfer_cb` ISR `tx_end - tx_start`) | Pure QSPI pixel wire time only (excludes `0x2A`/`0x2B`/`0x2C` setup, queue latency, and CPU render gaps) | `1,300,099 us / 119 = 10.93 ms/frame` |
| **`f2l`** (`final_done_us - first_tx_start_us`) | First pixel transaction start (`b=0`) to final SPI completion (`b=6`) | Wire time + `0x2A`/`0x2B`/`0x2C` command overhead + queue latency + **all inter-band LVGL CPU render gaps** | `p50 = 25.54 ms`, `max = 33.48 ms` |
| **`r2d`** (`final_done_us - render_start_us`) | LVGL `render_start_cb` to final SPI completion (`b=6`) | Everything in `f2l` plus band-0 CPU render time (`~6–7 ms`) and `b=0` TE wait | `p50 = 32.95 ms`, `max = 47.64 ms` |

**Control Policy Verified (`main/ui_integration.c`, `main/display_co5300.c`):**
- `orig` mode gates only on `area->y1 == 0` via `display_wait_te_smart()`, which accepts a TE pulse up to `SMART_TE_WINDOW_US = 6000 us` old (measured `phase = [22..6001] us`).

---

## 2. M1 Comparison Table (Live `COM24` Measurements)

| Mode | Radio Load | Completed FPS | Frame Spacing `inter` p50 / p95 / p99 (us) | `f2l` First-to-Last p50 / p95 / max (us) | `r2d` p50 (us) | Worst Inter-Band Gap (us) | Launch Phase Range (us) | Target Misses | Faults / Tmo / Drop | Observed Seam |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| **`orig`** (`own=0, fresh=0`) | BLE idle (Wi-Fi off) | `29.60` | `33018 / 44940 / 46622` | `25537 / 33026 / 33483` | `32947` | `6494` | `22 .. 6001` | `0` | `0 / 0 / 0` | *unverified (visual check needed)* |
| **`own`** (`own=1, fresh=0`) | BLE idle (Wi-Fi off) | `29.23` | `33169 / 44861 / 46794` | `25689 / 33143 / 34211` | `32832` | `6418` | `22 .. 5848` | `0` | `0 / 0 / 0` | *unverified (visual check needed)* |
| **`fresh`** (`own=1, fresh=1`) | BLE idle (Wi-Fi off) | `26.19` | `33449 / 50178 / 52063` | `25441 / 33108 / 33694` | `33220` | `6388` | `21 .. 31` | `0` | `0 / 0 / 0` | *unverified (visual check needed)* |
| **`prep30`** (PSRAM slide, 2-TE) | BLE idle (Wi-Fi off) | `29.85` | `33287 / 33329 / 33352` | `11348 / 11374 / 11385` | `12535` | `39` | `1167 .. 1533` | `0` | `0 / 0 / 0` | *unverified (visual check needed)* |
| **`prep60`** (PSRAM slide, 1-TE) | BLE idle (Wi-Fi off) | `59.87` | `16647 / 16741 / 16825` | `11356 / 12838 / 12938` | `12546` | `34` | `1165 .. 1587` | `0` | `0 / 0 / 0` | *unverified (visual check needed)* |

*Note on radio load:* `wifi on` in the trace build returned `ESP_ERR_NO_MEM` (`Internal Free=30636 B`, `MaxBlk=17408 B` with trace buffers + BLE active), so Wi-Fi scan overlap could not be run concurrently on `esp32s3_n16r8_trace`.

---

## 3. Raw Band Trace Excerpt (`orig` Sweep, `r=1` to `r=2`)

```text
=== WFTRACE BAND LOG (512 / 512, truncated=321) ===
  r=1 b=0 buf=0 [0,0..409,79]   te=635/635 ph=22us    dur=1817us gap=0us    late=0 ret=1
  r=1 b=1 buf=1 [0,80..409,159] te=635/635 ph=4744us  dur=1818us gap=2905us late=0 ret=1
  r=1 b=2 buf=0 [0,160..409,239]te=635/635 ph=10840us dur=1822us gap=4278us late=1 ret=1
  r=1 b=3 buf=1 [0,240..409,319]te=636/636 ph=1198us  dur=1822us gap=5179us late=0 ret=1
  r=1 b=4 buf=0 [0,320..409,399]te=636/636 ph=3217us  dur=1808us gap=197us  late=0 ret=1
  r=1 b=5 buf=1 [0,400..409,479]te=636/636 ph=6501us  dur=1831us gap=1476us late=1 ret=1
  r=1 b=6 buf=0 [0,480..409,501]te=636/636 ph=8362us  dur=554us  gap=30us   late=1 ret=1

  r=2 b=0 buf=1 [0,0..409,79]   te=637/637 ph=23us    dur=1813us gap=0us    late=0 ret=1
  r=2 b=1 buf=0 [0,80..409,159] te=637/637 ph=5899us  dur=1848us gap=4063us late=0 ret=1
  r=2 b=2 buf=1 [0,160..409,239]te=637/637 ph=12989us dur=1840us gap=5242us late=1 ret=1
  r=2 b=3 buf=0 [0,240..409,319]te=638/638 ph=4143us  dur=1822us gap=5960us late=0 ret=1
```

**What this proves:**
1. Each band's QSPI wire transfer is only `1.81–1.85 ms` (`0.55 ms` for the 22-row tail).
2. Between bands `b=0..3`, LVGL CPU widget rendering introduces `2.9–6.0 ms` stalls (`worst_gap = 6494 us`), pushing total `f2l` to `25.5 ms` and forcing bands `b=3..6` across the next TE boundary (`te=635 -> 636`, `637 -> 638`).
3. With pre-rendered PSRAM images (`prep60`), `f2l` drops to **`11.35 ms`** with **`34 us`** worst gap and **`59.87 FPS`** (`0` target misses), fitting comfortably inside a single `16.65 ms` TE period.

---

## 4. CLI Commands (`esp32s3_n16r8_trace`)

```text
ls off                  # Disable Light Sleep so USB-Serial/JTAG stays connected
on                      # Wake display
timeout 60              # Extend screen timeout to 60s
wftrace mode orig       # Original flush ownership + smart TE (6000 us window)
wftrace mode own        # Explicit FREE->FILLING->QUEUED->FREE ownership + wait_cb reap
wftrace mode fresh      # Ownership + fresh rising-edge TE sync on band 0
wftrace sweep           # 4-second live Home <-> Widgets sweep
wftrace bands           # Print first 42 band-level records from last workload
wftrace prep30          # Prepared PSRAM slide test at every 2nd TE (~30 Hz)
wftrace prep60          # Prepared PSRAM slide test at every TE (~60 Hz)
wftrace delay <us>      # Optional launch delay after TE edge for prep30/prep60
wftrace dump            # Print config, heap/DMA/PSRAM stats, and all workload summaries
```

---

## 5. Evidence-Based Decision for M2

- **Root Cause Isolated:** The swipe tear and ~29 FPS ceiling do **not** come from SPI bandwidth (`10.93 ms` wire time) or DMA buffer lifetime (`own=1` alone remains at `29.23 FPS` and `f2l = 25.69 ms`). They come from **LVGL live widget rendering stalling between bands** (`2.9–6.5 ms` gaps, `est_handler_res_avg = 27–28.6 ms`), which stretches `f2l` to `25.5 ms` (> `16.65 ms` TE period) and crosses the TE edge mid-frame.
- **Next Step (M2):** Proceed to **M2 cached composition + bounded band pipeline**: pre-render/snapshot the Home and Widgets pages into PSRAM surfaces and composite/slide bands in tight DMA overlap (`f2l ≈ 11.35 ms`, `worst_gap ≈ 34 us`), then visually verify tear-free 60 FPS motion on the physical panel (and sweep `wftrace delay <us>` if a scan-phase seam appears).
