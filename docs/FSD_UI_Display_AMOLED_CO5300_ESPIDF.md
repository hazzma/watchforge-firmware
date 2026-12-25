# FSD: Render Custom UI Library on AMOLED CO5300AF-51 (ESP-IDF)
**Framework:** ESP-IDF (PlatformIO framework = espidf)  
**Target MCU:** ESP32-S3-DevKitC-1 N16R8 (16MB Flash, 8MB Octal OPI PSRAM)  
**Status:** Validated & Production Ready (Smooth 60 FPS & 200 Hz Response)

---

## 1. Objective

Render the developer's custom UI library onto the CO5300AF-51 AMOLED panel (410x502px) using the ESP-IDF framework. The implementation utilizes a dedicated dual-core FreeRTOS architecture with Octal PSRAM asset caching and Internal DMA double buffering for maximum frame rate and zero-lag gesture transitions:
- **Core 1 (Priority 5):** Dedicated to LVGL v8 rendering, PSRAM wallpaper decoding, and 80MHz QSPI DMA transfer.
- **Core 0 (Priority 4/2):** Dedicated to CST9217 touch controller sampling @ 200Hz (5ms), MAX17048 fuel gauge, physical buttons, and telemetry handlers.

---

## 2. Hardware Specification

| Component | Detail |
| :--- | :--- |
| MCU | ESP32-S3-DevKitC-1, N16R8 (16MB Flash, 8MB Octal PSRAM) |
| Display IC | CO5300AF-51 AMOLED Driver |
| Touch IC | CST9217 Capacitive Touch Controller |
| Resolution | 410 x 502 px (Full RGB565) |
| Display Interface | Quad SPI (1-1-4 QSPI Data Mode `0x32`) @ 80MHz |
| Touch Interface | Hardware I2C (SDA: 48, SCL: 47) @ 100kHz / 400kHz, address 0x5A |
| Fuel Gauge | MAX17048, I2C address 0x36 |
| IMU 6-Axis | LSM6DSO Accelerometer & Gyroscope, I2C address 0x6A |
| Audio Amplifier | NS4168 Class-D Mono I2S Audio Amplifier |
| Microphone | Digital I2S / PDM Microphone |
| Haptic Feedback | Vibration Motor (Active HIGH driver via GPIO 41) |
| Battery Charger | LTC4054XES5-4.2#TRMPBF (Linear Li-Ion Charger, ThinSOT-23-5) |
| Charge Control FET | AO3400 N-Channel MOSFET on LTC4054 PROG pin (Gate to GPIO 42) |
| Backlight | None (AMOLED self-emissive) |

---

## 3. Pin Mapping (Validated Custom PCB)

