# WatchForge M3.7.3 Report — Battery Diagnosis, Sensor Hardening & AOD/USB Hang

- **Repo**: `c:\Users\hanse\Documents\PlatformIO\Projects\ESP32s3_ESPIDF_Amoled_v1` (`https://github.com/hazzma/watchforge-firmware`)
- **Branch**: `feat/watchforge-native-graphics`
- **Starting Baseline (flashed on watch right now)**: `06bbf65` / docs `2f32518`
- **M3.7.3 Commits (compiled & ready, NOT YET FLASHED to watch)**:
  - `18581df` — `feat(m3.7.3-pm): safe light-sleep exit callback, frozen OFF stats, lock serialization, and BLE diag`
  - `078339a` — `fix(m3.7.3-sensors): strict MAX17048/LSM6DSO error handling, read-only chg/rtw diag, and fault tests`
  - `089f923` — `fix(m3.7.3-rtw): separate stored pref vs effective mode, safe off default, opt-in 250ms accel-only with error stop`
  - `d160e56` — `fix(m3.7.3-sensors): declare s_last_volt/s_last_soc before power_get_chrg_diag`
  - `34f56e7` — `fix(m3.7.3-display): add spi opcode/chunk/ret to wdt_pm, check drains, and avoid full Home snapshot per second`
- **ESP-IDF / PlatformIO**: `framework-espidf @ 4.60001.0 (6.0.1)`, PlatformIO `espressif32 @ 7.0.1`, `esptool.py v4.11.0`, `pyserial 3.5`
- **Hardware**: `COM24` (`USB\VID_303A&PID_1001&MI_00` / `USB JTAG/serial debug unit MI_02`)
- **Diff Summary (`2f32518..HEAD`)**: 23 files changed, `+1445` / `-234` lines

---

## 1. Current Blocking Issue: Repeated AOD Hang & Unresponsive `COM24` (On Old Build `06bbf65`)

### Observed Sequence (2026-12-28)
1. **12:48** — Attempting to open `COM24` returned `PermissionError(13, 'A device attached to the system is not functioning', None, 31)` (consistent with `06bbf65` releasing `pwr_usb` and entering Light Sleep after 60s CLI silence).
2. **13:00:50** — `pio run -e esp32s3_n16r8 -t upload --upload-port COM24` failed with the same `PermissionError(13)`.
3. **13:54:21** — User woke the watch. `pio run -e esp32s3_n16r8 -t upload --upload-port COM24` opened `COM24` (no `PermissionError`), spent ~25s on CMake/dependency checks, then `esptool.py` failed with:
   `Failed to connect to ESP32-S3: No serial data received.`
4. **13:55:23** — `pyserial` (`dtr=False, rts=False`) opened `COM24` without error, sent `ls status`, `pm`, `chg`, `data`, `imu`, `rtw`, `ble`, `i2cscan` → **all returned empty (0 bytes)**.
5. **13:56:00** — `esptool.py --chip esp32s3 --port COM24 --before usb_reset chip_id` → **`No serial data received`**.
6. **13:58:05** — User reported: `DEV MODE (NO LS)` was turned ON, **but watch appears crashed/hung in AOD**. `COM24` probe returned `<EMPTY>`.
7. **13:58:49** — User reported watch exited hang. Immediate `pyserial` probe + direct `esptool.py --before default_reset --after hard_reset write_flash 0x10000 firmware.bin` → **still 0 bytes / `No serial data received`**.
8. **13:59:27** — `Get-PnpDevice` showed both interfaces present with `Status=OK`, `Problem=CM_PROB_NONE`:
   - `USB Serial Device (COM24)` — `USB\VID_303A&PID_1001&MI_00\6&7D2EBDC&0&0000`
   - `USB JTAG/serial debug unit` — `USB\VID_303A&PID_1001&MI_02\6&7D2EBDC&0&0002`
9. **14:01:41** — User reported watch **hung again**; paused hardware poking to deliver this report for analysis.

