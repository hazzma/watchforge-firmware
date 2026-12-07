#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <sys/time.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "driver/usb_serial_jtag.h"
#include "driver/usb_serial_jtag_vfs.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "nvs_flash.h"

#include "display_co5300.h"
#include "touch_cst9217.h"
#include "max17048.h"
#include "lsm6dso.h"
#include "ui_integration.h"
#include "wifi_manager.h"
#include "diag_cli.h"
#include "ble_manager.h"
#include "pwr_manager.h"

static const char *TAG = "MAIN";

// Buttons (Active LOW)
#define BTN_7_PIN   7
#define BTN_16_PIN 16
#define BTN_5_PIN   5

static uint8_t current_hour = 10;
static uint8_t current_min = 9;
static uint8_t current_sec = 0;
static const char *date_string = "WED, 15 JULY";

static uint32_t simulated_steps = 8420;
static uint16_t simulated_bpm = 74;
static uint8_t  simulated_spo2 = 98;
static uint16_t simulated_co2 = 412;
static float    s_last_soc = 88.0f;

// Wi-Fi Scan Complete Callback (Non-blocking update to UI)
static void on_wifi_scan_done(uint16_t count, const wifi_scanned_ap_t *ap_list) {
    ESP_LOGI(TAG, "Wi-Fi Scan Complete: Found %u APs -> Forwarding to UI", count);
    ui_update_wifi_scan_results(count, ap_list);
}

// Wi-Fi Connection Status Callback
static void on_wifi_status_changed(wifi_mgr_state_t state, const char *ip_addr) {
    ESP_LOGI(TAG, "Wi-Fi Status Changed: State=%d, IP=%s", state, ip_addr ? ip_addr : "0.0.0.0");
}

// BLE Time Sync Callback from Phone Companion App
static char s_date_buf[32] = "WED, 15 JULY";
static void on_ble_time_sync(uint32_t epoch_sec, int16_t timezone_offset_min) {
    time_t now = (time_t)(epoch_sec + (timezone_offset_min * 60));
    struct tm timeinfo;
    gmtime_r(&now, &timeinfo);

    current_hour = timeinfo.tm_hour;
    current_min = timeinfo.tm_min;
    current_sec = timeinfo.tm_sec;

    static const char *days[] = {"SUN", "MON", "TUE", "WED", "THU", "FRI", "SAT"};
    static const char *months[] = {"JAN", "FEB", "MAR", "APR", "MAY", "JUN", "JUL", "AUG", "SEP", "OCT", "NOV", "DEC"};
    snprintf(s_date_buf, sizeof(s_date_buf), "%s, %d %s",
             days[timeinfo.tm_wday % 7], timeinfo.tm_mday, months[timeinfo.tm_mon % 12]);
    date_string = s_date_buf;

    ESP_LOGI(TAG, "Time synced via BLE: %02d:%02d:%02d, Date: %s",
             current_hour, current_min, current_sec, date_string);
    ui_update_time(current_hour, current_min, current_sec, date_string);
}

// BLE Wi-Fi Provisioning Callback from Phone Companion App
static void on_ble_wifi_prov(const char *ssid, const char *password) {
    ESP_LOGI(TAG, "Wi-Fi Provisioning received via BLE: Connecting to SSID '%s'", ssid);
    wifi_manager_connect(ssid, password);
}