| Subsystem | Function | GPIO | Note |
| :--- | :--- | :--- | :--- |
| LCD QSPI | CLK | 12 | Native FSPICLK |
| LCD QSPI | CS | 10 | Native FSPICS0 |
| LCD QSPI | SIO0 (D0) | 11 | Native FSPID |
| LCD QSPI | SIO1 (D1) | 13 | Native FSPIQ |
| LCD QSPI | SIO2 (D2) | 14 | Native FSPIWP |
| LCD QSPI | SIO3 (D3) | 9 | Native FSPIHD |
| LCD Power | OLED_EN | 8 | Active HIGH - enables power rail to AMOLED panel |
| LCD + Touch | RST (shared) | 3 | Shared reset (CO5300 & CST9217) — pulsed on boot & light-sleep wake (`gpio_sleep_sel_dis`, NO `gpio_hold_en`) |
| LCD V-Sync | TE | 21 | Hardware Tearing Effect 60Hz V-Blank rising-edge interrupt (`0x35` Mode 0) |
| Touch / I2C | SDA | 48 | Hardware I2C SDA (PCB test validated) |
| Touch / I2C | SCL | 47 | Hardware I2C SCL (PCB test validated) |
| Touch | INT | 4 | Active LOW touch interrupt (Driven HIGH during boot RST) |
| Battery / Charge | CHRG_STAT | 1 | Open-Drain Active LOW (Input Pull-up) - indicates active charging |
| Battery / Charge | CHRG_EN (STOP) | 42 | Active HIGH (AO3400 Gate) - HIGH=Charge, LOW=Stop/Shutdown |
| Battery Alert | BATT_INT | 2 | Active LOW alert from MAX17048 fuel gauge |
| IMU Interrupt | GYRO_INT | 15 | Active HIGH / LOW configurable interrupt from LSM6DSO |
| Haptic | VIBRATOR | 41 | Active HIGH - drives vibration motor (1=vibrate, 0=stop) |
| Audio (Amp) | DIN | 40 | I2S Serial Data Out to NS4168 amplifier |
| Audio (Amp) | SDAMP | 38 | Shutdown / Mode control for NS4168 amplifier |
| Audio (Shared) | WS | 17 | I2S Word Select / Left-Right Clock (LRCK) |
| Audio (Mic) | SCKMic | 18 | I2S Bit Clock (BCLK) for Digital Microphone |
| Audio (Mic) | SDMIC | 39 | I2S Serial Data In from Digital Microphone |
| Buttons | BTN_7 | 7 | Active LOW - Next Tile |
| Buttons | BTN_16 | 16 | Active LOW - Previous Tile |
| Buttons | BTN_5 | 5 | Active LOW - Home Tile |

---

## 4. Software Architecture & Memory Allocation

```
+-----------------------------------------------------------------------------------+
|                              ESP32-S3 DUAL-CORE SOC                               |
+-----------------------------------------+-----------------------------------------+
|                 CORE 1                  |                 CORE 0                  |
|  [Priority 5: lvgl_display_task]        |  [Priority 4: touch_task @ 200Hz]       |
|  - lv_timer_handler() loop (5ms / 200Hz)|  - CST9217 I2C coordinate read (5ms)   |
|  - PSRAM Wallpaper Blending (>150 MB/s) |  - Touch lift & press atomic state      |
|  - QSPI Hardware DMA Push @ 80MHz       |  [Priority 2: sensor_btn_task]          |
|                                         |  - MAX17048 Battery Fuel Gauge          |
|                                         |  - Physical Buttons (GPIO 5, 7, 16)     |
+-----------------------------------------+-----------------------------------------+
|                            MEMORY ARCHITECTURE MAP                                |
|  - 8MB Octal PSRAM : 411.6 KB Wallpaper Image (`s_psram_wallpaper`)              |
|  - Internal SRAM   : Double Draw Buffer (2 x 49.2 KB = 60 lines `MALLOC_CAP_DMA`) |
|  - Flash Memory    : UI Code, Widget Models, Montserrat Fonts                     |
+-----------------------------------------------------------------------------------+
```

---

## 5. Performance Metrics & Benchmarks

| Metric | Measured Value | Notes |
| :--- | :--- | :--- |
| **Idle Loop Refresh** | **200 Hz** | Instantaneous responsiveness (`LV_DISP_DEF_REFR_PERIOD 5`) |
| **Pure Idle CPU Usage** | **2.6%** | Baseline tanpa observer effect (`LV_USE_PERF_MONITOR 0`) |
| **Active Swipe & Scroll** | **18 - 60 FPS** | Physical flush FPS across tiles (avg frame time 43.46 ms) |
| **Average Frame Time** | **43.46 ms** | Pipelined async DMA (turun 22.4% dari 56.01 ms) |
| **Outlier Stutter Spikes** | **0.0% (0 / 500)** | Zero spikes > 2x average; eliminate jitter |
| **QSPI DMA Transfer Mode** | **Async Queue Pipelined** | `spi_device_queue_trans()` with ISR completion callback |
| **Hardware V-Sync Sync** | **Smart TE Window** | 5.52 ms avg wait (zero wait jika dalam 4ms V-Blank window) |
| **Draw Buffer Slicing** | **5 Slices / Frame** | 100 lines (2 × 82 KB = 164 KB DMA SRAM), turun dari 17 slice |
| **Touch Sampling Rate** | **200 Hz (5ms)** | Zero serial blocking latency on Core 0 |
| **Compiler Optimization** | **Release (-O3)** | `CONFIG_COMPILER_OPTIMIZATION_PERF=y`, assertions disabled |