### Key Root-Cause Hypotheses on `06bbf65` (Code-Proven Bugs vs Unverified Links)
> **Important:** The watch is still running `06bbf65`, NOT M3.7.3 (`34f56e7`).

1. **Confirmed critical bug in `06bbf65` Light-Sleep Exit Callback (`pm_light_sleep_exit_cb`)**:
   - In ESP-IDF `6.0.1`, `esp_pm_execute_exit_sleep_callbacks()` executes **inside `portENTER_CRITICAL(&s_switch_lock)`**.
   - In `06bbf65`, `pm_light_sleep_exit_cb()` (`main/main.c`) called `dm_get_raise_to_wake_en()` (which calls `xSemaphoreTake(..., portMAX_DELAY)` in `main/data_model.c`) and `portYIELD_FROM_ISR()`.
   - Calling a blocking mutex API inside a critical section can deadlock or panic during Light Sleep / AOD wake transitions.
   - **Status**: Fixed in `18581df` (replaced with lock-free armed-source snapshots prepared in task context + non-blocking `pwr_ls_record_exit()`). **Not yet flashed/verified on device.**
2. **Possible AOD/Display/Mutex deadlock or `diag_cli` stall**:
   - Before `18581df`, `pwr_lock_acquire()`/`release()` were unserialized and `esp_pm_lock_*` return codes were unchecked.
   - Before `34f56e7`, `display_sleep_enter()`, `display_wake_prepare()`, `display_wake_display_on()`, and `ui_suspend_for_sleep()` ignored failed drains.
   - Note that the earlier M3.7.2 freeze forensic on `d8d0d65` was a **different route** (`HOME -> CC` `WFS_SETTLING`):
     `wdt_pm: count=1 age=11585ms m=1 st=4 0->4 owner=2 q=36957 r=36957 in=0 ack=0 fault=0 cs=0 cb=9500`, `rtctrace: stage=249 @ 329909 ms`.
     `34f56e7` adds `op=0x%02X ch=%u ret=%ld` (`spi_opcode`, `spi_chunk`, `spi_ret`) to `wdt_pm:` for postmortem if it recurs.
3. **Why `esptool.py` gets `0 bytes` even though `COM24` enumerates `OK`**:
   - On ESP32-S3 native `USB_SERIAL_JTAG`, Windows keeps `COM24` as `CM_PROB_NONE` even when firmware is deadlocked in a critical section, clock-gated in sleep, or `usbser.sys` pipe is wedged.
   - In addition, `pio` upload spent ~25s on CMake before calling `esptool`, giving the watch time to sleep or re-hang.
   - **Note**: No hardware evidence yet distinguishes (a) firmware deadlock blocking `USB_SERIAL_JTAG` reset handling, (b) stale Windows `usbser.sys` state, vs (c) loose USB `D+`/`D-` or cable issue.

### Recommended Troubleshooting & Recovery Procedure
1. **Force ROM Download Mode (bypasses `06bbf65` completely)**:
   - Hold **`BOOT` (`GPIO0`)**, press **`RST`** (or unplug & replug USB/battery while holding `BOOT`), then release `BOOT`.
   - Wait 2s and confirm `COM24` (or a new COM port) appears in Device Manager.
   - Flash directly without CMake delay:
     ```powershell
     & "C:\Users\hanse\.platformio\penv\Scripts\python.exe" "C:\Users\hanse\.platformio\packages\tool-esptoolpy\esptool.py" --chip esp32s3 --port COM24 --baud 460800 --before default_reset --after hard_reset write_flash -z --flash_mode dio --flash_freq 80m --flash_size 16MB 0x10000 "c:\Users\hanse\Documents\PlatformIO\Projects\ESP32s3_ESPIDF_Amoled_v1\.pio\build\esp32s3_n16r8\firmware.bin"
     ```
