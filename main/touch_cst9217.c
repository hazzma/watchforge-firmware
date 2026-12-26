#include "touch_cst9217.h"
#include "pwr_manager.h"
#include "display_co5300.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "esp_rom_sys.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"

#define TOUCH_INT_PIN 4

// CST9217 Register Map (16-bit addresses)
#define CST9217_REG_DATA        0xD000
#define CST9217_REG_CMD_MODE    0xD101
#define CST9217_REG_CHECKCODE   0xD1FC
#define CST9217_REG_RESOLUTION  0xD1F8
#define CST9217_ACK_VALUE       0xAB

i2c_master_bus_handle_t i2c_bus_handle = NULL;
SemaphoreHandle_t i2c_bus_mutex = NULL;
static i2c_master_dev_handle_t cst9217_dev_handle = NULL;
static uint8_t touch_active_addr = 0x5A;
static SemaphoreHandle_t touch_mutex = NULL;
static uint16_t last_x = 0;
static uint16_t last_y = 0;
static bool touch_pressed = false;
static uint32_t last_sample_ts_us = 0;

static int i2c_err_log_cnt = 0;
static int i2c_tx_fails = 0;  // Track TX-only failures for reconnect logic

// Write a single byte to a 16-bit register address
static esp_err_t cst9217_write_reg(uint16_t reg, uint8_t val) {
    uint8_t buf[3] = { (uint8_t)(reg >> 8), (uint8_t)(reg & 0xFF), val };
    return i2c_master_transmit(cst9217_dev_handle, buf, 3, pdMS_TO_TICKS(30));
}

// Read N bytes from a 16-bit register address.
// Protocol: Write reg addr (STOP), wait 1ms exactly, then Read (new START).
static esp_err_t cst9217_read_reg(uint16_t reg, uint8_t *out, size_t len) {
    uint8_t reg_buf[2] = { (uint8_t)(reg >> 8), (uint8_t)(reg & 0xFF) };
    // Step 1: Write register address pointer (with STOP)
    esp_err_t err = i2c_master_transmit(cst9217_dev_handle, reg_buf, 2, pdMS_TO_TICKS(20));
    if (err != ESP_OK) return err;
    // Step 2: Exactly 1ms — per WARNING.md Section 3 specification
    esp_rom_delay_us(1000);
    // Step 3: Read data burst
    return i2c_master_receive(cst9217_dev_handle, out, len, pdMS_TO_TICKS(20));
}

static bool touch_read_internal(uint16_t *x, uint16_t *y) {
    if (!cst9217_dev_handle) return false;

    uint8_t data_buf[10] = {0};

    if (i2c_bus_mutex && xSemaphoreTake(i2c_bus_mutex, pdMS_TO_TICKS(15)) != pdTRUE) {
        return false;
    }

    // Read 10 bytes from 0xD000 using combined write-then-read (repeated start)
    esp_err_t err = cst9217_read_reg(CST9217_REG_DATA, data_buf, sizeof(data_buf));
    if (i2c_bus_mutex) xSemaphoreGive(i2c_bus_mutex);

    if (err != ESP_OK) {
        i2c_tx_fails++;
        if (i2c_err_log_cnt == 0 || i2c_err_log_cnt % 500 == 0) {
            printf("[TOUCH] I2C read (0xD000) failed: %s (addr 0x%02X) [fail #%d]\n",
                   esp_err_to_name(err), touch_active_addr, i2c_err_log_cnt + 1);
            fflush(stdout);
        }
        i2c_err_log_cnt++;
        return false;
    }
    i2c_tx_fails = 0;
    i2c_err_log_cnt = 0;

    // Validate ACK byte and finger status
    // buf[6] == 0xAB is the packet signature
    // buf[0] & 0x0F: 0x06 = touch down, 0x01 = contact, 0x02 = drag/move
    bool ack_ok = (data_buf[6] == CST9217_ACK_VALUE);
    uint8_t status = data_buf[0] & 0x0F;
    uint16_t touch_x = ((uint16_t)data_buf[1] << 4) | (data_buf[3] >> 4);
    uint16_t touch_y = ((uint16_t)data_buf[2] << 4) | (data_buf[3] & 0x0F);

    bool is_pressed = (ack_ok &&
                       (status == 0x06 || status == 0x01 || status == 0x02) &&
                       touch_x < LCD_W && touch_y < LCD_H &&
                       (touch_x > 0 || touch_y > 0));

    if (is_pressed) {
        *x = touch_x;
        *y = touch_y;
        return true;
    }
    return false;
}