---

## 6. Critical Engineering Rules (Summary)

1. **Wallpaper in PSRAM:** Always copy flash background images to Octal PSRAM dynamically; never overwrite `const` flash structs.
2. **DMA Chunking:** Keep SPI DMA chunks at `<= 32,000 bytes` to prevent 18-bit register overflow.
3. **Variable Command Bits:** Suppress repeated `0x32` / `0x003C00` headers on multi-chunk DMA transfers with `SPI_TRANS_VARIABLE_CMD | SPI_TRANS_VARIABLE_ADDR`.
4. **Even Alignment:** Always enforce 2-pixel column alignment via `rounder_cb`.
5. **No Serial Blocking:** Strictly remove all `printf` calls from high-frequency touch and render loops.
6. **Charge Control Default:** Keep GPIO 42 HIGH at boot to enable default battery charging.
7. **USB Sensing Without Divider:** Use periodic micro-pulse probing on GPIO 42 when charge cut-off is active.
8. **Shared Reset Recovery (`>= 120 ms`):** Always wait `150 ms` after pulsing shared `LCD_RST_PIN` (`GPIO 3`) HIGH before sending CO5300 SPI (`0x11`) or CST9217 I2C commands; never enable `gpio_hold_en(GPIO 3)`.
9. **SPI2 DMA Idle Before Display Commands:** Always drain async QSPI DMA (`display_wait_flush_done()`) and keep `lvgl_task` (Core 1) parked until `display_wake_display_on()` (`0x29`/`0x51`) completes; route DIM brightness updates through `s_pending_brightness`.

---

## 7. Battery Charging & Power Management Architecture

### 7.1 Circuitry & Operating Principle
- **Charger IC:** LTC4054XES5-4.2#TRMPBF (Linear Li-Ion Charger with thermal foldback).
- **PROG Pin Control (Charge On/Off):**
  - Pin PROG mengatur arus charging via resistor $R_{PROG}$ ke GND ($I_{BAT} = \frac{1000V}{R_{PROG}}$).
  - Melepas resistor $R_{PROG}$ (floating) memaksa LTC4054 masuk ke mode **Shutdown** ($I_{BAT} = 0$, arus statis $\approx 25\mu\text{A}$).
  - Jalur $R_{PROG}$ ke GND dikontrol oleh **N-Channel MOSFET AO3400** dengan Gate terhubung ke **GPIO 42**.
    - **GPIO 42 = HIGH (3.3V):** MOSFET ON $\rightarrow$ $R_{PROG}$ terhubung ke GND $\rightarrow$ **Charging Aktif (Default Boot State)**.
    - **GPIO 42 = LOW (0V):** MOSFET OFF $\rightarrow$ PROG floating $\rightarrow$ **Charging Terputus / Stop Charge**.
- **CHRG Pin Status (GPIO 1):**
  - Pin $\overline{\text{CHRG}}$ pada LTC4054 adalah *Open-Drain output*.
  - Terhubung ke **GPIO 1** pada ESP32-S3 dengan internal pull-up (`GPIO_PULLUP_ENABLE`) atau resistor pull-up eksternal ke 3.3V.
  - **Saat Charging Aktif ($V_{CC} > V_{BAT}$ dan GPIO 42 HIGH):** Internal FET LTC4054 menarik pin $\overline{\text{CHRG}}$ ke **LOW (0V)**.
  - **Saat Baterai Penuh ($I_{BAT} < C/10$):** Pin $\overline{\text{CHRG}}$ menjadi **High-Impedance (Hi-Z)** $\rightarrow$ Terbaca **HIGH (3.3V)**.
  - **Saat Tidak Ada USB / UVLO:** Pin $\overline{\text{CHRG}}$ menjadi **Hi-Z** $\rightarrow$ Terbaca **HIGH (3.3V)**.
  - **Saat Charger di-Shutdown (GPIO 42 LOW):** Pin $\overline{\text{CHRG}}$ menjadi **Hi-Z** $\rightarrow$ Terbaca **HIGH (3.3V)**.

