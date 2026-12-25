# PROJECT TECHNICAL OVERVIEW — WatchForge ESP32-S3 AMOLED Smartwatch

> **Audit Basis:** Direct inspection of source code, build configs, `sdkconfig.defaults`, `lv_conf.h`, `docs/OPTIMIZATION_HIGH_FPS_V1.md`, `docs/PCB_Hardware_Test_Report.md`, and hardware serial logs (`COM24`).  
> **Git Commit:** `c408f499d5948fb345d3e0a701bd38007384a577`  
> **Reference Benchmark Repo:** [`PopaSpinka/HaloWatch`](https://github.com/PopaSpinka/HaloWatch) (inspected locally)

---

# 1. Project Overview

- **Project Name & Purpose:** **WatchForge** (`WatchForge-S3` / `LVGL_ONLINE_HK`), a custom ESP32-S3 AMOLED smartwatch firmware paired with a companion Android app (`WatchCompanion-Android`, external repo). It provides a multi-screen smartwatch OS (watchfaces, notifications with reply, media/YouTube Music browsing + album art, remote camera shutter/zoom, incoming call / WhatsApp call control, HR/SpO2 vital signs, pedometer, alarms/timer/stopwatch, calculator, voice memo, settings, and burn-in-safe Always-On Display).
- **Current Development Status:** Active prototype / daily-driver bring-up on custom PCB (`esp32s3_n16r8`). Core display, touch, BLE, power management, AOD, and UI flows are functional; high-FPS optimization pass (`v1-optimization-high-fps`) has been benchmarked on hardware.
- **Implemented Features:**
  - 60 Hz TE-synchronized QSPI AMOLED driver (`CO5300`, 410×502 RGB565) with async DMA chunking (`main/display_co5300.c`).
  - 200 Hz I2C capacitive touch driver (`CST9217` @ `0x5A`) with edge-swipe Back/Home gesture interceptor (`main/touch_cst9217.c`, `main/ui/ui_gesture.c`).
  - 5-tile core navigation (`App Launcher`, `Watchface Home`, `Widgets`, `Notifications`, `Control Center`) + 40+ lazy-loaded sub-app screens (`main/ui/ui_apps.c:2017-2062`).
  - NimBLE 5.0 GATT server (`0xFFE0`–`0xFFE4`) supporting time sync, V2 notifications + quick-reply/keyboard, media metadata + 64×64 JPEG album art in PSRAM, YouTube Music paginated search/playlists, camera remote (`CAM_*`), and incoming call / WhatsApp call overlay (`main/ble_manager.c`, `main/ui/ui_call.c`).
  - Power state machine (`ACTIVE` -> `DIM` -> `OFF` Light Sleep + Deep Sleep with hold-to-wake and touchscreen-confirmed power-off) (`main/pwr_manager.c`, `main/main.c`).
  - Burn-in-safe Always-On Display (AOD) with 9-point orbital pixel shifting, 15%–45% clamped brightness, 1-tap brightness peek, 2-tap wake, and conditional music controls (`main/ui/ui_aod.c`, `main/main.c`).
  - MAX17048 fuel gauge + LTC4054 charge-status monitoring with optional 80%/76% charge cutoff hysteresis (`main/max17048.c`, `main/main.c:713-724`).
  - MAX30103 non-blocking HR + SpO2 acquisition task with PSRAM PPG ring buffer (`main/max30103.c`).
  - Wi-Fi STA/Scan manager (lazy-initialized on demand) (`main/wifi_manager.c`).
- **Partially Implemented / Hardware-Blocked Features:**
  - **LSM6DSO Raise-to-Wake & Hardware Pedometer (`main/lsm6dso.c`, `main/main.c:1310-1421`):** Accel + Gyro fusion RTW (`80 ms` poll) and dual-case AOD wake are implemented in firmware, **but** on the current test PCB `GPIO15` (`INT1/INT2`) is unwired (`WIRED=NO`), and as of the latest `COM24` hardware check (`2026-12-17`), the `LSM6DSO @ 0x6A` IC failed to ACK on I2C (`Detected: NO`, `WHO_AM_I=0x00`), likely due to an LGA-14 cold solder joint or damaged IC.
  - **Audio Playback / Voice Memo Hardware (`SDAMP_PIN GPIO38`, `main/app_memo.c`):** `SDAMP_PIN` is initialized (`main/main.c:52`), and memo UI/recording placeholders exist (`ui_apps.c:2039-2041`), but full I2S audio codec playback is not active.
- **Planned Features (Documented):**
  - Reducing per-tile widget count (8–12 widgets) or pre-baking complex cards as `TRUE_COLOR` RGB565 `lv_img` blits to raise full-screen swipe throughput from ~26 FPS toward 35–45+ FPS (`docs/OPTIMIZATION_HIGH_FPS_V1.md:84-93`).
- **Known Issues & Limitations:**
  - **4 shadowed copies of `lv_conf.h`:** `components/lvgl/src/lv_conf.h` is the active header included by `lv_conf_internal.h`, while `main/lv_conf.h` is out of sync (`LV_MEM_CUSTOM 0` vs `1`) (`docs/OPTIMIZATION_HIGH_FPS_V1.md:42-53`).
  - **Full-screen TileView swipe FPS (~16.6–26.3 FPS):** Swiping renders two full 410×502 tiles simultaneously on 1 core (`Core 1`) in LVGL software (`docs/OPTIMIZATION_HIGH_FPS_V1.md:14, 81-82`).
  - **200 Hz I2C touch polling (`vTaskDelay(5)`)** instead of interrupt-driven (`TOUCH_INT_PIN` GPIO 4 is only used as a Light Sleep wake source, not active-mode DRDY).
  - **Internal SRAM tightness:** ~25–27 KB free Internal SRAM / ~17–20 KB DMA heap after allocating LVGL 64-line double buffers (`main/ui_integration.c:771-784`, `COM24` `heap` output).
  - **No external RTC IC:** Relies on ESP32-S3 internal RTC + NVS `rtc_epoch` fallback + BLE `0xFFE2` time sync (`main/main.c:692-705`).
- **Main Design Decisions & Rationale:**
  - **LVGL `LV_MEM_CUSTOM=1` in PSRAM + Double Buffers in Internal DMA SRAM:** Keeping LVGL objects in 80 MHz Octal PSRAM frees Internal DMA SRAM for 64-line (`52,480 B × 2`) double buffers, reducing frame bands from 21 to 8 and improving swipe FPS (`docs/OPTIMIZATION_HIGH_FPS_V1.md:55-59`).
  - **1-Shot TE Sync at `y1 == 0`:** Hard-waiting for TE rising edge only on the first slice (`y1 == 0`) avoids mid-frame tearing without incurring multi-frame scanline-estimation stalls (`main/display_co5300.c:95-114`).
  - **Lazy Sub-App Creation (`ui_apps.c`):** Sub-apps are built on demand and destroyed on exit to conserve RAM.

---

# 2. Hardware Specifications

| Subsystem | Our Project (`WatchForge`) | `HaloWatch` Reference |
| --- | --- | --- |
| **Board / PCB** | Custom ESP32-S3 N16R8 smartwatch PCB (`boards/esp32s3_n16r8.json`) | Waveshare ESP32-S3-Touch-AMOLED-1.75C (`README.md:64`) |
| **MCU & CPU** | ESP32-S3, Xtensa LX7 Dual-Core @ **240 MHz** (`sdkconfig.defaults:4-5`) | ESP32-S3R8, Xtensa LX7 Dual-Core @ **240 MHz** (`README.md:71`) |
| **Internal SRAM** | 320 KB usable DRAM (`boards/esp32s3_n16r8.json:46`) | 512 KB SRAM (`README.md:71`) |
| **PSRAM** | **8 MB Octal (OPI) @ 80 MHz** (`sdkconfig.defaults:7-9`) | **8 MB PSRAM** (`README.md:71`) |
| **Flash & Partitions** | **16 MB QIO @ 80 MHz** (`nvs` 20 KB, `otadata` 8 KB, `app0` 8 MB, `app1` 7 MB, `storage` SPIFFS 896 KB) (`partitions.csv`) | **32 MB Flash** (`README.md:72`) |
| **Display** | **CO5300 AMOLED, 410×502** (col offset `22`), RGB565, 60 Hz TE (`main/display_co5300.h:8-22`) | **CO5300 1.75" Round AMOLED, 466×466** (col offset `6`), RGB565, 60 Hz TE (`Halo.h:28-29`, `halo_display.cpp:26`) |
| **Display Bus** | **80 MHz QSPI** (SPI2_HOST, half-duplex, 1-1-4 pixel write `0x32` / `0x003C00`) (`main/display_co5300.c:300-303, 461`) | **80 MHz QSPI** (SPI2_HOST, direct register/GDMA IRAM driver) (`Halo.h:38`, `halo_display.cpp:58-155`) |
| **Touch** | **CST9217** @ I2C `0x5A`, `100 kHz` (`main/touch_cst9217.c:23, 325`) | **CST9217** @ I2C `0x5A`, `400 kHz` (`halo_touch.cpp:1-7`) |
| **PMIC / Charger / Gauge** | **MAX17048** (`0x36`) fuel gauge + **LTC4054** (`CHRG_STAT` GPIO 1, `CHRG_EN` GPIO 42 via AO3400 FET) (`main/main.c:45-54`) | **AXP2101** (`0x34`) PMIC + fuel gauge + PWR key (`halo_touch.cpp:10-14`) |
| **Motion Sensor** | **LSM6DSO / LSM6DSOTR** (`0x6A`, `WHO_AM_I=0x6C`, INT1/INT2 -> GPIO 15 currently `WIRED=NO`) (`main/lsm6dso.c:42, 107`) | **QMI8658** (`0x6B`, INT1 -> GPIO 21) (`Halo.h:105-106`, `README.md:76`) |
| **Health Sensor** | **MAX30103** (`0x57`, Red + IR PPG/HR/SpO2) (`main/max30103.c`) | None (`README.md:47`) |
| **Audio** | **NS4168** amp shutdown pin (`SDAMP_PIN` GPIO 38); no active codec playback | **ES8311** speaker codec + **ES7210** dual-mic (`README.md:78`) |
| **Haptics & Buttons** | **Vibrator** (`GPIO 41`), 3 tactile buttons (`BTN_5` GPIO 5, `BTN_7` GPIO 7, `BTN_16` GPIO 16) (`main/main.c:48-53`) | **BOOT** (`GPIO 0`) + **PWR** (via AXP2101), no vibrator documented |
| **Connectivity** | **BLE 5.0 (NimBLE)** always-available + **Wi-Fi 2.4 GHz** on-demand (`main/ble_manager.c`, `main/wifi_manager.c`) | Not used (`README.md:73`) |

### GPIO Assignment Table (`main/display_co5300.h`, `main/touch_cst9217.c`, `main/main.c`)
- **Display QSPI (SPI2):** `CS=10`, `SCLK=12`, `SDIO0=11`, `SDIO1=13`, `SDIO2=14`, `SDIO3=9`, `RST=3` (shared with touch), `LCD_EN=8`, `TE=21` (`display_co5300.h:11-19`)
- **I2C Bus (`I2C_NUM_0`):** `SDA=48`, `SCL=47` (shared by `CST9217 @ 0x5A`, `MAX17048 @ 0x36`, `MAX30103 @ 0x57`, `LSM6DSO @ 0x6A`) (`touch_cst9217.c:238`, `main.c`)
- **Touch INT:** `GPIO 4` (`touch_cst9217.c:11`)
- **Buttons:** `BTN_5=5` (Next/Vol+), `BTN_7=7` (Wake/Home/Sleep/Long-Press Modal), `BTN_16=16` (Prev/Vol-) (`main/main.c:48-51`)
- **Power/Audio/Haptics/IMU:** `CHRG_STAT=1`, `BATT_INT=2`, `GYRO_INT=15`, `SDAMP=38`, `VIBRATOR=41`, `CHRG_EN=42` (`main/main.c:45-54`)

---

# 3. Development Environment

- **Languages:** C (firmware core, drivers, LVGL UI) and C++ (none in `main/`, standard ESP-IDF C99/C11).
- **Framework & SDK:** **ESP-IDF 6.0.1** (`dependencies.lock:5`) built via **PlatformIO** (`platform = espressif32`, `framework = espidf`, `platform_packages` Espressif 32 `7.0.1`) (`platformio.ini:5-8`).
- **Build System:** PlatformIO SCons + CMake (`CMakeLists.txt`, `main/CMakeLists.txt` using `file(GLOB_RECURSE UI_SRCS "ui/*.c")`).
- **Compiler & Optimization Flags (`platformio.ini:11-20`, `sdkconfig.defaults:59-61`):**
  - `-O3`, `-ffast-math`, `-fomit-frame-pointer`, `-finline-functions`, `-Werror=return-type`, `-Werror=format`
  - `-D LV_CONF_INCLUDE_SIMPLE`, `-D LV_KCONFIG_IGNORE`, `-I main`
  - `CONFIG_COMPILER_OPTIMIZATION_PERF=y`, `CONFIG_COMPILER_OPTIMIZATION_ASSERTIONS_DISABLE=y`, `CONFIG_BOOTLOADER_COMPILER_OPTIMIZATION_PERF=y`
- **External Libraries:**
  - **LVGL v8.4.0** (`components/lvgl/lvgl.h:16-18`) — local component in `components/lvgl/`.
  - **ESP-IDF built-ins:** NimBLE (`CONFIG_BT_NIMBLE_ENABLED=y`), `esp_pm`, `esp_wifi`, `esp_timer`, `nvs_flash`, `driver/spi_master`, `driver/i2c_master`.
- **Board Configuration:** `boards/esp32s3_n16r8.json` (`qio_opi`, `f_cpu=240MHz`, `f_flash=80MHz`, `16MB` flash, `460800` upload baud).
- **Key `sdkconfig.defaults` Settings:**
  - `CONFIG_FREERTOS_HZ=1000`, `CONFIG_ESP_TASK_WDT_TIMEOUT_S=5`, `CONFIG_ESP_TASK_WDT_CHECK_IDLE_TASK_CPU1=n`
  - `CONFIG_SPIRAM=y`, `CONFIG_SPIRAM_MODE_OCT=y`, `CONFIG_SPIRAM_SPEED_80M=y`, `CONFIG_SPIRAM_MEMTEST=n`
  - `CONFIG_PM_ENABLE=y`, `CONFIG_PM_LIGHT_SLEEP_CALLBACKS=y`
  - `CONFIG_ESP_CONSOLE_USB_SERIAL_JTAG=y`, `CONFIG_ESP_CONSOLE_UART_NONE=y`
- **Build / Upload / Debug Commands:**
  - Build: `pio run -d <project_dir>`
  - Flash: `esptool.py --chip esp32s3 --port COM24 --baud 460800 write_flash 0x10000 .pio/build/esp32s3_n16r8/firmware.bin`
  - Serial CLI (`115200` baud over USB-Serial/JTAG): `heap`, `data`, `ramlog`, `imu`, `rtw`, `rtw pintest`, `i2cscan`, `batt`, `ls status` (`main/diag_cli.c`).
- **Current Firmware Size (observed on disk):**
  - `firmware.bin`: **2,904,720 bytes** (~2.77 MB, ~34.6% of `app0` 8 MB partition)
  - `firmware.elf`: **17,700,436 bytes**

---

# 4. Project Architecture

### Directory Tree (Simplified)
```text
ESP32s3_ESPIDF_Amoled_v1/
├── boards/esp32s3_n16r8.json      # Custom N16R8 board manifest
├── components/lvgl/               # LVGL 8.4.0 (+ active src/lv_conf.h)
├── docs/                          # FSD, High-FPS report, PCB test report
├── main/
│   ├── main.c                     # app_main, deep-sleep gate, ISRs, RTW, system_event_task
│   ├── ui_integration.c/.h        # LVGL init, DMA buffers, flush_cb, profiler, lvgl_task
│   ├── display_co5300.c/.h        # 80MHz QSPI CO5300 driver + TE V-Sync + async DMA
│   ├── touch_cst9217.c/.h         # CST9217 200Hz touch task + I2C bus/mutex owner
│   ├── pwr_manager.c/.h           # DFS (80-240MHz), Light Sleep locks, inactivity SM
│   ├── ble_manager.c/.h           # NimBLE 5.0 GATT (0xFFE0-0xFFE4)
│   ├── wifi_manager.c/.h          # Lazy Wi-Fi STA/scan manager
│   ├── data_model.c/.h            # Thread-safe state store, NVS & RTC step persistence
│   ├── max17048.c/.h              # Fuel gauge driver (0x36)
│   ├── max30103.c/.h              # HR/SpO2 sensor task + PSRAM PPG ring (0x57)
│   ├── lsm6dso.c/.h               # IMU driver + pedometer + gyro (0x6A)
│   ├── diag_cli.c/.h              # USB-Serial/JTAG diagnostic CLI
│   ├── app_clock.c / app_util.c / app_memo.c
│   └── ui/                        # LVGL screens, fonts, icons, gestures, AOD, call, camera, music
├── partitions.csv                 # 16MB partition table
├── platformio.ini                 # Build & optimization flags
└── sdkconfig.defaults             # ESP-IDF Kconfig defaults
```

### Architecture & Module Interaction
```mermaid
flowchart LR
    subgraph Core0["Core 0 (Protocol & I/O)"]
        BLE["ble_manager (NimBLE Pri 3)"]
        TOUCH["touch_task (200Hz Pri 3)"]
        PWR["pwr_state_task (Pri 4)"]
        EVT["system_event_task (Pri 3)"]
        HR["max30103_task (on-demand)"]
    end

    subgraph Core1["Core 1 (Graphics & Display)"]
        LVGL["lvgl_display_task (Pri 5)"]
        DISP["display_co5300 (80MHz QSPI DMA)"]
    end

    DM["data_model (Mutex + NVS/RTC)"]
    I2C["I2C0 Bus (i2c_bus_mutex)"]

    TOUCH --> I2C
    EVT --> I2C
    HR --> I2C
    BLE -->|Callbacks + Notify| EVT
    BLE -->|Direct Setter| DM
    EVT -->|Pending Flags| LVGL
    TOUCH -->|touch_mutex| LVGL
    LVGL -->|Slice DMA + TE| DISP
    PWR -->|DFS + Light Sleep| Core0
    PWR -->|Park / Wake| LVGL
```

- **Entry Point & Boot Sequence (`main/main.c:1550-1796`):**
  1. Deep-sleep wake guard: if `ESP_RST_DEEPSLEEP`, keeps AMOLED off and polls `BTN_7` for 2.0s hold; aborts back to deep sleep if released early (`main/main.c:1515-1560`).
  2. USB-Serial/JTAG VFS setup -> `nvs_flash_init()` -> `dm_init()` -> `pwr_manager_init()`.
  3. `ble_manager_init("WatchForge-S3")` + callback registration (`main/main.c:1600-1625`).
  4. Hardware reset of shared `LCD_RST_PIN` (GPIO 3) + `LCD_EN_PIN` (GPIO 8) -> `touch_cst9217_init()` -> `max17048_init()` -> `lsm6dso_init()` -> `shutdown_idle_peripherals()` (`main/main.c:1628-1669`).
  5. `restore_rtc_nvs()` -> `ui_integration_init()` (initializes CO5300, LVGL, double buffers, UI, and spawns `lvgl_task` on Core 1) (`main/main.c:1681-1682`).
  6. Creates 10 `esp_timer` handles + `system_event_task` (Core 0) + GPIO ISRs -> `pwr_state_init()` -> `diag_cli_init()` (`main/main.c:1688-1793`).
- **State & Event Management:**
  - `data_model.c` owns shared watch state (`s_dm`) protected by `s_dm_mux`, with 2s debounced NVS flush (`s_dm_nvs_timer`) and `RTC_DATA_ATTR` step cache.
  - Cross-task UI updates use atomic/volatile pending flags (`s_refresh_live_pending`, `s_music_refresh_pending`, `s_camera_refresh_pending`, `s_call_popup_pending`) consumed inside `lvgl_display_task` (`main/ui_integration.c:553-577`), preventing LVGL calls from BLE/sensor tasks.

---

# 5. Graphics and Rendering Engine

- **Framework:** **LVGL v8.4.0** (`components/lvgl/lvgl.h:16-18`).
- **Active `lv_conf.h` (`components/lvgl/src/lv_conf.h:1-70`):**
  - `LV_COLOR_DEPTH 16`, `LV_COLOR_16_SWAP 1` (big-endian RGB565 for CO5300 QSPI).
  - `LV_ATTRIBUTE_FAST_MEM IRAM_ATTR` (places hot software blend/mask/fill/draw functions in IRAM).
  - `LV_MEM_CUSTOM 1` using `heap_caps_malloc_prefer(..., MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT)` so LVGL object/style heap resides in 80 MHz Octal PSRAM.
  - `LV_DISP_DEF_REFR_PERIOD 5` (5 ms), `LV_INDEV_DEF_READ_PERIOD 5` (5 ms), `LV_IMG_CACHE_DEF_SIZE 16`, `LV_USE_LOG 0`.
  - *(Note: `main/lv_conf.h` exists in the repo with `LV_MEM_CUSTOM 0`, but `components/lvgl/src/lv_conf.h` takes precedence via relative include in `lv_conf_internal.h`.)*
- **Display Driver (`main/display_co5300.c`):**
  - `SPI2_HOST` @ **80 MHz QSPI** half-duplex, manual `CS` (`GPIO 10`), `queue_size = 8`, `max_transfer_sz = 410*502*2 + 64` bytes (`display_co5300.c:446-466`).
  - Commands (`0x2A` CASET, `0x2B` PASET, `0x2C` RAMWR, `0x51` brightness) sent via `spi_device_polling_transmit` (`1-1-1` SPI, cmd `0x02`).
  - Pixel streams sent via `display_draw_bitmap_async()` (`display_co5300.c:324-389`): splits the slice into chunks of up to `MAX_DMA_CHUNK = 32000` bytes (`s_async_trans_pool[4]`), sending `0x32` + addr `0x003C00` on chunk 0 (`SPI_TRANS_MODE_QIO`) and suppressing cmd/addr on subsequent chunks (`SPI_TRANS_VARIABLE_CMD | _ADDR | _DUMMY`). Final chunk (`user = (void*)1`) triggers `spi_post_transfer_cb` in IRAM to raise `CS` and signal `s_dma_flush_sem`.
- **Framebuffer & Buffering (`main/ui_integration.c:32, 767-798`):**
  - **Double-buffered partial/band rendering** (`full_refresh = 0`, `direct_mode = 0`).
  - Requests `LVGL_BUF_LINES = 80` lines (`410 × 80 × 2 = 65,600 B` each) in `MALLOC_CAP_INTERNAL | MALLOC_CAP_DMA`, stepping down by 4 lines until `>= 40 KB` Internal RAM remains (`ui_integration.c:774-782`). Per `OPTIMIZATION_HIGH_FPS_V1.md:59`, this settles at **64 lines** (`52,480 B × 2` = **104,960 B** total, **8 bands per full 502-row frame**).
  - `my_rounder_cb` (`ui_integration.c:153-160`) aligns `x1` even and `x2` odd (2-pixel width alignment required by CO5300).
- **TE V-Sync & Bandwidth:**
  - `TE` (`GPIO 21`) rising-edge ISR records `s_last_te_time_us` and gives `s_te_sem` (`display_co5300.c:50-59`).
  - `my_disp_flush()` waits for any previous in-flight slice (`display_wait_flush_done()`), applies pending brightness, and **only on `area->y1 == 0`** calls `display_wait_te_smart()` (`SMART_TE_WINDOW_US = 6000 us` window; otherwise waits up to 18 ms for next TE) (`ui_integration.c:185-204`, `display_co5300.c:76-92`).
  - **Theoretical 80 MHz QSPI full-frame time:** `410 × 502 × 16 bits / 320 Mbps = 10.29 ms`; **measured** concurrent DMA transfer is `10.78 ms` (`95.5%` bus efficiency) (`docs/OPTIMIZATION_HIGH_FPS_V1.md:35`).
- **Tick & Scheduling (`main/ui_integration.c:579, 691-696, 759-764`):**
  - 1 ms `esp_timer` (`lv_tick_task`) calls `lv_tick_inc(1)`.
  - `lvgl_display_task` (Core 1, Pri 5) takes `lvgl_mutex` (10 ms timeout), drains pending UI flags, runs `lv_timer_handler()`, applies pending brightness, releases mutex, and sleeps `min(delay_ms, 5)` ms (`taskYIELD()` if `delay_ms == 0`).
- **Idle Behavior:** Dirty-check caching in `ui_update_time()`, `ui_update_battery()`, and `ui_update_health()` prevents redundant invalidations when values haven't changed -> **`0.0 FPS / 0% CPU`** during idle (`ui_integration.c:861-909`, `docs/OPTIMIZATION_HIGH_FPS_V1.md:26`).
- **Lifecycle of 1 Frame (State Change -> Pixels on Panel):**
  1. Event/timer updates `data_model` and sets pending flag (or LVGL `indev`/animation marks dirty area).
  2. `lvgl_display_task` wakes on Core 1, takes `lvgl_mutex`, calls `ui_*_refresh()` -> `lv_label_set_text` / `lv_obj_set_pos` invalidates dirty bounding box.
  3. `lv_timer_handler()` steps active `lv_anim_t`, expands dirty regions via `my_rounder_cb`, and renders band-by-band into `buf1` (while `buf2` may be transferring over DMA) using IRAM blend routines (`fill_normal`, `map_normal`).
  4. `my_disp_flush()` drains any previous slice (`display_wait_flush_done()`), syncs to TE if `y1 == 0`, calls `display_draw_bitmap_async()` (`0x2A/0x2B/0x2C` + queued QSPI DMA), and immediately calls `lv_disp_flush_ready()` so LVGL starts rendering the next band into the second buffer.
  5. GDMA finishes -> `spi_post_transfer_cb` raises `CS` and signals `s_dma_flush_sem`.

---

# 6. User Interface and Animations

- **Core 5-Tile Architecture (`main/ui/ui_core.c`, `main/ui_integration.c:70-79`):**
  - `lv_tileview` (`ui_main_tileview`) on `ui_scr_main`:
    - `(0, 1)` App Launcher
    - `(1, 1)` Watchface Home (6 selectable watchfaces persisted in NVS `wf_idx`, `main/ui/ui.c:6-37`)
    - `(2, 1)` Widgets
    - `(1, 0)` Notifications
    - `(1, 2)` Control Center (brightness slider, DND, RTW toggle, etc.)
- **40+ Lazy Sub-Apps (`main/ui/ui_apps.c:2017-2062`):**
  - Notifications (`notif_detail`, `notif_empty`, `notif_reply`, `notif_reply_kb`), Activity (`activity_main/empty`), Health HR & SpO2 (`health_hr_*`, `health_spo2_*`), Clock (`clock_alarm`, `clock_alarm_edit`, `clock_timer_*`, `clock_stopwatch`), Calculator (`calc_basic`, `calc_tools`), Voice Memo (`memo_*`), Music (`music_player`, `music_library`, `music_search_kb`, `music_nothing`), Find Phone (`find_phone_*`), Flashlight, Camera Remote (`camera_remote`), Settings (`settings_main`, `set_connection`, `set_display`, `set_display_sc`, `set_sound`, `set_health`, `set_battery`, `set_system`, `set_about`), System (`sys_confirm`, `sys_pairing`, `sys_ota`).
  - Overlays on `lv_layer_top()`: Incoming Call (`ui_call.c`), Edge Gesture pills (`ui_gesture.c`), Volume HUD.
  - Dedicated AOD Screen: `s_aod_scr` (`ui_aod.c`).
- **Gestures & Navigation (`main/ui/ui_gesture.c`):**
  - Left-edge swipe (`x <= 34 px`, `dx >= 36 px`) triggers `ui_apps_go_back()` with 15 ms haptic pulse.
  - Bottom-edge swipe (`y >= 466 px`, `up >= 36 px`) triggers `ui_apps_close_to_home()` / `ui_return_home_screen()`.
  - Suppresses `LV_INDEV_STATE_PR` immediately on edge-down so clicks never leak to underlying widgets (`ui_gesture.c:111-117`).
- **Animations & Frame Overrun Behavior:**
  - Uses LVGL's built-in `lv_anim` + `lv_tick_inc(1)` timebase (e.g., `lv_obj_set_tile_id(..., LV_ANIM_ON)`, `lv_scr_load_anim(..., 160, 0, true)`).
  - Because `lv_anim` advances by elapsed `lv_tick` ms rather than fixed frame count, when a heavy 2-tile swipe frame takes `~32 ms` instead of `16.67 ms`, LVGL skips intermediate positions to preserve wall-clock duration, resulting in visible **20–26 FPS** motion rather than slow-motion playback.

---

# 7. Touch and Input Processing

- **Touch Driver (`main/touch_cst9217.c`):**
  - `CST9217` @ `0x5A` (`I2C_NUM_0`, `100 kHz`), shared `i2c_bus_mutex`.
  - Read protocol (`cst9217_read_reg`, lines 40–49): write 16-bit reg `0xD000` (STOP), **`esp_rom_delay_us(1000)`** (1 ms mandatory delay), read 10 bytes. Validates `buf[6] == 0xAB` and status `0x06`/`0x01`/`0x02`.
  - **Active Mode:** Polling-based `touch_task` pinned to **Core 0, Priority 3** at **200 Hz** (`vTaskDelay(pdMS_TO_TICKS(5))`, line 197), updating `last_x`, `last_y`, `touch_pressed` under `touch_mutex` (`portMAX_DELAY`) and calling `pwr_state_notify_activity()`. Includes auto-reconnect (`0x5A/0x15/0x5D/0x14/0x7E`) after 30 consecutive failures.
  - **Sleep Mode:** `touch_cst9217_sleep_ex(keep_wake_irq)` parks `touch_task` on `s_touch_wake_sem`. `TOUCH_INT_PIN` (GPIO 4) is armed as `GPIO_INTR_LOW_LEVEL` Light Sleep wakeup + `GPIO_INTR_NEGEDGE` ISR when AOD or Double-Tap Wake is enabled (`main/main.c:663-673`).
- **LVGL Input Pipeline (`main/ui_integration.c:243-259`):**
  - `indev_drv.read_cb = my_touch_read_cb` (`LV_INDEV_DEF_READ_PERIOD = 5 ms`), `long_press_time = 800 ms`.
  - Calls `touch_read(&tx, &ty)` -> `ui_gesture_process_touch(pressed, tx, ty)` -> passes `PR`/`REL` to LVGL. No coordinate filtering, Kalman smoothing, or touch-to-TE resampling is implemented.
- **Physical Buttons (`main/main.c:450-456, 918-1025`):**
  - `BTN_5` (GPIO 5: Vol+ / Next), `BTN_7` (GPIO 7: Wake / Home / Sleep / 2.5s hold -> Power Modal / Camera Shutter), `BTN_16` (GPIO 16: Vol- / Prev). `ANYEDGE` ISR -> `NOTIFY_BTN_ISR` -> 25 ms `esp_timer` debounce.
- **Touch Event Trace (Physical Finger -> Display Update):**
  1. `touch_task` (Core 0) polls `0xD000` (1 ms ROM delay + I2C @ 100 kHz) -> updates `last_x/y` under `touch_mutex`.
  2. Within <= 5 ms, `lvgl_display_task` (Core 1) runs `lv_timer_handler()` -> `my_touch_read_cb()` -> `ui_gesture_process_touch()`.
  3. LVGL updates widget state / scrolls `lv_tileview` -> renders dirty bands -> `my_disp_flush()` syncs to TE and queues QSPI DMA -> pixels appear within 1 frame (~16.7–32 ms depending on render complexity).

---

# 8. CPU, Multithreading, and FreeRTOS

| Task | Responsibility | Core | Priority | Stack | Cadence / Trigger | Source |
| --- | --- | --- | --- | --- | --- | --- |
| `lvgl_task` | LVGL rendering, anims, UI pending flags, QSPI flush | **1** | **5** | 12,288 B | ~5 ms / `delay_ms` (parked in sleep) | `ui_integration.c:831` |
| `pwr_state` | Power state machine (`ACTIVE`/`DIM`/`OFF`), NVS flush | **0** | **4** | 4,096 B | Queue-driven (`s_pwr_queue`) | `pwr_manager.c:261` |
| `touch_task` | CST9217 I2C polling & auto-recovery | **0** | **3** | 4,096 B | 200 Hz (`5 ms` delay, parked in sleep) | `touch_cst9217.c:376` |
| `sys_evt_btn` | Buttons, RTW poll, AOD ticks, BLE call/wake events | **0** | **3** | 4,096 B | `xTaskNotifyWait` event-driven | `main.c:1709` |
| `ble_host_task` | NimBLE 5.0 host event loop | **0** | **3** | NimBLE default | Event-driven | `ble_manager.c:548` |
| `max30103_meas` | Red+IR FIFO read & HR/SpO2 DSP | **0** | **2** | 4,096 B | On-demand (`50 ms` loop while measuring) | `max30103.c` |
| `diag_cli` | USB-Serial/JTAG interactive command parser | **0** | **1** | — | Suspended in Light Sleep | `diag_cli.c` |

- **Core Utilization:** Core 1 is dedicated almost exclusively to `lvgl_task` (`CONFIG_ESP_TASK_WDT_CHECK_IDLE_TASK_CPU1=n`, `sdkconfig.defaults:50`) so rendering never contends with BLE/I2C/PM tasks on Core 0. However, Core 0 is idle during heavy Core 1 LVGL software rendering (no dual-core parallel band rendering).
- **Synchronization & Race Risks:**
  - `lvgl_mutex`: taken by `lvgl_task` (10 ms) and `ui_integration` helpers (10–100 ms).
  - `i2c_bus_mutex`: protects `I2C_NUM_0` across `touch_task`, `sys_evt_btn` (MAX17048, LSM6DSO), and `max30103_meas`. **Note:** `touch_task` holds `i2c_bus_mutex` across `esp_rom_delay_us(1000)` on every 5 ms poll (~20% bus lock occupancy).
  - `touch_mutex`: `touch_read()` uses `portMAX_DELAY` (`touch_cst9217.c:398`), though critical section is just 3 scalar assignments.
  - `pm_light_sleep_exit_cb` (`main.c:458-486`): IRAM callback dispatches `NOTIFY_BTN_ISR`, `NOTIFY_TOUCH_WAKE_ISR`, or `NOTIFY_GYRO_ISR` upon Light Sleep exit.

---

# 9. Memory Management

| Allocation / Region | Size | Location | Purpose | Lifetime | Source |
| --- | --- | --- | --- | --- | --- |
| **LVGL Draw Buffers (`buf1`, `buf2`)** | `52,480 B × 2` (`104,960 B` @ 64 lines; tries 80 lines) | **Internal DMA SRAM** | Double-buffered QSPI DMA slice rendering | Permanent | `ui_integration.c:767-784`, `OPTIMIZATION_HIGH_FPS_V1.md:59` |
| **LVGL Object/Style Heap** | Dynamic (`LV_MEM_CUSTOM=1`) | **PSRAM** (fallback Internal) | Widgets, styles, tileview, labels, timers | Dynamic (boot + lazy sub-apps) | `components/lvgl/src/lv_conf.h:15-22` |
| **Task Stacks** | `12,288 + 4×4,096 + NimBLE + CLI` (~35–40 KB+) | **Internal SRAM** | FreeRTOS task stacks | Permanent / on-demand | `ui_integration.c`, `main.c`, `pwr_manager.c` |
| **Album Art JPEG/RGB/Work Buffers** | `ART_JPG_MAX_BYTES` + `64×64×2` (`8,192 B`) + `3,100 B` | **PSRAM** | BLE album art reassembly & TJpgDec decode | Lazy / permanent once allocated | `ui_music.c:104-106` |
| **YT Music Track & Playlist Cache** | `YT_LIST_MAX` structs | **PSRAM** | Current page of YT Music tracks/playlists (<=25 UI rows) | Lazy / permanent | `ui_music.c:107-108` |
| **MAX30103 PPG Ring** | `256 × 2 = 512 B` | **PSRAM** | Downsampled PPG waveform samples | Permanent once init | `max30103.c:37` |
| **Profiler Sample Array (`s_prof_samples`)** | `500 × 32 B = 16,000 B` | **Internal BSS (.bss)** | Deep frame profiler buffer (even when `diag_phase=3`!) | Permanent | `ui_integration.c:105-132` |
| **RAM Sleep Log (`diag_ram_log`)** | `8,192 B` | **Internal RAM** | Circular sleep/event diagnostic log | Permanent | `COM24` `ramlog` output |

- **Observed Free Heap (`COM24` `heap` output & `OPTIMIZATION_HIGH_FPS_V1.md:36`):**
  - **Internal Free SRAM:** `~25,396 – 27,648 B` (`Min: ~21,152 B`)
  - **DMA Free SRAM:** `~17,664 – 20,480 B`
  - **PSRAM Free:** `~8,329,852 B` (~7.94 MB free out of 8 MB)
- **Risks:**
  - Leaving `s_prof_samples[500]` (16 KB) statically allocated in Internal BSS consumes scarce DMA/Internal RAM even in production (`diag_phase = 3`).
  - `touch_cst9217_sleep_ex()` / `display_fill_screen()` use `portMAX_DELAY` or temporary DMA allocations (`display_fill_screen`: `410 × 20 × 2 = 16,400 B` at boot only).

---

# 10. Power Management and Battery

- **Power Architecture (`main/pwr_manager.c`):**
  - `esp_pm_configure`: `max_freq_mhz = 240`, `min_freq_mhz = 80`, `light_sleep_enable = true` (`pwr_manager.c:205-209`).
  - `PWR_STATE_ACTIVE`: holds `ESP_PM_CPU_FREQ_MAX` (240 MHz) + `ESP_PM_NO_LIGHT_SLEEP`.
  - `PWR_STATE_DIM`: 5 s before timeout, drops brightness to `DIM_BRIGHTNESS = 51` (~20%).
  - `PWR_STATE_OFF`: parks `lvgl_task` & `touch_task`, stops `s_tick_timer`, disables `s_ui_sec_timer`, releases active PM locks -> auto Light Sleep (blocked only when USB is active or temp locks held).
- **Brightness Control:** CO5300 DCS `0x51` staged non-blockingly via `display_set_brightness()` and applied safely when SPI DMA is idle (`display_co5300.c:188-202`).
- **Always-On Display (`main/ui/ui_aod.c`, `main/main.c:768-794, 1182-1275`):**
  - Modes: `OFF`, `1 Min`, `5 Min`, `15 Min`, `Full Active`; brightness clamped `15%–45%`.
  - **Burn-in protection:** pure `#000000` background, stacked Doto 112px clock, 9-point orbital pixel shift (`[-8, +8]` px) every minute, auto-hides music controls after 30 s pause, stillness cutoff (15 min), low-battery cutoff (`<15%` SoC).
  - **Sleep waking:** `s_aod_min_timer` aligned to next minute boundary; plus `s_rtw_poll_timer` (`80 ms`) when RTW is enabled.
- **Wake-up Sources:** `BTN_5`/`BTN_7`/`BTN_16` (`LOW_LEVEL`), `TOUCH_INT` (`LOW_LEVEL` when AOD/DTAP enabled), `GYRO_INT` (`HIGH_LEVEL` when RTW enabled, though `GPIO15` is currently `WIRED=NO`), and `esp_timer` (AOD minute tick, RTW poll). Deep sleep wakes only on `BTN_7` (`EXT1 ANY_LOW`) with mandatory 2.0s hold-to-wake (`main/main.c:1515-1560`).
- **Battery & Charging:** `MAX17048` (`0x36`) median-5 filtered voltage/SoC + `C-RATE`; `LTC4054` `CHRG_STAT` (GPIO 1) + `CHRG_EN` (GPIO 42) with 80%/76% hysteresis (`main/main.c:88-120, 707-726`).
- **Unnecessary Idle/Off Activity:**
  - When `RTW` is enabled, `s_rtw_poll_timer` wakes Core 0 every **80 ms** (12.5 Hz) during `PWR_STATE_OFF` to poll LSM6DSO over I2C (`main/main.c:78, 871-878`) because `GPIO15` hardware interrupt is unwired (`WIRED=NO`).
  - BLE connection intervals relax to `200 ms` with slave latency `4` when screen is off (`ble_manager.c`, `COM24` `ramlog`).

---

# 11. Connectivity and Background Services

- **BLE (`main/ble_manager.c`):** NimBLE 5.0 GATT Service `0xFFE0`:
  - `0xFFE1` (Read/Notify): 8-byte binary telemetry (`bpm`, `spo2`, `batt%`, `steps`).
  - `0xFFE2` (Write/Read): 6-byte binary time sync (`epoch_le32` + `tz_offset_min_le16`).
  - `0xFFE3` (Write): Text/chunked command channel for `NTF|`, `NTFX|`, `REPLYOK|`, `MEDIA|`, `ART_START/CHUNK/END`, `MEDIA_PL_LIST|`, `MEDIA_PAGE|`, `MEDIA_LIST|`, `CAM_STATE|`, `CALL_INCOMING|`, `CALL_ENDED`, `WX|`, `VOL|`, `CMD|FIND_WATCH|`. Watch-to-phone commands (`MEDIA|*`, `CMD|VOL_*`, `CAM_*`, `CALL_ANSWER/DECLINE`, `REPLY|*`) are sent via `ble_manager_send_cmd()`.
  - `0xFFE4` (Write): Wi-Fi provisioning (`SSID|PASS`).
- **Wi-Fi (`main/wifi_manager.c`):** Lazy-initialized (`wifi_manager_init()` only called on user scan/connect); disconnected by default to save RAM and battery.
- **Storage:** NVS (`watch_dm`, `watch_cfg`, `rtc_epoch`) + `storage` SPIFFS partition (`896 KB` in `partitions.csv`, currently unused by core UI).

---

# 12. Current Performance

*(Values below are strictly separated between **Measured** from `docs/OPTIMIZATION_HIGH_FPS_V1.md` / `COM24` logs, **Calculated** from hardware specs, and **Unknown**.)*

| Metric | Current Value | Category | Measurement Method / Evidence |
| --- | --- | --- | --- |
| **Idle FPS** | `0.0 FPS` (`0%` CPU) | **Measured** | `ui_integration.c` Phase 1 benchmark (`OPTIMIZATION_HIGH_FPS_V1.md:26`) |
| **Animation / Swipe FPS** | `16.6 – 26.3 FPS` (full 2-tile swipe) | **Measured** | `COM24` `N=500` frames (`OPTIMIZATION_HIGH_FPS_V1.md:14, 26`) |
| **Scrolling FPS** | Unknown (partial scroll faster than 2-tile swipe) | **Unknown** | Measure with `diag_phase=2` while scrolling `ui_apps` list |
| **Average Frame Time (Swipe)** | `32.12 ms` (`27.32 ms` CPU + `3.72 ms` TE + `1.08 ms` SPI/DMA wait) | **Measured** | `N=500` swipe frames (`OPTIMIZATION_HIGH_FPS_V1.md:28-34`) |
| **P95 / Worst Frame Time** | Max CPU render `36.67 ms` (total P95/max not printed in summary) | **Measured / Partial** | `OPTIMIZATION_HIGH_FPS_V1.md:29` (`print_diagnostics_report()` computes `p95`/`p99`) |
| **Dropped Frames** | Unknown exact count during swipe | **Unknown** | Compare `s_full_rendered_frames` vs elapsed 60 Hz TE ticks |
| **Display Transfer Time (Full)** | `10.78 ms` (theoretical `10.29 ms` @ 80 MHz QSPI) | **Measured / Calculated** | `OPTIMIZATION_HIGH_FPS_V1.md:35` |
| **Rendering Time (CPU)** | `27.32 ms` avg (min `0.00`, max `36.67`, std `5.32`) | **Measured** | `OPTIMIZATION_HIGH_FPS_V1.md:29` |
| **Touch Latency** | `<= 5–10 ms` polling + `1–2 frames` display | **Calculated** | `200 Hz` poll (`5 ms`) + `LV_INDEV_DEF_READ_PERIOD=5 ms` |
| **CPU Usage per Core** | Core 1: `0%` idle, high during swipe; Core 0: low (BLE + 200 Hz touch) | **Measured / Estimated** | `lv_timer_get_idle()` in `ui_integration.c:623` |
| **Internal RAM Free / DMA Free** | `25,396 – 27,648 B` / `17,664 – 20,480 B` | **Measured** | `COM24` `heap` command & `OPTIMIZATION_HIGH_FPS_V1.md:36` |
| **PSRAM Free** | `8,329,852 B` (~7.94 MB free / 8 MB) | **Measured** | `COM24` `heap` command |
| **Boot Time** | `~761 ms` to `BOOT` log + UI init | **Measured** | `COM24` `ramlog` (`[761] BOOT wakeup_causes=0x00000001`) |
| **Wake-up Latency** | `101.5 – 124.7 ms` (from AOD); `463.8 – 483.2 ms` (from Screen Off) | **Measured** | `COM24` `ramlog` (`wake_lat=101500 us` AOD, `464803 us` DTAP, `463845 us` BTN) |
| **Active / Idle / Sleep Power** | Unknown (mA not measured) | **Unknown** | Measure with inline USB/battery power profiler (e.g. Nordic PPK2) |

---

# 13. Performance Bottlenecks

### Confirmed Bottlenecks
1. **LVGL Software CPU Rendering Complexity (`27.32 ms`, 85.0% of frame time):**
   - **Location:** `main/ui/ui.c`, `main/ui/ui_core.c`, `main/ui_integration.c:579`.
   - **Evidence:** `OPTIMIZATION_HIGH_FPS_V1.md:12, 28-29` (`Pearson r` correlation analysis in `ui_integration.c:488-493` showed CPU render time is the dominant driver of frame time). During `lv_tileview` swipes, LVGL renders 2 full `410×502` tiles (~30–40 widgets × 8 bands) on 1 core (`Core 1`).
2. **Double-Buffered Internal DMA SRAM Ceiling (`64 lines` vs `80` requested):**
   - **Location:** `main/ui_integration.c:32, 771-784`.
   - **Evidence:** Leaving `16 KB` `s_prof_samples` (`ui_integration.c:132`) and `8 KB` `diag_ram_log` in Internal RAM leaves only `~25–27 KB` free Internal RAM, forcing the allocator to drop from 80 lines to 64 lines (8 bands/frame).
3. **Cold Wake Latency (`~464–483 ms` from Screen Off):**
   - **Location:** `main/main.c:856-866`, `main/display_co5300.c:224-250`, `main/touch_cst9217.c:438-482`.
   - **Evidence:** `COM24` `ramlog` (`wake_lat=464803 us`). Caused by sequential `vTaskDelay` waits: 30 ms RST low + 150 ms reset recovery + 20 ms INT release + 120 ms CO5300 `0x11` Sleep Out + Frame 1 render + 20 ms `0x29` Display ON.
4. **Shadowed `lv_conf.h` Hazard:**
   - **Location:** `main/lv_conf.h` (`LV_MEM_CUSTOM 0`) vs `components/lvgl/src/lv_conf.h` (`LV_MEM_CUSTOM 1`).
   - **Evidence:** `docs/OPTIMIZATION_HIGH_FPS_V1.md:42-53`. Any tool/developer editing `main/lv_conf.h` sees zero effect.

### Suspected / Secondary Bottlenecks
5. **200 Hz I2C Touch Polling + 1 ms Blocking Delay (`touch_cst9217.c:46, 197`):**
   - `esp_rom_delay_us(1000)` busy-waits 1 ms inside `i2c_bus_mutex` 200 times/sec (~20% of Core 0 time / I2C lock time when finger is polled, even when idle/not touched!). Switching to `TOUCH_INT_PIN` (GPIO 4) DRDY interrupt in active mode would eliminate 200 I2C polls/sec when untouched.
6. **80 ms RTW I2C Polling During Sleep (`main/main.c:78, 871-875`):**
   - Because `GPIO15` is `WIRED=NO`, `s_rtw_poll_timer` wakes Core 0 every 80 ms during sleep when RTW is enabled, increasing standby power draw compared to hardware `INT1` wake-on-motion.
7. **256-byte `str_buf` on `0xFFE3` (`ble_manager.c:140`):**
   - Sufficient for current text commands, but limits single-packet metadata length.

---

# 14. Comparison With HaloWatch

Inspected directly from [`HaloWatch`](https://github.com/PopaSpinka/HaloWatch) (`README.md`, `Halo.h`, `halo_frame.cpp`, `halo_display.cpp`, `halo_touch.cpp`):

| Technique | Our Implementation (`WatchForge`) | `HaloWatch` Implementation | Compatibility | Potential Benefit | Adaptation Difficulty |
| --- | --- | --- | --- | --- | --- |
| **Graphics Engine** | LVGL 8.4.0 (`full_refresh=0`, object tree) | Custom `Halo` immediate/retained band renderer (no LVGL) | **4. Replacement only** | Very High (60 FPS swipes) | Very High (40+ screens to rewrite) |
| **Band-Based + Dirty-Col Rendering** | 64-line LVGL bands (full width per dirty rect) | 16-row bands (`HALO_ROWS=16`), per-band `dmg_x0..dmg_x1` column union (`halo_frame.cpp:45-70`) | **4. Replacement / LVGL internal** | High | High |
| **Dual-Core Rendering** | Core 1 renders, Core 0 does I/O/BLE | Core 1 + Core 0 split each wide band dynamically (`halo_frame.cpp:6-9`) | **3. Significant arch change** | High (~1.7–1.9× render speedup) | High (LVGL v8 is single-threaded) |
| **Custom IRAM QSPI/GDMA Driver** | ESP-IDF `spi_master` queued transactions (`display_co5300.c:324-389`) | Direct `GPSPI2` + `GDMA` register/EOF ISR bypass (`halo_display.cpp:58-155`) | **2. Minor–Medium mods** | Low–Mod (`spi_cmd` already only `0.55 ms`, DMA `95.5%` efficient) | Medium |
| **TE V-Sync & Frame Pacing** | Wait TE at `y1==0` (`SMART_TE_WINDOW_US=6000`) | Ahead-of-scan vs behind-scan estimator + TE-locked anim clock (`halo_frame.cpp:15-31`) | **2. Minor mods** | Medium (eliminates mid-swipe jitter) | Medium |
| **Interrupt-Driven Touch + Resampling** | 200 Hz `vTaskDelay(5)` polling (`touch_cst9217.c:197`) | `GPIO` INT ISR wakes `touch_task` + 8-sample ring resampled at TE-delta (`halo_touch.cpp:68-87`) | **2. Minor mods** | High (smoother drag + lower idle Core 0 load) | Low–Medium |
| **Physics Springs** | LVGL ease curves (`lv_anim`) | Analytical Wear OS springs (`halo_frame.cpp`, `README.md:109-110`) | **2. Minor mods** | Medium | Medium |
| **Zero Idle Rendering** | Dirty-check caching (`0.0 FPS / 0% CPU`) | Only redraws damaged regions (`0` frames when idle) | **1. Already achieved** | Already 0% idle | N/A |
| **Always-On Display** | Dedicated `ui_aod` screen + 1-min timer + orbital shift | Same concept: dim face + 1-min wake + pixel shift (~10% / 8h) (`README.md:36-40`) | **1. Already achieved** | Comparable | N/A |
| **Light Sleep Fast Wake** | `101 ms` (AOD) / `464 ms` (Off, due to `RST` pulse) | `~20–35 ms` (keeps panel/touch alive without `RST` pulse) (`README.md:106`) | **2. Minor mods** | High (4× faster wake) | Low–Medium |
| **Memory Allocation** | LVGL heap in PSRAM; `52KB×2` DMA buffers in SRAM | 3 × `15 KB` (16-row) DMA buffers in SRAM; minimal retained state (`Halo.h:39`) | **3. Arch-dependent** | Medium | Medium |

**Key Takeaway:** HaloWatch achieves 60 FPS across all animations because it has **no LVGL** (a custom immediate-mode 2D engine splitting 16-row bands across both cores) and **no BLE/Wi-Fi/HR tasks** competing on Core 0. Replacing LVGL in WatchForge would discard 40+ existing screens (`ui_apps.c` is 116 KB of LVGL code); therefore, targeted LVGL + driver optimizations are far more practical unless a full UI rewrite is desired.

---

# 15. Preliminary Optimization Opportunities

### Low-Risk Improvements (Preserve Existing Architecture)
1. **Eliminate Shadowed `lv_conf.h` Copies & Move `s_prof_samples` to PSRAM:**
   - **Approach:** Keep one canonical `lv_conf.h` (or symlink/sync build rule) and allocate `s_prof_samples` dynamically in PSRAM only when benchmarking.
   - **Benefit:** Frees **16 KB Internal SRAM**, allowing LVGL double buffers to reach `80 lines` (7 bands instead of 8) and leaving more DMA headroom. **Risk:** Very low.
2. **Interrupt-Driven Touch + Remove 1 ms Busy-Wait When Untouched:**
   - **Approach:** Use `TOUCH_INT_PIN` (GPIO 4) `NEGEDGE` ISR to wake `touch_task` instead of polling I2C 200 times/sec when no finger is on the glass (`touch_cst9217.c:197`).
   - **Benefit:** Eliminates 200 I2C transactions/sec and `200 × 1 ms` `i2c_bus_mutex` holds during idle screen-on time. **Risk:** Low (keep timeout fallback while finger is down).
3. **Skip Full Hardware `LCD_RST_PIN` Pulse on Light-Sleep Wake When Panel Was Only `SLPIN`:**
   - **Approach:** Only pulse `LCD_RST_PIN` (30+150 ms) if CST9217 I2C probe fails on wake; otherwise send `0x11` (`120 ms`) or keep `SLPOUT` in ultra-low-power AOD.
   - **Benefit:** Cuts Screen-Off wake latency from `~464 ms` down to `~150–200 ms`. **Risk:** Low–Medium (verify CST9217 recovery).

### Medium-Complexity Improvements
4. **Pre-Bake Complex Watchface/Widget Cards into RGB565 `lv_img` + Reduce Widgets per Tile:**
   - **Approach:** Replace stacked rounded containers (`lv_draw_mask_radius`) and gradients on `ui_core.c` / `ui.c` tiles with `TRUE_COLOR` RGB565 `lv_img` assets (per `docs/OPTIMIZATION_HIGH_FPS_V1.md:91-93`).
   - **Benefit:** Converts expensive per-band mask math into IRAM `map_normal` memcpy blits, pushing swipe FPS from `~26 FPS` toward `35–45+ FPS`. **Risk:** Medium (Flash footprint trade-off).
5. **Touch Resampling & TE-Aligned Animation Pacing:**
   - **Approach:** Timestamp touch samples in `touch_task` and linearly interpolate to `(next_te_us - offset)` inside `my_touch_read_cb()`, matching HaloWatch's drag smoothness.
   - **Benefit:** Eliminates uneven drag steps caused by 200 Hz poll vs 60 Hz TE phase beating. **Risk:** Medium.

### Advanced Improvements
6. **Hardware Repair of `LSM6DSO` + Re-enable Pure `GPIO15` INT1 Wake:**
   - **Approach:** Reflow/replace `LSM6DSO` and restore `GPIO15` connectivity so `s_rtw_poll_timer` (80 ms sleep wake) can be removed in favor of zero-CPU hardware wake-on-motion.
   - **Benefit:** Substantial standby battery savings. **Risk:** Hardware rework required.
7. **LVGL Dual-Core Software Rendering or Custom Tile Swipe Blitter:**
   - **Approach:** Either snapshot the two tiles into PSRAM/offscreen buffers before swipe animation and blit 16-row bands across Core 0 + Core 1 during the swipe, OR migrate only the TileView swipe compositor to a custom dual-core blitter while keeping LVGL for static/app screens.
   - **Benefit:** Approaches **60 FPS** tile transitions without rewriting the 40+ sub-apps. **Risk:** High (PSRAM bandwidth & cache coherency management).

---

# 16. Critical Source Code References

- **Application Entry & Boot (`app_main`):** `main/main.c:1508-1796`
- **Main Event Loop (`system_event_task`):** `main/main.c:918-1510`
- **Display Init (`display_co5300_init`):** `main/display_co5300.c:415-521`
- **Async QSPI DMA Flush (`display_draw_bitmap_async`, `my_disp_flush`):** `main/display_co5300.c:324-389`, `main/ui_integration.c:168-241`
- **Buffer Allocation & LVGL Init (`ui_integration_init`):** `main/ui_integration.c:741-843`
- **LVGL Render Loop & Profiler (`lvgl_display_task`):** `main/ui_integration.c:520-701`
- **Touch Driver & 200 Hz Task (`touch_task`, `touch_read_internal`):** `main/touch_cst9217.c:51-199`
- **Gesture Interceptor (`ui_gesture_process_touch`):** `main/ui/ui_gesture.c:97-184`
- **Power & Sleep State Machine (`pwr_state_task`, `pwr_on_enter_off`, `pwr_on_exit_off`):** `main/pwr_manager.c:122-197`, `main/main.c:816-948`
- **AOD & Orbital Shift (`ui_aod_update`, `ui_aod_hit_test`):** `main/ui/ui_aod.c:94-198`
- **BLE GATT & `0xFFE3` Parser (`gatt_svr_chr_access`):** `main/ble_manager.c:104-325`

---

# 17. Files Required for Further Analysis (`PROJECT_REVIEW.zip`)

Prioritized files included in `PROJECT_REVIEW.zip` (all credentials, `.git`, `.pio` build outputs, and unmodified third-party LVGL sources excluded; `components/lvgl/src/lv_conf.h` and `components/lvgl/lvgl.h` included for exact config verification):
1. **Audit & Docs:** `PROJECT_TECHNICAL_OVERVIEW.md`, `docs/OPTIMIZATION_HIGH_FPS_V1.md`, `docs/FSD_UI_Display_AMOLED_CO5300_ESPIDF.md`, `docs/PCB_Hardware_Test_Report.md`, `docs/WARNING.md`
2. **Build & Config:** `platformio.ini`, `partitions.csv`, `sdkconfig.defaults`, `CMakeLists.txt`, `dependencies.lock`, `boards/esp32s3_n16r8.json`, `main/CMakeLists.txt`, `main/lv_conf.h`, `components/lvgl/src/lv_conf.h`
3. **Core Engine & Drivers (`main/`):** `main.c`, `ui_integration.c/.h`, `display_co5300.c/.h`, `touch_cst9217.c/.h`, `pwr_manager.c/.h`, `ble_manager.c/.h`, `wifi_manager.c/.h`, `data_model.c/.h`, `max17048.c/.h`, `max30103.c/.h`, `lsm6dso.c/.h`, `diag_cli.c/.h`, `app_clock.c/.h`, `app_util.c/.h`, `app_memo.c/.h`
4. **UI Layer (`main/ui/`):** `ui.c/.h`, `ui_core.c/.h`, `ui_apps.c/.h`, `ui_gesture.c/.h`, `ui_aod.c/.h`, `ui_music.c/.h`, `ui_camera.c/.h`, `ui_call.c/.h`, `ui_notif.c/.h`, `ui_reply.c/.h`, `ui_helpers.h`
5. **Git Identifier:** `GIT_COMMIT.txt` (`c408f499d5948fb345d3e0a701bd38007384a577`)

---

# 18. Executive Summary

- **What the Project Does Well:** Clean separation of Core 0 (BLE/Touch/PM/Sensors) and Core 1 (LVGL + 80 MHz QSPI DMA), rock-solid TE V-Sync at frame start (`y1 == 0`) with 95.5% QSPI bus efficiency, zero-CPU idle rendering (`0.0 FPS / 0%`), comprehensive smartwatch feature set (BLE media/album art, YouTube Music, WhatsApp calls, camera remote, burn-in-safe AOD), and strong built-in diagnostic instrumentation (`diag_cli.c` + `ui_integration.c` profiler).
- **Five Biggest Technical Limitations:**
  1. Single-core LVGL v8 software rendering of complex rounded cards/fonts during full-screen 2-tile swipes (`27.32 ms` avg CPU, peaking at `16.6–26.3 FPS`).
  2. Tight Internal SRAM (`~25–27 KB` free), partly consumed by static diagnostic buffers (`16 KB` `s_prof_samples`) and limiting DMA draw buffers to `64 lines`.
  3. 4 duplicate `lv_conf.h` files causing configuration shadowing (`main/lv_conf.h` vs `components/lvgl/src/lv_conf.h`).
  4. Slow cold wake from Screen Off (`~464–483 ms`) due to unconditional 180 ms `LCD_RST_PIN` reset + 120 ms `SLPOUT` delays.
  5. Hardware-level `LSM6DSO` failure (`GPIO15` `WIRED=NO` and current `0x6A` I2C no-ACK), forcing `80 ms` polling fallback when RTW is enabled.
- **Most Likely Performance Bottleneck:** LVGL software pixel blending/masking (`lv_draw_mask_radius` & large font glyph rendering) on Core 1 during 2-tile `lv_tileview` swipes (`85.0%` of total frame time).
- **Largest Potential Optimization Opportunity:** Pre-baking static card backgrounds into RGB565 `lv_img` assets (or snapshotting tiles for a dual-core swipe blitter) + reclaiming Internal SRAM to expand DMA buffers to 80+ lines.
- **Is Stable 60 FPS Achievable?** Yes for partial updates (clocks, buttons, arcs, AOD) and simple screens today; for full-screen 410×502 transitions, **35–45+ FPS** is achievable within LVGL via card simplification/pre-baking, while **locked 60 FPS** full-screen swipes would require either a custom dual-core tile-swipe compositor or replacing LVGL (à la HaloWatch).
- **Should LVGL Be Retained?** **Yes** for the 40+ application screens, keyboard, lists, and BLE-driven UI—rewriting them from scratch is disproportionate. Optimize LVGL usage (pre-baked cards, fewer widgets per home tile, single `lv_conf.h`) and only consider a custom blitter for the swipe transition if 60 FPS swipes are mandatory.
- **Most Promising HaloWatch Techniques:** (1) Touch-to-TE linear resampling for drag smoothness, (2) interrupt-driven `TOUCH_INT_PIN` active sampling instead of 200 Hz polling, (3) fast Light Sleep wake without unconditional `LCD_RST_PIN` reset, and (4) analytical spring curves.
- **Additional Measurements Needed:** Current draw (mA) in Active, AOD, and Light Sleep (with/without `80 ms` RTW poll) using a PPK2/power analyzer, plus P95/worst-case frame times during scrolling lists (`ui_apps`).
