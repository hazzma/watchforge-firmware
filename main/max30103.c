#include "max30103.h"
#include "touch_cst9217.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "esp_heap_caps.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include <string.h>
#include <math.h>

static const char *TAG = "MAX30103";

#define REG_INTR_STATUS_1 0x00
#define REG_FIFO_WR_PTR   0x04
#define REG_OVF_COUNTER   0x05
#define REG_FIFO_RD_PTR   0x06
#define REG_FIFO_DATA     0x07
#define REG_FIFO_CONFIG   0x08
#define REG_MODE_CONFIG   0x09
#define REG_SPO2_CONFIG   0x0A
#define REG_LED1_PA       0x0C
#define REG_LED2_PA       0x0D
#define REG_PART_ID       0xFF

#define MEAS_DURATION_MS  15000ULL
#define FINGER_THRESH_IR  20000UL
#define PPG_RING_CAP      256

static i2c_master_dev_handle_t s_dev = NULL;
static bool s_present = false;
static uint8_t s_part_id = 0;

static SemaphoreHandle_t s_live_mux = NULL;
static TaskHandle_t s_meas_task = NULL;
static volatile bool s_run_requested = false;
static int16_t *s_ppg_ring = NULL; // Allocated in PSRAM

static max30103_meas_state_t s_state = MAX30103_MEAS_IDLE;
static max30103_sig_qual_t s_sig_qual = MAX30103_SIG_NO_FINGER;
static bool s_spo2_mode = false;
static int64_t s_start_ms = 0;
static int64_t s_last_finger_ms = 0;

// Signal processing state
static float s_ir_dc = 0.0f;
static float s_red_dc = 0.0f;
static float s_prev_ac = 0.0f;
static float s_prev2_ac = 0.0f;
static float s_ac_ir_peak_max = 50.0f;
static float s_ac_ir_sq_sum = 0.0f;
static float s_ac_red_sq_sum = 0.0f;
static double s_dc_ir_sum = 0.0;
static double s_dc_red_sum = 0.0;
static uint32_t s_valid_samples = 0;

static int64_t s_last_peak_ms = 0;
static uint16_t s_rr_intervals_ms[24];
static uint8_t s_rr_cnt = 0;
static uint16_t s_last_bpm = 0;
static uint8_t s_last_spo2 = 0;
static uint8_t s_progress_pct = 0;
static uint8_t s_rem_sec = 0;
static uint32_t s_ppg_seq = 0;
static uint16_t s_ppg_head = 0;

static esp_err_t write_reg(uint8_t reg, uint8_t val) {
    if (!s_dev || !i2c_bus_mutex) return ESP_ERR_INVALID_STATE;
    if (xSemaphoreTake(i2c_bus_mutex, pdMS_TO_TICKS(30)) != pdTRUE) return ESP_ERR_TIMEOUT;
    uint8_t buf[2] = {reg, val};
    esp_err_t err = i2c_master_transmit(s_dev, buf, 2, pdMS_TO_TICKS(30));
    xSemaphoreGive(i2c_bus_mutex);
    return err;
}

static esp_err_t read_reg(uint8_t reg, uint8_t *out, size_t len) {
    if (!s_dev || !i2c_bus_mutex) return ESP_ERR_INVALID_STATE;
    if (xSemaphoreTake(i2c_bus_mutex, pdMS_TO_TICKS(30)) != pdTRUE) return ESP_ERR_TIMEOUT;
    esp_err_t err = i2c_master_transmit_receive(s_dev, &reg, 1, out, len, pdMS_TO_TICKS(30));
    xSemaphoreGive(i2c_bus_mutex);
    return err;
}

esp_err_t max30103_shutdown(void) {
    if (!s_present) return ESP_ERR_NOT_FOUND;
    esp_err_t err = write_reg(REG_MODE_CONFIG, 0x80);
    write_reg(REG_LED1_PA, 0x00);
    write_reg(REG_LED2_PA, 0x00);
    return err;
}