### 7.2 Solusi Deteksi USB Tanpa Voltage Divider (Micro-Pulse Sensing)
Karena sirkuit PCB tidak memiliki voltage divider pembaca tegangan VBUS 5V, terdapat tantangan saat fitur *Stop Charging @ 80%* aktif:
> Ketika GPIO 42 disetel ke **LOW**, LTC4054 mati dan $\overline{\text{CHRG}}$ (GPIO 1) berubah menjadi **HIGH (Hi-Z)**. Kondisi ini identik dengan kondisi saat kabel USB dicabut!

Untuk membedakan apakah kabel USB masih dicolok atau sudah dicabut saat pengisian dihentikan (80%), diterapkan algoritma **Micro-Pulse Sensing**:
1. **Saat State = CHARGING (GPIO 42 = HIGH):**
   - Jika `GPIO 1 == 0`: Kabel USB terpasang dan baterai sedang dicas.
   - Jika `SOC >= 80.0%`: Pindah state ke `STOP_CHARGE_HOLD`, set GPIO 42 ke **LOW**.
2. **Saat State = STOP_CHARGE_HOLD (GPIO 42 = LOW, Baterai $\ge 80\%$):**
   - Setiap 5 detik (pada `sensor_btn_task`), lakukan *Probe Pulse*:
     1. Set GPIO 42 ke **HIGH**.
     2. Tunggu stabilisasi 5–10 ms (`esp_rom_delay_us(5000)`).
     3. Baca level GPIO 1:
        - **Jika GPIO 1 == 0 (LOW):** Kabel USB **MASIH TERCALOK** (LTC4054 mendeteksi $V_{CC}$ dan langsung menarik $\overline{\text{CHRG}}$ LOW). Segera kembalikan GPIO 42 ke **LOW** agar baterai tidak terus dicas. Indikator UI tetap menampilkan mode *"Plugged In / Full"*.
        - **Jika GPIO 1 == 1 (HIGH):** Kabel USB **SUDAH DICABUT** ($V_{CC}$ nol / UVLO). Kembalikan GPIO 42 ke **HIGH** (siap mengisi lagi saat dicolok nanti), dan ubah state UI ke mode baterai normal (*Discharging*).
3. **Histeresis Baterai:**
   - Fitur stop charge dihentikan pada **80%**.
   - Pengisian baterai baru diizinkan kembali (re-arm) jika persentase turun ke bawah **76%** (histeresis 4%) untuk mencegah osilasi switching MOSFET yang cepat di ambang batas 80%.

---

## 8. Audio, Haptic & Hardware Interrupt Architecture

### 8.1 Audio Subsystem (NS4168 Class-D Amp & Digital Mic)
- **Amplifier NS4168 (I2S Mono Class-D):**
  - **`DIN` (GPIO 40):** Jalur data audio I2S serial keluar dari ESP32-S3 ke amplifier.
  - **`WS` (GPIO 17):** Word Select / Frame Clock (LRCK), digunakan bersama (*shared*) dengan mikrofon.
  - **`SDAMP` (GPIO 38):** Shutdown & Mode Select pin untuk NS4168.
    - Set LOW untuk mematikan amplifier (hemat daya saat diam / standby).
    - Set HIGH untuk mengaktifkan amplifier saat memutar audio/alert ringtone.
- **Digital Microphone (I2S / PDM):**
  - **`SCKMic` (GPIO 18):** Bit Clock (BCLK) khusus untuk mikrofon.
  - **`SDMIC` (GPIO 39):** Serial Data In dari mikrofon ke ESP32-S3.
  - **`WS` (GPIO 17):** Shared Word Select clock (LRCK).