// Task on Core 0: Poll buttons, update RTC time ticker 1Hz, read battery & LSM6DSO IMU
static void sensor_btn_task(void *pvParameters) {
    ESP_LOGI(TAG, "Sensor, Telemetry, and Button task running on Core 0 (Priority 2)");

    int last_b7 = 1;
    int last_b16 = 1;
    int last_b5 = 1;
    uint32_t btn7_down_ms = 0;
    bool btn7_long_fired = false;

    uint32_t last_rtc_tick = (uint32_t)(esp_timer_get_time() / 1000ULL);

    while (1) {
        int b7 = gpio_get_level(BTN_7_PIN);
        int b16 = gpio_get_level(BTN_16_PIN);
        int b5 = gpio_get_level(BTN_5_PIN);
        uint32_t now_btn_ms = (uint32_t)(esp_timer_get_time() / 1000ULL);

        if (b5 == 0 && last_b5 == 1 && !ui_is_display_sleeping()) {
            ESP_LOGI(TAG, "BTN 5 (GPIO 5) -> NEXT PAGE");
            ui_tile_next();
        }
        if (b16 == 0 && last_b16 == 1 && !ui_is_display_sleeping()) {
            ESP_LOGI(TAG, "BTN 16 (GPIO 16) -> PREV PAGE");
            ui_tile_prev();
        }
        if (b7 == 0 && last_b7 == 1) {
            btn7_down_ms = now_btn_ms;
            btn7_long_fired = false;
        } else if (b7 == 0 && !btn7_long_fired) {
            if ((now_btn_ms - btn7_down_ms) >= 2500) {
                btn7_long_fired = true;
                if (!ui_is_display_sleeping()) {
                    ESP_LOGI(TAG, "BTN 7 (GPIO 7, MIDDLE) HOLD 2.5s -> POWER CONFIRM");
                    ui_open_power_confirm();
                }
            }
        } else if (b7 == 1 && last_b7 == 0 && !btn7_long_fired) {
            if ((now_btn_ms - btn7_down_ms) < 800) {
                if (ui_is_display_sleeping()) {
                    ESP_LOGI(TAG, "BTN 7 (GPIO 7, MIDDLE) -> WAKE SCREEN");
                    ui_wake_screen();
                } else if (!ui_is_on_home()) {
                    ESP_LOGI(TAG, "BTN 7 (GPIO 7, MIDDLE) -> HOME / WATCHFACE");
                    ui_tile_home();
                } else {
                    ESP_LOGI(TAG, "BTN 7 (GPIO 7, MIDDLE) -> SLEEP SCREEN");
                    ui_sleep_screen();
                }
            }
        }

        last_b7 = b7;
        last_b16 = b16;
        last_b5 = b5;

        // 1-second simulated RTC tick & live sensor readings
        uint32_t now = (uint32_t)(esp_timer_get_time() / 1000ULL);
        if (now - last_rtc_tick >= 1000) {
            last_rtc_tick = now;

            current_sec++;
            if (current_sec >= 60) {
                current_sec = 0;
                current_min++;
                if (current_min >= 60) {
                    current_min = 0;
                    current_hour = (current_hour + 1) % 24;
                }
            }

            // Update watchface clock only when Home tile (2, 1) is active
            ui_update_time(current_hour, current_min, current_sec, date_string);

            // 1. Read Fuel Gauge (MAX17048) every 5 seconds
            static uint32_t last_batt_tick = 0;
            if (now - last_batt_tick >= 5000) {
                last_batt_tick = now;
                float voltage = 0.0f, soc = 0.0f;
                bool batt_ok = max17048_read(&voltage, &soc);
                ESP_LOGI(TAG, "Fuel Gauge Reading: batt_ok=%d, V=%.3fV, SOC=%.2f%%", batt_ok, voltage, soc);
                if (batt_ok) {
                    s_last_soc = soc;
                    ui_update_battery(voltage, soc, false);

                    // Dynamic Frequency Scaling: Auto Eco mode if battery is connected and low (< 15%)
                    if (voltage >= 3.4f && soc >= 1.0f && soc < 15.0f && pwr_manager_get_mode() != PWR_MODE_ECO) {
                        ESP_LOGW(TAG, "Battery critically low (%.1f%%, %.2fV) -> Auto switching CPU to ECO mode (80MHz)", soc, voltage);
                        pwr_manager_set_mode(PWR_MODE_ECO);
                    }
                }
            }

            // Trigger 1x initial fast Wi-Fi scan at boot (after 3 seconds) to verify live scan
            static bool initial_scan_done = false;
            if (!initial_scan_done && now >= 3000) {
                initial_scan_done = true;
                ESP_LOGI(TAG, "Triggering automatic initial fast Wi-Fi scan test...");
                wifi_manager_start_scan();
            }

            // 2. Read LSM6DSO IMU (Gyro, Accel, Temp)
            lsm6dso_data_t imu = {0};
            lsm6dso_read(&imu);
            ui_update_imu(imu.accel_x_g, imu.accel_y_g);

            // 3. Print Telemetry to Serial Monitor
            printf("[TELEMETRY] ACCEL: [X=%+5.2f, Y=%+5.2f, Z=%+5.2f] g | GYRO: [X=%+6.1f, Y=%+6.1f, Z=%+6.1f] dps | TEMP: %4.1f C | CPU: %lu MHz (%s)\n",
                   imu.accel_x_g, imu.accel_y_g, imu.accel_z_g,
                   imu.gyro_x_dps, imu.gyro_y_dps, imu.gyro_z_dps,
                   imu.temp_c,
                   (unsigned long)pwr_manager_get_cpu_freq_mhz(),
                   pwr_manager_get_mode_str());

            // 4. Update simulated health telemetry
            simulated_steps += (rand() % 3);
            simulated_bpm = 72 + (rand() % 6);
            simulated_co2 = 410 + (rand() % 8);
            ui_update_health(simulated_steps, simulated_bpm, simulated_spo2, simulated_co2);

            // 5. Stream telemetry to Mobile Companion App via BLE if connected
            if (ble_manager_is_connected()) {
                ble_manager_send_telemetry(simulated_bpm, simulated_spo2, simulated_steps, s_last_soc);
            }

            ui_music_tick();
        }

        vTaskDelay(pdMS_TO_TICKS(20));
    }
}