2. **Immediately after boot on `34f56e7`**:
   - Capture read-only baseline dump over `COM24`:
     `ls status`, `pm`, `chg`, `data`, `imu`, `rtw`, `ble`, `i2cscan`, `wfswipe status`, `wfswipe diag`.
   - Note: `wfswipe status` will print `wdt_pm:` only if `WF_WDT_PM_MAGIC` (`0x57464844UL`) matched on a post-`34f56e7` WDT reboot.
3. **If AOD hang still happens after flashing `34f56e7`**:
   - Test with **`DEV MODE (NO LS)` ON** first to separate Light Sleep / `USB_SERIAL_JTAG` suspension from `ui_aod` rendering/timer hangs.
   - Inspect `rtctrace` and `ramlog` after reset, and check whether `lvgl_wdt` (10s in `esp32s3_n16r8`) triggers auto-reboot — if it does **not** reboot within ~10s, the hang is either outside `lvgl_task` (e.g., Core 0 critical section / `esp_timer` / `pwr_manager` / `I2C0` deadlock) or `esp_timer` itself is starved.
   - Confirm `esp_intr_dump` / `gpio_get_level` on `CHRG_STAT` (`GPIO1`), `TOUCH_INT` (`GPIO4`), and `GYRO_INT` (`GPIO15`) once CLI is responsive.
4. **If `BOOT`+`RST` still gives `No serial data received`**:
   - Swap USB cable (verify data lines `D+`/`D-`, not charge-only) and plug directly into a PC motherboard USB port (no hub).

---

## 2. SDK Config Diff (`normal` vs `trace`, both IDF `6.0.1`)

| Config Key | `sdkconfig.esp32s3_n16r8` (Normal / Power) | `sdkconfig.esp32s3_n16r8_trace` (Trace) |
| --- | --- | --- |
| `CONFIG_BT_CTRL_MODEM_SLEEP` | `=y` (`MODE_1=y`) | `not set` |
| `CONFIG_PM_PROFILING` | `=y` | `not set` |
| `CONFIG_PM_POWER_DOWN_CPU_IN_LIGHT_SLEEP` | `not set` | `=y` |
| `CONFIG_PM_LIGHT_SLEEP_CALLBACKS` | `=y` | *(omitted/not set)* |
| `CONFIG_FREERTOS_USE_TICKLESS_IDLE` | `=y` | `not set` |
| `CONFIG_ESP_TASK_WDT_TIMEOUT_S` | `10` | `5` |

Always use **`esp32s3_n16r8`** for power/battery comparisons.

---

## 3. What Was Implemented & Committed in M3.7.3

### `18581df` — Power Management, Safe LS Exit Callback & BLE Diag
- `main/pwr_manager.h/.c`:
  - Added `s_lock_mux` protecting `s_ls_allowed` and `s_pwr_mutex` serializing `pwr_lock_acquire()` / `pwr_lock_release()` / `pwr_lock_is_held()`.
  - Checked `esp_pm_lock_acquire()` / `esp_pm_lock_release()` return codes and added error/acq/rel counters (`pwr_get_lock_diag()`).
  - Added `s_ls_stat_mux` + `pwr_ls_begin_off()` / `pwr_ls_record_exit()` / `pwr_ls_freeze_off()` / `pwr_get_ls_summary()` tracking automatic Light Sleep exits, cumulative positive `sleep_time_us`, wall time in OFF, longest sleep, and wake causes frozen before diagnostic wakeup.
- `main/main.c`:
  - Rewrote `pm_light_sleep_exit_cb()` to be allocation-free, mutex-free, and free of `portYIELD_FROM_ISR()`, reading `s_armed_rtw_gpio` / `s_armed_touch_gpio` snapshots prepared in task context.
  - Wired `pwr_ls_begin_off()` in `pwr_on_enter_off()` and `pwr_ls_freeze_off()` in `pwr_on_exit_off()`.