### 8.2 Haptic / Vibration Motor
- **Pin Kendali:** **GPIO 41**
- **Logika:** **Active HIGH**
  - `gpio_set_level(41, 1)`: Motor bergetar (vibrate).
  - `gpio_set_level(41, 0)`: Motor berhenti.
- **Use Case:**
  - Haptic feedback saat tombol disentuh atau berpindah tileview (durasi pendek ~20–30 ms).
  - Notifikasi alarm/timer atau reminder (durasi denyut ~100–200 ms).

### 8.3 Hardware Interrupt Lines
- **Fuel Gauge Alert (`BATT_INT` / GPIO 2):**
  - Terhubung ke pin ALRT pada MAX17048.
  - Active LOW: Membangunkan MCU atau memicu peringatan saat baterai mencapai level kritis (misal < 10%) atau lonjakan voltase.
- **IMU Interrupt (`GYRO_INT` / GPIO 15):**
  - Terhubung ke pin INT1/INT2 pada sensor LSM6DSO.
  - Mendukung interrupt perangkat keras untuk gesture *Wrist-Tilt* (angkat jam untuk menyalakan layar), *Double Tap*, dan deteksi langkah (*Pedometer hardware counter*).



---

## 9. Performance Tuning & Compiler Architecture (Milestone Update)

### 9.1 Release Optimization vs Assertion Elimination
- **Debug vs Performance Penalty:**
  Pada tahap implementasi awal, build default dengan `CONFIG_COMPILER_OPTIMIZATION_DEBUG=y` dan `ASSERTION_LEVEL=2` membebani CPU dengan jutaan pengecekan pointer, heap canary, dan boundary checks per detik pada setiap traversal objek LVGL. Ini menyebabkan scrolling menu kompleks (Settings) tersendat di **~10 FPS**.
- **Solusi Final:**
  Kernel ESP-IDF dan LVGL dialihkan ke mode **Performance Release** (`CONFIG_COMPILER_OPTIMIZATION_PERF=y`, `ASSERTIONS_DISABLE=y`, `-O3`, `-ffast-math`, `-fomit-frame-pointer`, `-finline-functions`). Hasilnya, CPU dapat mendedikasikan 100% siklus komputasinya untuk rendering grafis, mengembalikan frame rate ke kisaran **55–60 FPS**.

### 9.2 High-Throughput 100-Line SRAM Double Buffering
- **Slicing Overhead Reduction:**
  Tinggi vertikal panel adalah 502 piksel. Ukuran buffer ditingkatkan dari 30/60 baris menjadi **100 baris** ($410 	imes 100 	imes 2	ext{ byte} = 82	ext{ KB}$ per buffer, total 164 KB dialokasikan di Internal DMA SRAM).
- **Dampak:**
  Jumlah potongan render per frame dipangkas drastis dari **17 slice menjadi hanya 5 slice** (penurunan beban perintah SPI sebesar 70%).

### 9.3 Low-Latency Direct Polling SPI Transmit
- Mengganti `spi_device_transmit()` dengan `spi_device_polling_transmit()` untuk transaksi data piksel QSPI.
- Menghilangkan FreeRTOS semaphore blocking & context-switch ISR overhead pada Core 1, memaksimalkan throughput data pada clock 80MHz.

### 9.4 WatchForge Tileview & Scroll Physics Matrix
- Seluruh 12 tileview navigation node dikonfigurasi dengan `LV_DIR_ALL` untuk memastikan gesture geser 4 arah (termasuk Control Panel swipe down dan Back swipe right) selalu responsif.
- Opsi `LV_OBJ_FLAG_SCROLL_ELASTIC` dinonaktifkan pada list vertikal panjang untuk mengeliminasi kalkulasi fisika pegas redaman (*spring damping*) pada CPU.