void app_main(void) {
    // 1. Explicitly register and bind USB Serial/JTAG to stdout/stderr
    usb_serial_jtag_vfs_register();
    usb_serial_jtag_vfs_use_nonblocking();

    freopen("/dev/usbserjtag", "w", stdout);
    freopen("/dev/usbserjtag", "w", stderr);
    freopen("/dev/usbserjtag", "r", stdin);

    vTaskDelay(pdMS_TO_TICKS(100)); // Allow USB host enumeration

    printf("\n\n================================================\n");
    printf("   ESP32-S3 AMOLED CO5300 (WatchForge Library 5)\n");
    printf("   Core 1: Dedicated LVGL Rendering & QSPI DMA  \n");
    printf("   Core 0: I2C CST9217, MAX17048, LSM6DSO IMU   \n");
    printf("================================================\n\n");

    // 2. Initialize NVS Flash
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);

    // 3. Initialize Dynamic Frequency Scaling (Power Manager)
    // Starts at 160MHz Balanced mode (smooth 60 FPS LVGL + saves ~30% CPU power)
    pwr_manager_init();

    // 4. Initialize Fast Asynchronous Wi-Fi Manager (STA Mode)
    wifi_manager_init();
    wifi_manager_set_scan_cb(on_wifi_scan_done);
    wifi_manager_set_status_cb(on_wifi_status_changed);

    // 5. Initialize NimBLE 5.0 Bluetooth Subsystem (GATT Server + Telemetry + Time sync)
    ble_manager_init("WatchForge-S3");
    ble_manager_set_time_sync_cb(on_ble_time_sync);
    ble_manager_set_wifi_prov_cb(on_ble_wifi_prov);

    // 6. Power ON AMOLED and Touch Power Rail (GPIO 8)
    gpio_config_t rst_pwr_cfg = {
        .pin_bit_mask = (1ULL << LCD_RST_PIN) | (1ULL << LCD_EN_PIN),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    gpio_config(&rst_pwr_cfg);
    gpio_set_level(LCD_EN_PIN, 1);  // Power ON AMOLED & Touch rail
    gpio_set_level(LCD_RST_PIN, 1); // Keep RST HIGH initially while power stabilizes

    // Allow 100ms for power rails and capacitors to fully settle on cold-boot!
    vTaskDelay(pdMS_TO_TICKS(100));

    // Strongly drive Touch INT (GPIO 4) HIGH (3.3V Output) BEFORE and DURING Reset Pulse (GPIO 3)
    // CST9217 hardware requirement: INT MUST be strictly HIGH during reset rising edge to enter I2C 0x5A Normal Mode!
    gpio_config_t int_out_cfg = {
        .pin_bit_mask = (1ULL << 4), // TOUCH_INT_PIN
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    gpio_config(&int_out_cfg);
    gpio_set_level(4, 1); // Actively drive INT to 3.3V HIGH
    vTaskDelay(pdMS_TO_TICKS(10));

    // Hardware Reset Pulse: RST LOW for 50ms, then RST HIGH while INT is solidly 3.3V
    gpio_set_level(LCD_RST_PIN, 0);
    vTaskDelay(pdMS_TO_TICKS(50));
    gpio_set_level(LCD_RST_PIN, 1); // Rising edge

    // CRITICAL: KEEP INT ACTIVELY DRIVEN HIGH AS OUTPUT FOR 200ms AFTER RST RISING EDGE!
    // CST9217 requires up to 150-200ms to finish ROM/DSP boot and lock into Normal I2C 0x5A mode.
    vTaskDelay(pdMS_TO_TICKS(200));

    // Release INT pin to Input with Pull-up for touch interrupt sensing
    gpio_config_t int_in_cfg = {
        .pin_bit_mask = (1ULL << 4), // TOUCH_INT_PIN
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    gpio_config(&int_in_cfg);
    vTaskDelay(pdMS_TO_TICKS(50)); // Settle before first I2C transaction

    // 4. Configure Buttons (Active LOW)
    gpio_config_t btn_cfg = {
        .pin_bit_mask = (1ULL << BTN_7_PIN) | (1ULL << BTN_16_PIN) | (1ULL << BTN_5_PIN),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    gpio_config(&btn_cfg);

    // 5. Initialize CST9217 Touch Driver (Runs on Core 0)
    touch_cst9217_init();

    // 6. Initialize MAX17048 Fuel Gauge (Runs on Core 0)
    max17048_init();

    // 7. Initialize LSM6DSO 6-Axis Gyro & Accelerometer (Runs on Core 0)
    lsm6dso_init();

    // 8. Initialize LVGL Integration & UI (Initializes Display Driver @ 80MHz and Spawns Display Task on Core 1)
    ui_integration_init();

    // Initial telemetry & UI update
    ui_update_time(current_hour, current_min, current_sec, date_string);
    ui_update_health(simulated_steps, simulated_bpm, simulated_spo2, simulated_co2);
    float init_v = 3.85f, init_soc = 88.0f;
    if (max17048_read(&init_v, &init_soc)) {
        ui_update_battery(init_v, init_soc, false);
    }

    // 10. Spawn Sensor & Button Task on Core 0 (Priority 2)
    xTaskCreatePinnedToCore(
        sensor_btn_task,
        "sensor_btn_task",
        4096,
        NULL,
        2,
        NULL,
        0 // Pinned to Core 0
    );

    diag_cli_init();

    printf("Initialization complete. Running multi-core tasks.\n");
}