static void touch_reconnect_if_needed(void) {
    if (i2c_bus_mutex && xSemaphoreTake(i2c_bus_mutex, pdMS_TO_TICKS(30)) != pdTRUE) return;
    
    const uint8_t candidates[] = { 0x5A, 0x15, 0x5D, 0x14, 0x7E };
    for (size_t i = 0; i < sizeof(candidates); i++) {
        uint8_t a = candidates[i];
        if (i2c_master_probe(i2c_bus_handle, a, 10) == ESP_OK) {
            if (a != touch_active_addr || !cst9217_dev_handle) {
                printf("[TOUCH] Re-discovered Touch IC at 0x%02X (was 0x%02X)\n", a, touch_active_addr);
                fflush(stdout);
                touch_active_addr = a;
                if (cst9217_dev_handle) {
                    i2c_master_bus_rm_device(cst9217_dev_handle);
                    cst9217_dev_handle = NULL;
                }
                i2c_device_config_t dev_cfg = {
                    .dev_addr_length = I2C_ADDR_BIT_LEN_7,
                    .device_address = touch_active_addr,
                    .scl_speed_hz = I2C_MASTER_FREQ_HZ,
                };
                i2c_master_bus_add_device(i2c_bus_handle, &dev_cfg, &cst9217_dev_handle);
            }
            if (cst9217_dev_handle) {
                uint8_t cmd_buf[3] = {0xD1, 0x01, 0x01};
                i2c_master_transmit(cst9217_dev_handle, cmd_buf, sizeof(cmd_buf), pdMS_TO_TICKS(30));
            }
            break;
        }
    }
    if (i2c_bus_mutex) xSemaphoreGive(i2c_bus_mutex);
}

static void touch_reinit_cmd_mode(void) {
    // Re-send command mode init — called when reads keep failing (chip may have reset)
    if (!cst9217_dev_handle) return;
    if (i2c_bus_mutex && xSemaphoreTake(i2c_bus_mutex, pdMS_TO_TICKS(50)) != pdTRUE) return;
    // Try 0x01 first (fuzzybear62), then 0x00 as fallback
    esp_err_t err = cst9217_write_reg(CST9217_REG_CMD_MODE, 0x01);
    if (err != ESP_OK) {
        err = cst9217_write_reg(CST9217_REG_CMD_MODE, 0x00);
    }
    printf("[TOUCH] Re-init command mode: %s\n", err == ESP_OK ? "OK" : esp_err_to_name(err));
    fflush(stdout);
    if (i2c_bus_mutex) xSemaphoreGive(i2c_bus_mutex);
    vTaskDelay(pdMS_TO_TICKS(20));
}

static volatile bool s_touch_paused = false;
static volatile bool s_touch_is_parked = false;
static SemaphoreHandle_t s_touch_wake_sem = NULL;

static void touch_task(void *pvParameters) {
    printf("[TOUCH] Task running on Core 0 (Priority 3, 200Hz)\n");
    fflush(stdout);
    uint32_t fail_streak = 0;

    while (1) {
        if (s_touch_paused) {
            s_touch_is_parked = true;
            if (s_touch_wake_sem) {
                xSemaphoreTake(s_touch_wake_sem, portMAX_DELAY);
            } else {
                vTaskDelay(pdMS_TO_TICKS(50));
            }
            s_touch_is_parked = false;
            fail_streak = 0;
            continue;
        }

        uint16_t tx = 0, ty = 0;
        bool pressed = touch_read_internal(&tx, &ty);
        uint32_t now_us = (uint32_t)esp_timer_get_time();

        if (!pressed && i2c_err_log_cnt > 0) {
            fail_streak++;
            if (fail_streak > 30) {
                // Auto-reconnect and re-init command mode if communication dropped
                touch_reconnect_if_needed();
                touch_reinit_cmd_mode();
                vTaskDelay(pdMS_TO_TICKS(100));
                fail_streak = 0;
                continue;
            }
        } else if (pressed) {
            fail_streak = 0;
        }

        if (touch_mutex) {
            xSemaphoreTake(touch_mutex, portMAX_DELAY);
            last_sample_ts_us = now_us;
            if (pressed) {
                last_x = tx;
                last_y = ty;
                touch_pressed = true;
                pwr_state_notify_activity();
            } else {
                touch_pressed = false;
            }
            xSemaphoreGive(touch_mutex);
        }

        vTaskDelay(pdMS_TO_TICKS(5)); // 200Hz fast touch sampling
    }
}