### 9.5 Hardware Tearing Effect (TE) V-Sync Architecture (GPIO 21)
- **Pin Hardware:** GPIO 21 dikonfigurasi sebagai input interrupt (`GPIO_INTR_POSEDGE`).
- **Register Display:** Perintah `0x35` diaktifkan pada controller CO5300 (`write_cmd_data8(0x35, 0x00)`) untuk mengaktifkan pulsa sinyal V-Blanking 60Hz.
- **Sinkronisasi Render:** Flush callback LVGL (`my_disp_flush`) menunggu sinyal semafor TE sebelum memulai pengiriman slice pertama (`y1 == 0`).
- **Hasil:** Menghilangkan fenomena screen tearing dan desinkronisasi bagian atas/bawah pada kartu widget saat animasi transisi atau gesture geser cepat.

---

## 10. Low-Power Sleep & Display/Touch Wakeup Architecture

### 10.1 Light Sleep & Wakeup Sources
- **CPU Power Management (`CONFIG_PM_ENABLE=y`, `CONFIG_PM_LIGHT_SLEEP_CALLBACKS=y`):** Saat layar masuk `PWR_STATE_OFF`, `pwr_manager` melepas PM lock aktif agar ESP32-S3 masuk Light Sleep otomatis (ketika USB tidak menahan `NO_LIGHT_SLEEP`).
- **Button Wakeup (`BTN_5`, `BTN_7`, `BTN_16`):** Menggunakan pure digital `gpio_wakeup_enable(pin, GPIO_INTR_LOW_LEVEL)` + `gpio_intr_enable(pin)` + `esp_sleep_enable_gpio_wakeup()` (tanpa `EXT1` di light sleep agar internal pull-up digital tetap aktif). Callback IRAM `pm_light_sleep_exit_cb()` membaca level tombol saat keluar sleep, dan guard **800 ms** (`s_last_wake_ms`) mencegah bounce `BTN_7` langsung memicu `OFF` kembali.
- **Deep Sleep Power-Off (`ui_power_off_now`):** Menunggu `BTN_7` dilepas (maks. 2 detik), menonaktifkan sumber wakeup lain, mengaktifkan `ESP_PD_DOMAIN_RTC_PERIPH`, lalu `esp_sleep_enable_ext1_wakeup_io((1ULL << GPIO_NUM_7), ESP_EXT1_WAKEUP_ANY_LOW)`.
- **GPIO Sleep Retention:** `gpio_sleep_sel_dis()` diterapkan pada `LCD_EN_PIN (8)`, `LCD_RST_PIN (3)`, `LCD_CS_PIN (10)`, `CHRG_EN_PIN (42)`, `CHRG_STAT_PIN (1)`, dan `BATT_INT_PIN (2)`. `gpio_hold_en()` hanya dipasang pada `LCD_EN_PIN (8)` — **dilarang** pada `LCD_RST_PIN (3)` agar reset pulse tetap bisa dikirim saat bangun.

### 10.2 Sequential Wake Sequence (`pwr_on_exit_off`)
Untuk mencegah panel AMOLED tetap hitam (*blackout*) maupun error I2C touch (`ESP_ERR_INVALID_RESPONSE`) saat bangun dari `PWR_STATE_OFF` / Light Sleep, urutan wake dijalankan secara sekuensial dengan `lvgl_task` (Core 1) terparkir:

1. **Shared Hardware Reset & Recovery (`touch_cst9217_wake_rst_begin`):**
   - Lepas hold `GPIO 3`, tahan `TOUCH_INT_PIN (GPIO 4)` = **HIGH** (mode normal CST9217, bukan bootloader).
   - Pulse `LCD_RST_PIN (GPIO 3)` **LOW 30 ms -> HIGH**, lalu tunggu **150 ms** agar CO5300 memenuhi spesifikasi reset recovery (`tRT >= 120 ms`) dan CST9217 selesai boot.