- `main/diag_cli.c`:
  - Guarded 64-bit `s_last_cli_rx_us` with `s_cli_rx_mux` against cross-core tearing.
  - Extended `pm` to print `lock_diag:` and `ls_frozen:`; extended `ble` to print `ble_diag_t`.
- `main/ble_manager.h/.c`:
  - Added `ble_diag_t` (`enabled`, `connected`, `advertising`, `fast_adv`, `itvl_units`, `latency`, `sup_timeout_10ms`, `conn_count`, `disc_count`, `upd_fail_count`, `last_upd_status`) and `ble_manager_get_diag()`.

### `078339a` + `d160e56` — Strict MAX17048 / LSM6DSO Error Handling & Fault Tests
- `main/max17048.h/.c`:
  - `read_reg16()` / `write_reg16()` return `esp_err_t` separately from value.
  - Discards incomplete `VCELL`/`SOC` pairs; preserves valid `0%` SOC.
  - Never writes `CONFIG` (`0x0C`) if its read failed; propagates `CRATE` and write errors.
  - `max17048_read_filtered()` requires `>= 3/5` valid samples (`MAX17048_FILTER_MIN_VALID = 3`) using sorted median.
  - Tracks `err_count`, `partial_err_count`, raw words, and timestamps via `max17048_read_raw()` / `max17048_get_diag()`.
- `main/lsm6dso.h/.c`:
  - Records probe results at `0x6A`/`0x6B`, validates `WHO_AM_I` before writing config, distinguishes `absent`, `id_mismatch`, `mutex_timeout`, and `i2c_fail` (`lsm6dso_status_t`).
  - Checks every register read in `get_info()` and `get_rtw_regs_ex()`.
  - Default `lsm6dso_get_rtw_regs()` is non-destructive (`include_latched_src = false`).
  - `bool lsm6dso_set_gyro_enabled(bool)` verifies `CTRL2_G` readback and retains `last_off_ctrl2_g` / `last_off_ctrl2_err`.
- `main/main.c` & `main/diag_cli.c`:
  - `power_get_chrg_diag()` is strictly read-only (no debounce mutation), separates hardware `CHRG_STAT` (`hw_charging`) from estimated `CRATE` trend (`est_trend`), and reports raw words, conversion errors, filtered values, `sample_age_ms`, and `model_seq`.
  - Invalid gauge readings are kept out of display updates, `NOTIFY_CHRG_ISR`, and AOD gating (`s_last_soc_valid && s_last_soc >= 15.0f`).
  - `d160e56` moved `s_last_volt` / `s_last_soc` declarations above `power_get_chrg_diag()` to fix compilation.
- `tests/test_max17048.c`, `tests/test_lsm6dso.c`, and `tests/mock_esp/*`:
  - Permanent production-linked host fault tests covering all 5 failure modes reproduced by the ChatGPT `06bbf65` baseline probe (plus valid `0%` SOC and late recovery).

### `089f923` — RTW Stored Preference vs Effective Mode
- `main/main.c` & `main/diag_cli.h/.c`:
  - Separated stored user preference (`dm_get_raise_to_wake_en()`) from effective runtime mode (`rtw_eff_mode_t`: `off`, `accel` 250ms gyro-OFF, `orig` 80ms gyro+accel, `int` only after `rtw pintest` confirms `WIRED=YES`).
  - Default safe diagnostic mode is `off` (stops polling timer & disarms `GPIO15` when IMU or pin is unverified).
  - Added `rtw mode <off|accel|orig|int>` CLI, `RTW_MAX_ERR_STREAK = 8` auto-stop, and `fires`/`svc`/`ok_rd`/`err_rd` counters.
  - Guarded `NOTIFY_GYRO_ISR` against unverified/disabled `int` mode.

### `34f56e7` — Display Stability & Breadcrumbs (Separate Commit)
- `main/display_co5300.h/.c`:
  - Added `display_get_spi_debug(opcode, chunk, ret)` recording last command opcode, chunk index, and SPI return code.
  - Added failed-drain checks in `display_sleep_enter()`, `display_wake_prepare()`, and `display_wake_display_on()`.