static void update_live_metrics(void) {
    if (s_rr_cnt >= 2) {
        uint32_t sum = 0;
        for (uint8_t i = 0; i < s_rr_cnt; i++) sum += s_rr_intervals_ms[i];
        uint32_t avg_rr = sum / s_rr_cnt;
        if (avg_rr > 0) {
            uint32_t bpm = 60000U / avg_rr;
            if (bpm >= 40 && bpm <= 200) s_last_bpm = (uint16_t)bpm;
        }
    }
    if (s_valid_samples >= 30 && s_dc_ir_sum > 0.0 && s_dc_red_sum > 0.0 && s_ac_ir_sq_sum > 0.0f) {
        double dc_ir = s_dc_ir_sum / s_valid_samples;
        double dc_red = s_dc_red_sum / s_valid_samples;
        double ac_ir_rms = sqrt(s_ac_ir_sq_sum / s_valid_samples);
        double ac_red_rms = sqrt(s_ac_red_sq_sum / s_valid_samples);
        if (ac_ir_rms > 1.0 && dc_ir > 1000.0 && dc_red > 1000.0) {
            double r = (ac_red_rms / dc_red) / (ac_ir_rms / dc_ir);
            double sp = 110.0 - 25.0 * r;
            if (sp < 85.0) sp = 85.0;
            if (sp > 100.0) sp = 100.0;
            s_last_spo2 = (uint8_t)(sp + 0.5);
        }
    }
}

static void push_ppg_sample(float ac_ir) {
    if (!s_ppg_ring) return;
    float norm = (s_ac_ir_peak_max > 10.0f) ? (ac_ir * 80.0f / s_ac_ir_peak_max) : ac_ir;
    if (norm > 100.0f) norm = 100.0f;
    if (norm < -100.0f) norm = -100.0f;
    s_ppg_ring[s_ppg_head] = (int16_t)norm;
    s_ppg_head = (uint16_t)((s_ppg_head + 1U) % PPG_RING_CAP);
    s_ppg_seq++;
}

static void max30103_sensor_task(void *arg) {
    (void)arg;
    while (1) {
        if (!s_run_requested) {
            ulTaskNotifyTake(pdTRUE, pdMS_TO_TICKS(500));
            continue;
        }

        int64_t now_ms = esp_timer_get_time() / 1000;
        uint32_t elapsed = (now_ms > s_start_ms) ? (uint32_t)(now_ms - s_start_ms) : 0;

        uint8_t wr = 0, rd = 0;
        if (read_reg(REG_FIFO_WR_PTR, &wr, 1) == ESP_OK &&
            read_reg(REG_FIFO_RD_PTR, &rd, 1) == ESP_OK) {
            int avail = ((int)wr - (int)rd) & 0x1F;
            if (avail > 16) avail = 16;
            for (int i = 0; i < avail; i++) {
                uint8_t raw[6] = {0};
                if (read_reg(REG_FIFO_DATA, raw, 6) != ESP_OK) break;
                uint32_t red = (((uint32_t)raw[0] << 16) | ((uint32_t)raw[1] << 8) | raw[2]) & 0x3FFFF;
                uint32_t ir  = (((uint32_t)raw[3] << 16) | ((uint32_t)raw[4] << 8) | raw[5]) & 0x3FFFF;

                if (xSemaphoreTake(s_live_mux, pdMS_TO_TICKS(5)) == pdTRUE) {
                    if (ir >= FINGER_THRESH_IR) {
                        s_last_finger_ms = now_ms;
                        if (s_ir_dc == 0.0f) s_ir_dc = (float)ir;
                        if (s_red_dc == 0.0f) s_red_dc = (float)red;
                        s_ir_dc = s_ir_dc * 0.98f + (float)ir * 0.02f;
                        s_red_dc = s_red_dc * 0.98f + (float)red * 0.02f;

                        float ac_ir = (float)ir - s_ir_dc;
                        float ac_red = (float)red - s_red_dc;
                        s_dc_ir_sum += (double)s_ir_dc;
                        s_dc_red_sum += (double)s_red_dc;
                        s_ac_ir_sq_sum += ac_ir * ac_ir;
                        s_ac_red_sq_sum += ac_red * ac_red;
                        s_valid_samples++;

                        if (elapsed > 1200) {
                            if (fabsf(ac_ir) > s_ac_ir_peak_max) s_ac_ir_peak_max = fabsf(ac_ir);
                            else s_ac_ir_peak_max *= 0.985f;
                            float thresh = s_ac_ir_peak_max * 0.30f;
                            if (thresh < 6.0f) thresh = 6.0f;

                            if (s_prev_ac > s_prev2_ac && s_prev_ac > ac_ir && s_prev_ac > thresh) {
                                int64_t approx_sample_ms = now_ms - (int64_t)(avail - 1 - i) * 40;
                                if (s_last_peak_ms > 0) {
                                    int64_t rr = approx_sample_ms - s_last_peak_ms;
                                    if (rr >= 300 && rr <= 1500) {
                                        if (s_rr_cnt < 24) {
                                            s_rr_intervals_ms[s_rr_cnt++] = (uint16_t)rr;
                                        }
                                        s_last_peak_ms = approx_sample_ms;
                                    } else if (rr > 1500) {
                                        s_last_peak_ms = approx_sample_ms;
                                    }
                                } else {
                                    s_last_peak_ms = approx_sample_ms;
                                }
                            }
                        }
                        s_prev2_ac = s_prev_ac;
                        s_prev_ac = ac_ir;
                        push_ppg_sample(ac_ir);
                        s_sig_qual = (s_ac_ir_peak_max >= 18.0f) ? MAX30103_SIG_GOOD : MAX30103_SIG_WEAK;
                    } else {
                        s_sig_qual = MAX30103_SIG_NO_FINGER;
                        push_ppg_sample(0.0f);
                    }
                    xSemaphoreGive(s_live_mux);
                }
            }
        }

        if (xSemaphoreTake(s_live_mux, pdMS_TO_TICKS(5)) == pdTRUE) {
            update_live_metrics();
            uint32_t pct = (elapsed * 100U) / (uint32_t)MEAS_DURATION_MS;
            s_progress_pct = (pct > 100U) ? 100U : (uint8_t)pct;
            s_rem_sec = (elapsed >= MEAS_DURATION_MS) ? 0 : (uint8_t)((MEAS_DURATION_MS - elapsed + 999) / 1000);

            if (elapsed > 3000 && (now_ms - s_last_finger_ms) > 3500) {
                s_state = MAX30103_MEAS_NO_FINGER;
                s_run_requested = false;
                xSemaphoreGive(s_live_mux);
                max30103_shutdown();
                continue;
            } else if (elapsed >= MEAS_DURATION_MS) {
                if (s_last_bpm == 0 && s_last_spo2 == 0) {
                    s_state = MAX30103_MEAS_NO_FINGER;
                } else {
                    s_state = MAX30103_MEAS_DONE;
                }
                s_run_requested = false;
                xSemaphoreGive(s_live_mux);
                max30103_shutdown();
                continue;
            }
            xSemaphoreGive(s_live_mux);
        }
        vTaskDelay(pdMS_TO_TICKS(40));
    }
}