2. **Touch Re-Arm (`touch_cst9217_wake_rst_finish`):**
   - Kembalikan `GPIO 4` ke `GPIO_MODE_INPUT` dengan internal pull-up, tunggu 20 ms, lalu kirim command mode `0xD101 = 0x01` (retry hingga 3x dengan jeda 20 ms).
3. **Display Sleep-OUT & Config (`display_wake_prepare`):**
   - Pastikan `LCD_EN_PIN = 1`, `display_wait_flush_done()`, dan `CS_HIGH()`.
   - Kirim `0x11` (Sleep OUT + delay 120 ms), lalu `0xFE(0x00)`, `0xC4(0x80)` (Quad SPI), `0x3A(0x55)` (RGB565), `0x53(0x20)`, `0x63(0xFF)`, `0x51(0x00)`, `0x58(0x00)`, `0x35(0x00)` (TE 60Hz), dan `gpio_intr_enable(LCD_TE_PIN)`.
4. **Frame 1 Render + DMA Drain (`ui_resume_and_render_first_frame`):**
   - Render Frame 1 ke GRAM via `lv_refr_now(NULL)` di bawah `lvgl_mutex` dan tunggu `display_wait_flush_done()` (dengan timeout 50 ms per chunk) hingga bus `SPI2_HOST` 100% idle. Core 1 `lvgl_task` belum di-unpark.
5. **Display ON & VSYNC Verification (`display_wake_display_on` + `display_wait_te`):**
   - Clamp brightness minimum wake (`>= 25`), pastikan `CS_HIGH()`, kirim `0x29` (Display ON + delay 20 ms), lalu ramp brightness `0x51`.
   - Verifikasi pulsa `LCD_TE_PIN (GPIO 21)` via `display_wait_te(40)` (`TE_60Hz=1`), kemudian panggil `ui_unpark_lvgl_task()` untuk melanjutkan loop LVGL 60 FPS di Core 1.

### 10.3 Hardware Verification Summary (`COM24`)
- **CLI `off` -> `on`:** `[DISP] Wake ON b=252 TE_60Hz=1`, touch merespons normal (`TOUCH_INT=1`) tanpa `ESP_ERR_INVALID_RESPONSE`.
- **Real Light Sleep (`sleep_test 3` & `BTN_7` wake):** `light_sleep_counts:26`, `light_sleep_reject_counts:0`, `[DISP] Wake ON b=252 TE_60Hz=1` tercatat pada bangun via tombol (`reason=btn`) maupun timer (`reason=sleep_test`), serta `rtctrace` lengkap `stage=10..15` -> `stage=20..25`.

---

## 9. Pembaruan UX, Media, Charging, RTW, & Direct Reply (WP-1 s/d WP-6)

### 9.1 Navigasi Edge Gesture Gaya Android (`main/ui/ui_gesture.c/.h`)
- **Left-Edge Back (`x=0..28, y=24..474`):** Aktif saat aplikasi terbuka (`ui_apps_is_open()`). Swipe ke kanan (`dx >= 70 px`, `|dy| < 60 px`) memicu haptic 15 ms (non-blocking `esp_timer`) dan memanggil `ui_apps_go_back()` disertai indikator pil visual.
- **Bottom-Edge Home (`x=28..382, y=474..502`):** Aktif saat aplikasi terbuka atau berada di tile selain Home (`!ui_is_on_home()`). Swipe ke atas (`dy <= -70 px`, `|dx| < 60 px`) memicu haptic 15 ms dan kembali ke Watchface Home (`ui_apps_close_to_home()` / `ui_return_home_screen()`).
- Strip gesture otomatis disembunyikan saat `s_display_sleeping == true` maupun saat berada di Home agar tidak mengganggu swipe antar-tile.

