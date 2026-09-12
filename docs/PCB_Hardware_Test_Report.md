# PCB Hardware Test & Verification Report (ESP-IDF Migration)

---

## Riwayat Pengujian Hardware

### 1. Pengujian Power & Layar AMOLED (CO5300)
- **Status:** 100% SUKSES. Layar terdeteksi pada jalur QSPI FSPI (GPIO 10, 12, 11, 13, 14, 9) pada clock 80MHz.
- **Green Line Fix:** Pengisian layar dengan warna hitam `0x0000` saat boot berhasil mengeliminasi garis hijau bawah total.

### 2. Pengujian Touch Controller (CST9217)
- **Status:** 100% SUKSES. IC terdeteksi pada alamat I2C `0x5A` (GPIO 48 SDA, GPIO 47 SCL). Sampling koordinat sentuh @ 200Hz di Core 0 berjalan presisi dan bebas lag.

### 3. Pengujian Multi-Core ESP-IDF Framework
- **Status:** Diimplementasikan dengan arsitektur:
  - Core 1: LVGL Engine & QSPI DMA Flush (`lvgl_display_task`, Priority 5)
  - Core 0: CST9217 Touch Polling @ 200Hz + MAX17048 Battery Monitor (`touch_task`, Priority 4)
- **Hasil:** Animasi tileview berputar sangat mulus (60-100 FPS), respons sentuhan seketika tanpa delay.