void touch_cst9217_hw_reset(void) {
    printf("[TOUCH] Executing dedicated Hardware Reset for CST9217...\n");
    fflush(stdout);

    // 1. Actively drive INT (GPIO 4) HIGH
    gpio_config_t int_out_cfg = {
        .pin_bit_mask = (1ULL << TOUCH_INT_PIN),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    gpio_config(&int_out_cfg);
    gpio_set_level(TOUCH_INT_PIN, 1);
    vTaskDelay(pdMS_TO_TICKS(10));

    // 2. Pulse RST (GPIO 3) LOW for 50ms
    gpio_set_level(LCD_RST_PIN, 0);
    vTaskDelay(pdMS_TO_TICKS(50));
    gpio_set_level(LCD_RST_PIN, 1); // Rising edge

    // 3. Keep INT actively HIGH for 200ms during CST9217 ROM boot
    vTaskDelay(pdMS_TO_TICKS(200));

    // 4. Release INT to Input with Pull-up
    gpio_config_t int_in_cfg = {
        .pin_bit_mask = (1ULL << TOUCH_INT_PIN),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    gpio_config(&int_in_cfg);
    vTaskDelay(pdMS_TO_TICKS(50));
}

esp_err_t touch_cst9217_init(void) {
    printf("[TOUCH] Initializing CST9217 Touch Driver (SDA=48, SCL=47, INT=4 @ 100kHz)...\n");
    fflush(stdout);

    if (!touch_mutex) {
        touch_mutex = xSemaphoreCreateMutex();
    }
    if (!i2c_bus_mutex) {
        i2c_bus_mutex = xSemaphoreCreateMutex();
    }
    if (!s_touch_wake_sem) {
        s_touch_wake_sem = xSemaphoreCreateBinary();
    }

    // Configure Touch INT Pin (GPIO 4) as Input with Pull-up
    gpio_config_t int_cfg = {
        .pin_bit_mask = (1ULL << TOUCH_INT_PIN),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    gpio_config(&int_cfg);

    gpio_pullup_en(I2C_MASTER_SDA_IO);
    gpio_pullup_en(I2C_MASTER_SCL_IO);

    if (!i2c_bus_handle) {
        i2c_master_bus_config_t bus_config = {
            .i2c_port = I2C_NUM_0,
            .sda_io_num = I2C_MASTER_SDA_IO,
            .scl_io_num = I2C_MASTER_SCL_IO,
            .clk_source = I2C_CLK_SRC_DEFAULT,
            .glitch_ignore_cnt = 7,
            .flags.enable_internal_pullup = true,
        };
        esp_err_t err = i2c_new_master_bus(&bus_config, &i2c_bus_handle);
        if (err != ESP_OK) {
            printf("[TOUCH] ERROR: i2c_new_master_bus failed: %s\n", esp_err_to_name(err));
            fflush(stdout);
            return err;
        }
    }

    // Allow I2C bus and internal logic to settle before first transaction
    vTaskDelay(pdMS_TO_TICKS(50));

    // Probe 0x5A directly with up to 3 retries
    bool found_touch = false;
    for (int r = 0; r < 3; r++) {
        if (i2c_master_probe(i2c_bus_handle, CST9217_I2C_ADDR, 30) == ESP_OK) {
            found_touch = true;
            touch_active_addr = CST9217_I2C_ADDR;
            printf("[TOUCH] Detected CST9217 at address 0x%02X on probe attempt %d\n", touch_active_addr, r + 1);
            fflush(stdout);
            break;
        }
        vTaskDelay(pdMS_TO_TICKS(50));
    }

    // AUTO-RECOVERY FOR COLD-BOOT: If initial probe failed, perform hardware reset and retry!
    if (!found_touch) {
        printf("[TOUCH] Cold-boot probe failed (chip not ready). Executing auto-recovery HW reset...\n");
        fflush(stdout);
        touch_cst9217_hw_reset();

        for (int r = 0; r < 5; r++) {
            if (i2c_master_probe(i2c_bus_handle, CST9217_I2C_ADDR, 30) == ESP_OK) {
                found_touch = true;
                touch_active_addr = CST9217_I2C_ADDR;
                printf("[TOUCH] Auto-recovery SUCCESS: CST9217 detected at 0x%02X!\n", touch_active_addr);
                fflush(stdout);
                break;
            }
            vTaskDelay(pdMS_TO_TICKS(50));
        }
    }

    if (!found_touch) {
        printf("[TOUCH] WARNING: CST9217 probe timed out. Defaulting to 0x5A anyway.\n");
        fflush(stdout);
        touch_active_addr = CST9217_I2C_ADDR;
    }

    // Use 100kHz permanently — perfectly stable and immune to weak internal pull-up signal rounding
    i2c_device_config_t dev_cfg = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = touch_active_addr,
        .scl_speed_hz = I2C_MASTER_FREQ_HZ, // 100kHz
    };
    esp_err_t err = i2c_master_bus_add_device(i2c_bus_handle, &dev_cfg, &cst9217_dev_handle);
    if (err != ESP_OK) {
        printf("[TOUCH] ERROR: i2c_master_bus_add_device failed: %s\n", esp_err_to_name(err));
        fflush(stdout);
        return err;
    }

    vTaskDelay(pdMS_TO_TICKS(50));

    // CST9217 Command Mode Init: retry up to 5x
    if (i2c_bus_mutex) xSemaphoreTake(i2c_bus_mutex, portMAX_DELAY);
    bool cmd_ok = false;
    for (int attempt = 0; attempt < 5; attempt++) {
        esp_err_t cmd_err = cst9217_write_reg(CST9217_REG_CMD_MODE, 0x01);
        if (cmd_err == ESP_OK) {
            printf("[TOUCH] Command mode (0xD101=0x01) OK on attempt %d\n", attempt + 1);
            fflush(stdout);
            cmd_ok = true;
            break;
        }
        printf("[TOUCH] Command mode attempt %d failed: %s — retrying...\n", attempt + 1, esp_err_to_name(cmd_err));
        fflush(stdout);
        vTaskDelay(pdMS_TO_TICKS(50));
    }
    if (!cmd_ok) {
        printf("[TOUCH] ERROR: Could not enter command mode after 5 attempts!\n");
        fflush(stdout);
    }
    vTaskDelay(pdMS_TO_TICKS(20));

    // Read checkcode for diagnostics
    uint8_t check_buf[4] = {0};
    if (cst9217_read_reg(CST9217_REG_CHECKCODE, check_buf, 4) == ESP_OK) {
        printf("[TOUCH] Checkcode: 0x%02X%02X%02X%02X\n",
               check_buf[0], check_buf[1], check_buf[2], check_buf[3]);
        fflush(stdout);
    }

    // Read resolution from chip for diagnostics
    uint8_t res_buf[4] = {0};
    if (cst9217_read_reg(CST9217_REG_RESOLUTION, res_buf, 4) == ESP_OK) {
        uint16_t chip_w = ((uint16_t)res_buf[0] << 8) | res_buf[1];
        uint16_t chip_h = ((uint16_t)res_buf[2] << 8) | res_buf[3];
        printf("[TOUCH] Chip resolution: %u x %u\n", chip_w, chip_h);
        fflush(stdout);
    }
    if (i2c_bus_mutex) xSemaphoreGive(i2c_bus_mutex);

    // Spawn touch polling task on Core 0 (Priority 3, 200Hz)
    xTaskCreatePinnedToCore(
        touch_task,
        "touch_task",
        4096,
        NULL,
        3,
        NULL,
        0 // Core 0
    );

    printf("[TOUCH] CST9217 Driver initialized on Core 0 (Priority 3 @ 100kHz I2C)\n");
    fflush(stdout);
    return ESP_OK;
}

bool touch_read(uint16_t *x, uint16_t *y) {
    return touch_read_ts(x, y, NULL);
}

bool touch_read_ts(uint16_t *x, uint16_t *y, uint32_t *sample_ts_us) {
    if (!touch_mutex) {
        if (x) *x = 0;
        if (y) *y = 0;
        if (sample_ts_us) *sample_ts_us = 0;
        return false;
    }
    bool pressed = false;
    if (xSemaphoreTake(touch_mutex, pdMS_TO_TICKS(5)) == pdTRUE) {
        if (x) *x = last_x;
        if (y) *y = last_y;
        if (sample_ts_us) *sample_ts_us = last_sample_ts_us;
        pressed = touch_pressed;
        xSemaphoreGive(touch_mutex);
    } else {
        if (x) *x = last_x;
        if (y) *y = last_y;
        if (sample_ts_us) *sample_ts_us = last_sample_ts_us;
        pressed = touch_pressed;
    }
    return pressed;
}

bool touch_cst9217_poll_once(uint16_t *x, uint16_t *y) {
    uint16_t tx = 0, ty = 0;
    bool pressed = touch_read_internal(&tx, &ty);
    if (x) *x = tx;
    if (y) *y = ty;
    return pressed;
}

void touch_cst9217_sleep_ex(bool keep_wake_irq) {
    s_touch_paused = true;
    for (int i = 0; i < 10 && !s_touch_is_parked; i++) {
        vTaskDelay(pdMS_TO_TICKS(5));
    }
    if (touch_mutex) {
        xSemaphoreTake(touch_mutex, portMAX_DELAY);
        touch_pressed = false;
        xSemaphoreGive(touch_mutex);
    }
    if (!keep_wake_irq && cst9217_dev_handle && i2c_bus_mutex) {
        if (xSemaphoreTake(i2c_bus_mutex, pdMS_TO_TICKS(50)) == pdTRUE) {
            // CST9217 Deep Sleep command: 0xD105
            uint8_t sleep_cmd[2] = {0xD1, 0x05};
            i2c_master_transmit(cst9217_dev_handle, sleep_cmd, sizeof(sleep_cmd), pdMS_TO_TICKS(30));
            xSemaphoreGive(i2c_bus_mutex);
        }
    }
}

void touch_cst9217_sleep(void) {
    touch_cst9217_sleep_ex(false);
}

void touch_cst9217_wake_rst_begin(void) {
    // Shared RST (GPIO 3) resets both CST9217 and CO5300.
    // Drive INT (GPIO 4) HIGH, pulse RST LOW 30ms -> HIGH, then wait 150ms
    // so both CO5300 (tRT >= 120ms) and CST9217 complete hardware reset recovery.
    gpio_hold_dis(LCD_RST_PIN);
    gpio_config_t int_out_cfg = {
        .pin_bit_mask = (1ULL << TOUCH_INT_PIN),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    gpio_config(&int_out_cfg);
    gpio_set_level(TOUCH_INT_PIN, 1);
    vTaskDelay(pdMS_TO_TICKS(5));

    gpio_set_level(LCD_RST_PIN, 0);
    vTaskDelay(pdMS_TO_TICKS(30));
    gpio_set_level(LCD_RST_PIN, 1);
    vTaskDelay(pdMS_TO_TICKS(150));
}

void touch_cst9217_wake_rst_finish(void) {
    gpio_config_t int_in_cfg = {
        .pin_bit_mask = (1ULL << TOUCH_INT_PIN),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    gpio_config(&int_in_cfg);
    vTaskDelay(pdMS_TO_TICKS(20));

    if (cst9217_dev_handle && i2c_bus_mutex) {
        if (xSemaphoreTake(i2c_bus_mutex, pdMS_TO_TICKS(100)) == pdTRUE) {
            for (int attempt = 0; attempt < 3; attempt++) {
                if (cst9217_write_reg(CST9217_REG_CMD_MODE, 0x01) == ESP_OK) {
                    break;
                }
                vTaskDelay(pdMS_TO_TICKS(20));
            }
            xSemaphoreGive(i2c_bus_mutex);
        }
    }
}

void touch_cst9217_resume_task(void) {
    s_touch_paused = false;
    if (s_touch_wake_sem) {
        xSemaphoreGive(s_touch_wake_sem);
    }
}