### 9.2 Notifikasi Scrollable & Direct Reply WhatsApp (`main/ui/ui_notif.c/.h`, `main/ui/ui_reply.c/.h`)
- Kapasitas ring buffer notifikasi dinaikkan (`DM_NOTIF_MAX = 20`) dengan field `id` dan `can_reply`.
- Panel notifikasi `tile_notif (1,0)` menampilkan list flex vertikal scrollable (dengan `pad_bottom = 44 px` agar aman dari strip Home) dan tombol `CLEAR ALL`. Rebuild hanya terjadi saat `dm_notif_generation()` berubah.
- Pada `notif_detail`, jika `can_reply == true`, tombol `REPLY` membuka **Fase 1 Quick Reply Presets** (`OK`, `Otw`, `Nanti ya`, `Sebentar`, `Thanks`) dan tombol `KEYBOARD` untuk **Fase 2 On-Watch LVGL Keyboard** (`lv_textarea` maks 80 karakter + `lv_keyboard`).

### 9.3 Music Widget (`w4`) & Timeline (`main/ui/ui_music.c/.h`)
- Widget `w4` pada `tile_widgets (2,1)` dan layar `music_player` berbagi modul `ui_music` dengan tombol interaktif (`PREV`, `PLAY_PAUSE`, `NEXT`, `STOP`), progress bar `0..1000`, label `m:ss`, dan timer interpolasi 1 Hz selama `playing == true`.

### 9.4 Protokol BLE v2 (`0xFFE3` Write / `0xFFE1` Notify)
- **Phone -> Watch (`0xFFE3`, buffer 256 byte):**
  - `MEDIA|<title>|<artist>|<play(0/1)>|<pos_s>|<dur_s>` (kompatibel mundur dengan format 4-field).
  - `NTF|<id>|<app>|<title>|<body>|<can_reply(0/1)>`
  - `NTFX|<id>` (sinkronisasi hapus notifikasi saat di-dismiss di HP).
  - `REPLYOK|<id>` / `REPLYFAIL|<id>` (status pengiriman balasan ke Watch).
- **Watch -> Phone (`0xFFE1`):**
  - `REPLY|<id>|<text>` (dieksekusi oleh `ReplyManager.kt` via `RemoteInput` + `PendingIntent` di `WatchCompanion-Android`).

### 9.5 Charging Detection (`power_is_charging_eval`) & Raise-to-Wake (`lsm6dso`)
- **Charging (`max17048_read_crate` reg `0x16`):** Menggabungkan `CHRG_STAT (GPIO1)`, status USB, dan `CRATE (%/hr)` dengan hysteresis debounce serta `CHRG_EN (GPIO42)` mode `GPIO_MODE_INPUT_OUTPUT`. Perintah CLI `chg` mencetak seluruh parameter charging.
- **Raise-to-Wake:** `WAKE_UP_THS = 0x02` (`0.125g`), `WAKE_UP_DUR = 0x20` (~38 ms @ 26 Hz), Hardware Embedded Tilt (`TILT_EN = 0x10`, `EMB_FUNC_INT1/2 = 0x10`), retry clear interrupt 3x sebelum arming `GPIO15`, serta perbaikan skala akselerometer ±4g (`0.000122f` per LSB) sehingga `accel_z_g` terbaca akurat `-1.0g` saat layar menghadap pengguna. Perintah CLI `rtw` mencetak register LSM6DSO dan counter ISR/wake/reject, sedangkan `rtw pintest` menguji koneksi fisik `INT1/INT2 -> GPIO15` via `CTRL3_C.H_LACTIVE` (hasil uji PCB saat ini: `H_LACTIVE=0 -> GPIO15=0 | H_LACTIVE=1 -> GPIO15=0 | WIRED=NO`, menandakan pin `INT1/INT2` LSM6DSOTR belum terhubung secara elektrik ke `GPIO15`).
- **Thread-Safe LVGL & Touch Interceptor:** Refresh live dari NimBLE dijadwalkan lewat `ui_request_refresh_live()` untuk dieksekusi di `lvgl_task` (Core 1) tanpa `vTaskDelay` di callback BLE, dan gesture Back/Home diproses langsung di `my_touch_read_cb()` (`ui_gesture_process_touch()`) pada zona kiri `x <= 45 px` dan bawah `y >= 452 px`.