esp_err_t max30103_init(void) {
    if (!s_live_mux) s_live_mux = xSemaphoreCreateMutex();
    if (!s_ppg_ring) {
        s_ppg_ring = (int16_t *)heap_caps_calloc(PPG_RING_CAP, sizeof(int16_t), MALLOC_CAP_SPIRAM);
        if (!s_ppg_ring) s_ppg_ring = (int16_t *)calloc(PPG_RING_CAP, sizeof(int16_t));
    }

    if (!i2c_bus_handle || !i2c_bus_mutex) return ESP_ERR_INVALID_STATE;
    if (xSemaphoreTake(i2c_bus_mutex, pdMS_TO_TICKS(50)) != pdTRUE) return ESP_ERR_TIMEOUT;

    esp_err_t probe = i2c_master_probe(i2c_bus_handle, MAX30103_I2C_ADDR, 25);
    if (probe == ESP_OK && !s_dev) {
        i2c_device_config_t dev_cfg = {
            .dev_addr_length = I2C_ADDR_BIT_LEN_7,
            .device_address = MAX30103_I2C_ADDR,
            .scl_speed_hz = I2C_MASTER_FREQ_HZ,
        };
        if (i2c_master_bus_add_device(i2c_bus_handle, &dev_cfg, &s_dev) == ESP_OK) {
            s_present = true;
        }
    } else if (probe == ESP_OK && s_dev) {
        s_present = true;
    } else {
        s_present = false;
    }
    xSemaphoreGive(i2c_bus_mutex);

    if (!s_present) {
        ESP_LOGW(TAG, "MAX30103 (0x57) not detected on I2C bus");
        return ESP_ERR_NOT_FOUND;
    }

    read_reg(REG_PART_ID, &s_part_id, 1);
    max30103_shutdown();
    if (!s_meas_task) {
        xTaskCreatePinnedToCore(max30103_sensor_task, "max30103", 3072, NULL, 2, &s_meas_task, 0);
    }
    ESP_LOGI(TAG, "MAX30103 initialized (part_id=0x%02X, async task ready)", s_part_id);
    return ESP_OK;
}

bool max30103_is_present(void) { return s_present; }
uint8_t max30103_get_part_id(void) { return s_part_id; }