- `main/ui/ui_watchfaces.h/.c`:
  - Added `ui_wf_shows_seconds()` (true only on faces 2, 3, 6) and `ui_wf_get_sec_bounds()`.
  - Skipped redundant `lv_label_set_text()` calls when formatted text is unchanged (`#include <string.h>` added).
- `main/ui_integration.c`:
  - Bumped `WF_WDT_PM_MAGIC` to `0x57464844UL`; added `op=0x%02X ch=%u ret=%ld` to `wdt_pm:`.
  - Added tile-relative `wfs_patch_home_area()` (clamped `<= 52` rows) so seconds-only ticks on faces 2/3/6 patch instead of invalidating all of `HOME`, and non-seconds faces skip seconds-only churn/dirtying completely.
  - Logged warnings on `ui_suspend_for_sleep()` park timeout or failed drain.

---

## 4. Verification Results

### Host Test Suites (all 8 compiled with `gcc -std=c11 -O2 -Wall -Wextra`, exited `0`)
1. `tests/test_wf_trace.c` — PASS
2. `tests/test_wf_swipe.c` — PASS
3. `tests/test_wf_graphics.c` — PASS
4. `tests/test_wf_m37.c` — PASS
5. `tests/test_display_tx.c` — PASS
6. `tests/test_wf_scroll_guard.c` — PASS
7. `tests/test_max17048.c` — PASS
8. `tests/test_lsm6dso.c` — PASS

### PlatformIO Dual-Env Build (exited `0`)
| Environment | Status | Duration | RAM | Flash | `firmware.bin` SHA256 |
| --- | --- | --- | --- | --- | --- |
| `esp32s3_n16r8` | SUCCESS | `37.81s` | `61,072 / 327,680` (`18.6%`) | `2,943,699 / 8,388,608` (`35.1%`) | `799A18761F18DDDD9AF87CAEA4AD6286AEF883FACFDC2D48F73B75C26ADEFD4C` |
| `esp32s3_n16r8_trace` | SUCCESS | `48.54s` | `62,128 / 327,680` (`19.0%`) | `2,946,747 / 8,388,608` (`35.1%`) | `0DE90FAF62336E663765FDAD894D38DD559C9F5593E45DA52AA95A727299AADE` |

*(Pre-existing warning noted in trace build: unused `task_state_str` in `main/diag_cli.c:382`.)*

---

## 5. Pending / Unverified Items (Honest Status)
- **Flashing M3.7.3 (`34f56e7`) to `COM24`**: **BLOCKED** by repeated AOD hang / `0 bytes` serial response on `06bbf65`.
- **Live `COM24` telemetry on M3.7.3** (`ls status`, `pm` `ls_frozen:`, `chg`, `imu`, `rtw`, `ble`, `i2cscan`, `wfswipe diag` confirming `"time"` dirty eliminated on non-seconds faces): **PENDING**.
- **Fresh `06bbf65` before-run dump**: **NOT CAPTURED** (same `PermissionError(13)` / `0 bytes` hang). Prior `06bbf65` boot `ls status` and `e1849a0` `76.7s` dump remain in `WATCHFORGE_M3_7_2_REPORT.md`.
- **Battery Trials A–F** (unplugged >=10 min, overnight, power analyzer mA/mAh, calibrated multimeter cell voltage comparison): **PENDING**.
- **Display Regression Matrix** (`80% -> 66%` brightness visual check, scrolled returns, `cached`/`native`/`hybrid` stress, populated `Notifications`/`Settings` scroll, `HOME -> CC` freeze repro with `op=/ch=/ret=`): **PENDING**.
- **Git push**: Local commits are ahead of `origin/feat/watchforge-native-graphics` (sandbox TLS blocks `git push`); user must run:
  ```powershell
  git push origin feat/watchforge-native-graphics
  ```