void max30103_meas_start(bool spo2_mode) {
    if (!s_live_mux) s_live_mux = xSemaphoreCreateMutex();
    if (xSemaphoreTake(s_live_mux, pdMS_TO_TICKS(10)) == pdTRUE) {
        s_spo2_mode = spo2_mode;
        s_last_bpm = 0;
        s_last_spo2 = 0;
        s_ir_dc = 0.0f;
        s_red_dc = 0.0f;
        s_prev_ac = 0.0f;
        s_prev2_ac = 0.0f;
        s_ac_ir_peak_max = 50.0f;
        s_ac_ir_sq_sum = 0.0f;
        s_ac_red_sq_sum = 0.0f;
        s_dc_ir_sum = 0.0;
        s_dc_red_sum = 0.0;
        s_valid_samples = 0;
        s_last_peak_ms = 0;
        s_rr_cnt = 0;
        s_progress_pct = 0;
        s_rem_sec = (uint8_t)(MEAS_DURATION_MS / 1000ULL);
        s_ppg_seq = 0;
        s_ppg_head = 0;
        s_sig_qual = MAX30103_SIG_NO_FINGER;
        if (s_ppg_ring) memset(s_ppg_ring, 0, PPG_RING_CAP * sizeof(int16_t));
        s_start_ms = esp_timer_get_time() / 1000;
        s_last_finger_ms = s_start_ms;
        s_state = s_present ? MAX30103_MEAS_RUNNING : MAX30103_MEAS_NO_SENSOR;
        xSemaphoreGive(s_live_mux);
    }

    if (!s_present) return;

    write_reg(REG_MODE_CONFIG, 0x40);
    vTaskDelay(pdMS_TO_TICKS(5));
    write_reg(REG_FIFO_WR_PTR, 0x00);
    write_reg(REG_OVF_COUNTER, 0x00);
    write_reg(REG_FIFO_RD_PTR, 0x00);
    write_reg(REG_FIFO_CONFIG, 0x4F);
    write_reg(REG_SPO2_CONFIG, 0x47);
    write_reg(REG_LED1_PA, 0x6F);
    write_reg(REG_LED2_PA, 0x6F);
    write_reg(REG_MODE_CONFIG, 0x03); // SpO2 mode (Red + IR simultaneously)

    uint8_t dummy = 0;
    read_reg(REG_INTR_STATUS_1, &dummy, 1);

    s_run_requested = true;
    if (s_meas_task) xTaskNotifyGive(s_meas_task);
}

bool max30103_get_live(max30103_live_t *out) {
    if (!out) return false;
    memset(out, 0, sizeof(*out));
    if (!s_live_mux || xSemaphoreTake(s_live_mux, pdMS_TO_TICKS(5)) != pdTRUE) {
        return false;
    }
    out->state = s_state;
    out->sig_qual = s_sig_qual;
    out->progress_pct = s_progress_pct;
    out->rem_sec = s_rem_sec;
    out->bpm = s_last_bpm;
    out->spo2 = s_last_spo2;
    out->ppg_seq = s_ppg_seq;
    if (s_ppg_ring && s_ppg_seq > 0) {
        uint8_t n = (s_ppg_seq < MAX30103_PPG_BUF_LEN) ? (uint8_t)s_ppg_seq : MAX30103_PPG_BUF_LEN;
        out->ppg_count = n;
        for (uint8_t i = 0; i < n; i++) {
            uint16_t idx = (uint16_t)((s_ppg_head + PPG_RING_CAP - n + i) % PPG_RING_CAP);
            out->ppg_samples[i] = s_ppg_ring[idx];
        }
    }
    xSemaphoreGive(s_live_mux);
    return true;
}

max30103_meas_state_t max30103_meas_tick(uint8_t *progress_pct, uint8_t *rem_sec,
                                         uint16_t *out_bpm, uint8_t *out_spo2) {
    max30103_live_t live;
    if (!max30103_get_live(&live)) return s_state;
    if (progress_pct) *progress_pct = live.progress_pct;
    if (rem_sec) *rem_sec = live.rem_sec;
    if (out_bpm) *out_bpm = live.bpm;
    if (out_spo2) *out_spo2 = live.spo2;
    return live.state;
}

void max30103_meas_stop(void) {
    s_run_requested = false;
    if (s_live_mux && xSemaphoreTake(s_live_mux, pdMS_TO_TICKS(10)) == pdTRUE) {
        s_state = MAX30103_MEAS_IDLE;
        xSemaphoreGive(s_live_mux);
    } else {
        s_state = MAX30103_MEAS_IDLE;
    }
    max30103_shutdown();
}
