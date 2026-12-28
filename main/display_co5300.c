#include "esp_timer.h"
#include "display_co5300.h"
#include "wf_frame_trace.h"
#include <string.h>
#include <stdlib.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include "driver/gpio.h"
#include "driver/spi_master.h"
#include "esp_log.h"
#include "esp_heap_caps.h"

static const char *TAG = "CO5300";
static volatile uint8_t s_cs_level = 1;
static volatile uint8_t s_spi_stage = 0;
static volatile uint8_t s_last_cmd_opcode = 0;
static volatile uint8_t s_last_chunk_idx = 0;
static volatile int32_t s_last_spi_ret = 0;
uint8_t display_get_spi_stage(void) { return s_spi_stage; }
void display_get_spi_debug(uint8_t *out_opcode, uint8_t *out_chunk, int32_t *out_ret) {
    if (out_opcode) *out_opcode = s_last_cmd_opcode;
    if (out_chunk) *out_chunk = s_last_chunk_idx;
    if (out_ret) *out_ret = s_last_spi_ret;
}
#define CS_LOW()   do { s_cs_level = 0; gpio_set_level(LCD_CS_PIN, 0); } while (0)
#define CS_HIGH()  do { s_cs_level = 1; gpio_set_level(LCD_CS_PIN, 1); } while (0)
static spi_device_handle_t spi_dev = NULL;

static SemaphoreHandle_t s_te_sem = NULL;
static volatile uint32_t s_last_te_time_us = 0;
static volatile uint32_t s_last_te_elapsed_us = 0;
static uint32_t s_te_smart_window_us = SMART_TE_WINDOW_US;
static SemaphoreHandle_t s_dma_flush_sem = NULL;
static volatile bool s_dma_flush_in_progress = false;
static volatile uint32_t s_last_dma_start_us = 0;
static volatile uint32_t s_last_dma_duration_us = 0;
static int s_pending_brightness = -1;
static uint8_t s_saved_brightness = 0xD2; // Default ~82%
static volatile bool s_display_sleeping = false;
// Commands share the pixel queue, but never overlap a pixel transaction.
// The descriptor and its inline payload must survive a late completion.
static spi_transaction_ext_t s_command;
static volatile bool s_command_pending;
static volatile int s_in_flight_chunks = 0;
static display_tx_result_cb_t s_tx_result_cb = NULL;
static display_flush_ready_cb_t s_flush_ready_cb = NULL;
static portMUX_TYPE s_te_spinlock = portMUX_INITIALIZER_UNLOCKED;
static volatile uint32_t s_te_seq = 0;
static const void *s_buf_ptrs[2] = {NULL, NULL};
static volatile disp_buf_state_t s_buf_states[2] = {DISP_BUF_FREE, DISP_BUF_FREE};
static volatile uint32_t s_tx_fault_count = 0;

void display_set_tx_result_cb(display_tx_result_cb_t cb) {
    s_tx_result_cb = cb;
}

void display_set_flush_ready_cb(display_flush_ready_cb_t cb) {
    s_flush_ready_cb = cb;
}

void display_buf_register(int buf_id, const void *ptr) {
    if (buf_id == 0 || buf_id == 1) {
        s_buf_ptrs[buf_id] = ptr;
        s_buf_states[buf_id] = DISP_BUF_FREE;
    }
}

int display_buf_id_from_ptr(const void *ptr) {
    if (ptr && ptr == s_buf_ptrs[0]) return 0;
    if (ptr && ptr == s_buf_ptrs[1]) return 1;
    return -1;
}

disp_buf_state_t display_buf_get_state(int buf_id) {
    if (buf_id == 0 || buf_id == 1) return s_buf_states[buf_id];
    return DISP_BUF_FREE;
}

uint32_t display_get_tx_fault_count(void) {
    return s_tx_fault_count;
}

bool display_wait_fresh_te(uint32_t *out_seq, uint32_t *out_ts_us, uint32_t timeout_ms) {
    if (!s_te_sem) return false;
    uint32_t seq0 = 0, ts0 = 0;
    display_get_te_snapshot(&seq0, &ts0);
    xSemaphoreTake(s_te_sem, 0);
    int64_t deadline = esp_timer_get_time() + (int64_t)timeout_ms * 1000LL;
    while (1) {
        uint32_t cur_seq = 0, cur_ts = 0;
        display_get_te_snapshot(&cur_seq, &cur_ts);
        if (cur_seq != seq0) {
            if (out_seq) *out_seq = cur_seq;
            if (out_ts_us) *out_ts_us = cur_ts;
            return true;
        }
        int64_t rem_us = deadline - esp_timer_get_time();
        if (rem_us <= 0) {
            if (out_seq) *out_seq = cur_seq;
            if (out_ts_us) *out_ts_us = cur_ts;
            return false;
        }
        uint32_t wait_ms = (uint32_t)((rem_us + 999) / 1000);
        if (xSemaphoreTake(s_te_sem, pdMS_TO_TICKS(wait_ms)) != pdTRUE) {
            display_get_te_snapshot(&cur_seq, &cur_ts);
            if (out_seq) *out_seq = cur_seq;
            if (out_ts_us) *out_ts_us = cur_ts;
            return (cur_seq != seq0);
        }
    }
}

void display_get_te_snapshot(uint32_t *seq, uint32_t *ts_us) {
    portENTER_CRITICAL(&s_te_spinlock);
    if (seq) *seq = s_te_seq;
    if (ts_us) *ts_us = s_last_te_time_us;
    portEXIT_CRITICAL(&s_te_spinlock);
}

int display_get_spi_freq_khz(void) {
    if (!spi_dev) return 0;
    int freq_khz = 0;
    spi_device_get_actual_freq(spi_dev, &freq_khz);
    return freq_khz;
}

void display_set_te_smart_window_us(uint32_t window_us) {
    s_te_smart_window_us = window_us;
}

uint32_t display_get_last_dma_time_us(void) {
    return s_last_dma_duration_us;
}

uint32_t display_get_last_te_elapsed_us(void) {
    return s_last_te_elapsed_us;
}

static volatile uint32_t s_last_spi_cmd_time_us = 0;
static volatile uint32_t s_last_queue_block_time_us = 0;
static volatile uint32_t s_last_buf_wait_time_us = 0;

uint32_t display_get_last_spi_cmd_time_us(void) { return s_last_spi_cmd_time_us; }
uint32_t display_get_last_queue_block_time_us(void) { return s_last_queue_block_time_us; }
uint32_t display_get_last_buf_wait_time_us(void) { return s_last_buf_wait_time_us; }


static void IRAM_ATTR te_gpio_isr_handler(void *arg) {
    uint32_t now_us = (uint32_t)esp_timer_get_time();
    portENTER_CRITICAL_ISR(&s_te_spinlock);
    s_last_te_time_us = now_us;
    s_te_seq++;
    portEXIT_CRITICAL_ISR(&s_te_spinlock);
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    if (s_te_sem) {
        xSemaphoreGiveFromISR(s_te_sem, &xHigherPriorityTaskWoken);
        if (xHigherPriorityTaskWoken) {
            portYIELD_FROM_ISR();
        }
    }
}

typedef struct {
    uint32_t refresh_id;
    uint16_t band_idx;
    int8_t   buf_id;
    bool     is_last_chunk;
    bool     is_last_band;
    volatile uint32_t isr_done_us;
    volatile uint32_t dma_dur_us;
    bool     in_use;
} wf_spi_tag_t;
static wf_spi_tag_t s_async_tag_pool[8];
static uint8_t s_tag_cursor = 0;
static bool s_tx_faulted = false;
static bool s_lvgl_ownership_en = true;
static bool s_lvgl_ack_pending = false;
static bool s_partial_abort_pending = false;
static disp_tx_owner_t s_last_owner = DISP_OWNER_NONE;
static uint32_t s_queued_chunks_total = 0;
static uint32_t s_returned_chunks_total = 0;
static int32_t  s_last_fault_err = 0;
static uint32_t s_last_fault_us = 0;
static uint32_t s_last_progress_us = 0;
static uint32_t s_last_submit_us = 0;
static uint32_t s_ack_callbacks_total = 0;
static uint32_t s_last_tx_done_us = 0;
static uint32_t s_last_final_rid = 0;
static uint32_t s_last_final_done_us = 0;
static uint32_t s_last_final_dur_us = 0;
static bool     s_last_final_valid = false;
static uint32_t s_last_tx_dur_us = 0;
static bool s_last_tx_valid = false;

void display_set_lvgl_ownership_enabled(bool enabled) {
    s_lvgl_ownership_en = enabled;
}

bool display_has_lvgl_ack_pending(void) {
    return s_lvgl_ack_pending;
}

bool display_consume_partial_abort(void) {
    if (s_partial_abort_pending && s_in_flight_chunks == 0 && !s_tx_faulted) {
        s_partial_abort_pending = false;
        return true;
    }
    return false;
}

void display_get_tx_postmortem(display_tx_postmortem_t *out) {
    if (!out) return;
    out->last_owner = s_last_owner;
    out->queued_chunks = s_queued_chunks_total;
    out->returned_chunks = s_returned_chunks_total;
    out->in_flight_chunks = s_in_flight_chunks;
    out->command_pending = s_command_pending;
    out->lvgl_ack_pending = s_lvgl_ack_pending;
    out->tx_faulted = s_tx_faulted;
    out->partial_abort_pending = s_partial_abort_pending;
    out->fault_count = s_tx_fault_count;
    out->last_err = s_last_fault_err;
    out->last_fault_us = s_last_fault_us;
    out->last_progress_us = s_last_progress_us;
    out->last_submit_us = s_last_submit_us;
    out->last_done_us = s_last_tx_done_us;
    out->cs_level = s_cs_level;
    out->ack_callbacks = s_ack_callbacks_total;
}

/* Single exactly-once LVGL completion path.
 * Clears s_lvgl_ack_pending BEFORE invoking callback to prevent re-entrant double ack. */
static void complete_lvgl_ack_if_idle(void) {
    if (s_lvgl_ack_pending && !s_command_pending && s_in_flight_chunks == 0) {
        s_lvgl_ack_pending = false;
        if (s_lvgl_ownership_en && s_flush_ready_cb) {
            s_ack_callbacks_total++;
            s_flush_ready_cb();
        }
    }
}

bool display_is_tx_faulted(void) {
    return s_tx_faulted;
}

bool display_get_last_tx_completion(uint32_t *out_done_us, uint32_t *out_dur_us) {
    if (!s_last_tx_valid) return false;
    if (out_done_us) *out_done_us = s_last_tx_done_us;
    if (out_dur_us) *out_dur_us = s_last_tx_dur_us;
    return true;
}

bool display_get_last_final_completion(uint32_t *out_rid, uint32_t *out_done_us, uint32_t *out_dur_us) {
    if (!s_last_final_valid) return false;
    if (out_rid) *out_rid = s_last_final_rid;
    if (out_done_us) *out_done_us = s_last_final_done_us;
    if (out_dur_us) *out_dur_us = s_last_final_dur_us;
    return true;
}

static void IRAM_ATTR spi_post_transfer_cb(spi_transaction_t *trans) {
    wf_spi_tag_t *tag = (wf_spi_tag_t *)trans->user;
    if (tag && tag->is_last_chunk) {
        uint32_t now_us = (uint32_t)esp_timer_get_time();
        uint32_t dur = (uint32_t)(now_us - s_last_dma_start_us);
        tag->isr_done_us = now_us;
        tag->dma_dur_us = dur;
        s_last_dma_duration_us = dur;
        s_cs_level = 1;
        gpio_set_level(LCD_CS_PIN, 1);
        s_dma_flush_in_progress = false;
        if (s_dma_flush_sem) {
            BaseType_t xHigherPriorityTaskWoken = pdFALSE;
            xSemaphoreGiveFromISR(s_dma_flush_sem, &xHigherPriorityTaskWoken);
            if (xHigherPriorityTaskWoken) {
                portYIELD_FROM_ISR();
            }
        }
    }
}

bool display_wait_te_smart(void) {
    if (!s_te_sem) return false;
    if (s_te_smart_window_us == 0xFFFFFFFF) {
        // Mode: TE completely disabled (free run)
        return true;
    }
    uint32_t now = esp_timer_get_time();
    uint32_t elapsed = now - s_last_te_time_us;
    s_last_te_elapsed_us = elapsed;
    // If recent TE pulse arrived within configured safe window, we are safely in the vertical blanking zone
    if (elapsed < s_te_smart_window_us) {
        return true;
    }
    // Otherwise wait for the upcoming TE rising edge
    xSemaphoreTake(s_te_sem, 0); // Drain stale
    return (xSemaphoreTake(s_te_sem, pdMS_TO_TICKS(18)) == pdTRUE);
}


bool IRAM_ATTR display_sync_slice_te(int16_t y1, int16_t y2) {
    if (!s_te_sem || s_te_smart_window_us == 0xFFFFFFFF) return true;

    // ANTI-TEARING: Hard TE-gate on first slice only.
    // Rationale: Scanline estimation is inherently inaccurate on AMOLED panels
    // (non-linear scan, variable blanking). Instead, we do a hard TE wait at
    // frame start, then blast all remaining slices ASAP. At 80MHz QSPI, all
    // 5 slices transfer in ~10.3ms, well within the 16.67ms panel period.
    // Heavy tiles (>16.67ms render) will cleanly drop frames instead of tearing.
    if (y1 == 0) {
        // Always hard-wait for the next TE rising edge (drain any stale pulse first)
        xSemaphoreTake(s_te_sem, 0);
        return (xSemaphoreTake(s_te_sem, pdMS_TO_TICKS(18)) == pdTRUE);
    }

    // Middle/lower slices: no delay, blast immediately after DMA buffer is free.
    // The panel is in vertical blanking or early scan — our 10.3ms transfer
    // window fits comfortably within the 16.67ms panel period.
    return true;
}

static void record_spi_error(esp_err_t err) {
    s_last_spi_ret = s_last_fault_err = (int32_t)err;
    s_last_fault_us = (uint32_t)esp_timer_get_time();
    s_tx_fault_count++;
}

// CS and the descriptor stay owned until this exact command returns.
static bool reap_command(uint32_t timeout_ms) {
    spi_transaction_t *done = NULL;
    esp_err_t err = spi_device_get_trans_result(spi_dev, &done, pdMS_TO_TICKS(timeout_ms));
    if (err == ESP_OK && done != &s_command.base) err = ESP_ERR_INVALID_RESPONSE;
    if (err != ESP_OK) {
        if (timeout_ms || err != ESP_ERR_TIMEOUT) {
            record_spi_error(err);
            s_tx_faulted = true;
        }
        return false;
    }
    CS_HIGH();
    s_command_pending = false;
    s_tx_faulted = false;
    s_spi_stage = 0;
    s_last_progress_us = (uint32_t)esp_timer_get_time();
    return true;
}

bool display_reap_done(uint32_t timeout_ms) {
    if (s_command_pending && !reap_command(timeout_ms)) return false;
    if (!spi_dev || s_in_flight_chunks <= 0) {
        if (s_in_flight_chunks <= 0) {
            s_in_flight_chunks = 0;
            s_dma_flush_in_progress = false;
            s_tx_faulted = false;
            if (s_buf_states[0] == DISP_BUF_QUEUED) s_buf_states[0] = DISP_BUF_FREE;
            if (s_buf_states[1] == DISP_BUF_QUEUED) s_buf_states[1] = DISP_BUF_FREE;
            CS_HIGH();
            complete_lvgl_ack_if_idle();
        }
        return true;
    }
    uint64_t t0 = esp_timer_get_time();
    bool all_ok = true;
    s_spi_stage = 1;
    while (s_in_flight_chunks > 0) {
        spi_transaction_t *r_trans = NULL;
        esp_err_t err = spi_device_get_trans_result(spi_dev, &r_trans, pdMS_TO_TICKS(timeout_ms));
        if (err == ESP_OK) {
            s_in_flight_chunks--;
            s_returned_chunks_total++;
            s_last_progress_us = (uint32_t)esp_timer_get_time();
            wf_spi_tag_t *tag = r_trans ? (wf_spi_tag_t *)r_trans->user : NULL;
            if (tag && tag->in_use) {
                if (tag->is_last_chunk && (tag->buf_id == 0 || tag->buf_id == 1)) {
                    s_buf_states[tag->buf_id] = DISP_BUF_FREE;
                }
                if (tag->is_last_chunk) {
                    s_last_tx_done_us = tag->isr_done_us;
                    s_last_tx_dur_us = tag->dma_dur_us;
                    s_last_tx_valid = (tag->isr_done_us != 0);
                    if (tag->is_last_band && tag->isr_done_us != 0) {
                        s_last_final_rid = tag->refresh_id;
                        s_last_final_done_us = tag->isr_done_us;
                        s_last_final_dur_us = tag->dma_dur_us;
                        s_last_final_valid = true;
                    }
                }
                if (s_tx_result_cb) {
                    s_tx_result_cb(tag->refresh_id, tag->band_idx, tag->is_last_chunk, tag->is_last_band,
                                   true, false, tag->isr_done_us, tag->dma_dur_us);
                }
                tag->in_use = false;
            }
        } else {
            if (timeout_ms == 0 && err == ESP_ERR_TIMEOUT) {
                all_ok = false;
                break; // Non-blocking poll: still in flight, preserve ownership & ack obligation
            }
            /* Timeout or driver error: preserve transaction/buffer ownership, CS_LOW,
             * tag->in_use, and s_lvgl_ack_pending until accepted descriptors return. */
            s_last_fault_err = (int32_t)err;
            s_last_fault_us = (uint32_t)esp_timer_get_time();
            if (!s_tx_faulted) {
                ESP_LOGW(TAG, "TX reap fault: err=%s owner=%d in_flight=%d ack=%d timeout_ms=%lu",
                         esp_err_to_name(err), (int)s_last_owner, s_in_flight_chunks,
                         s_lvgl_ack_pending ? 1 : 0, (unsigned long)timeout_ms);
            }
            s_tx_fault_count++;
            s_tx_faulted = true;
            all_ok = false;
            break;
        }
    }
    if (s_in_flight_chunks == 0) {
        if (s_dma_flush_sem) xSemaphoreTake(s_dma_flush_sem, 0);
        s_dma_flush_in_progress = false;
        s_tx_faulted = false;
        if (s_buf_states[0] == DISP_BUF_QUEUED) s_buf_states[0] = DISP_BUF_FREE;
        if (s_buf_states[1] == DISP_BUF_QUEUED) s_buf_states[1] = DISP_BUF_FREE;
        CS_HIGH();
        complete_lvgl_ack_if_idle();
    }
    s_last_buf_wait_time_us = (uint32_t)(esp_timer_get_time() - t0);
    s_spi_stage = 0;
    return all_ok && !s_tx_faulted;
}

bool display_wait_flush_done(void) {
    if (!spi_dev) return true;
    if (display_reap_done(50)) return true;
    /* Bounded second-chance reap for late completions */
    return display_reap_done(50);
}

bool display_wait_te(uint32_t timeout_ms) {
    if (!s_te_sem) return false;
    xSemaphoreTake(s_te_sem, 0); // Drain any stale pulse
    return (xSemaphoreTake(s_te_sem, pdMS_TO_TICKS(timeout_ms)) == pdTRUE);
}


// Avoid switching an interrupt-driven SPI device to polling mode between
// bands. ESP-IDF 6.0.1 polling_transmit takes the bus with portMAX_DELAY.
static bool send_command(uint8_t cmd, uint32_t data, unsigned bytes) {
    if (!spi_dev || s_command_pending || s_in_flight_chunks || s_tx_faulted) return false;
    s_last_cmd_opcode = cmd;
    s_last_chunk_idx = 0xff;
    s_spi_stage = bytes == 0 ? 2 : (bytes == 1 ? 3 : 4);
    memset(&s_command, 0, sizeof(s_command));
    spi_transaction_t *t = &s_command.base;
    t->cmd = 0x02;
    t->addr = (uint32_t)cmd << 8;
    if (bytes) {
        t->flags = SPI_TRANS_USE_TXDATA;
        t->length = bytes * 8;
        for (unsigned i = 0; i < bytes; ++i)
            t->tx_data[i] = (uint8_t)(data >> (8 * (bytes - 1 - i)));
    }
    CS_LOW();
    esp_err_t err = spi_device_queue_trans(spi_dev, t, pdMS_TO_TICKS(20));
    s_last_spi_ret = (int32_t)err;
    if (err != ESP_OK) {
        CS_HIGH();
        record_spi_error(err);
        s_spi_stage = 0;
        return false;
    }
    s_command_pending = true;
    return reap_command(20);
}

static bool write_cmd(uint8_t cmd) { return send_command(cmd, 0, 0); }
static bool write_cmd_data8(uint8_t cmd, uint8_t data) { return send_command(cmd, data, 1); }
static bool write_cmd_data16_data16(uint8_t cmd, uint16_t d1, uint16_t d2) {
    return send_command(cmd, ((uint32_t)d1 << 16) | d2, 4);
}

void display_set_brightness(uint8_t level) {
    // Non-blocking stage: updates pending brightness without touching SPI bus in user thread!
    __atomic_store_n(&s_pending_brightness, (int)level, __ATOMIC_RELEASE);
}

void display_apply_pending_brightness(void) {
    if (__atomic_load_n(&s_pending_brightness, __ATOMIC_ACQUIRE) >= 0 &&
        spi_dev && !s_display_sleeping) {
        if (!display_wait_flush_done()) return;
        int pending = __atomic_exchange_n(&s_pending_brightness, -1, __ATOMIC_ACQ_REL);
        if (pending < 0) return;
        uint8_t b = (uint8_t)pending;
        if (!write_cmd_data8(0x51, b)) {
            // Do not overwrite a more recent slider value on a retry.
            int empty = -1;
            __atomic_compare_exchange_n(&s_pending_brightness, &empty, pending, false,
                                        __ATOMIC_RELEASE, __ATOMIC_RELAXED);
            return;
        }
        s_saved_brightness = b;
        ESP_LOGD(TAG, "Hardware AMOLED brightness applied safely: 0x%02X (%d)", b, b);
    }
}

bool display_sleep_enter(void) {
    if (!spi_dev || !display_wait_flush_done()) return false;
    if (s_display_sleeping) return true;
    if (!write_cmd_data8(0x51, 0x00) || !write_cmd(0x28)) return false;
    vTaskDelay(pdMS_TO_TICKS(20));
    if (!write_cmd(0x10)) {
        // A queued sleep command may still reach the controller. A later
        // recovery must drain it and repeat the full wake sequence.
        if (s_command_pending) {
            s_display_sleeping = true;
            vTaskDelay(pdMS_TO_TICKS(120));
        }
        return false;
    }
    vTaskDelay(pdMS_TO_TICKS(120));
    gpio_intr_disable(LCD_TE_PIN);
    s_display_sleeping = true;
    return true;
}

bool display_wake_prepare(void) {
    if (!spi_dev || !display_wait_flush_done()) return false;
    gpio_hold_dis(LCD_EN_PIN);
    gpio_set_level(LCD_EN_PIN, 1);
    gpio_hold_en(LCD_EN_PIN);
    if (!write_cmd(0x11)) return false;
    vTaskDelay(pdMS_TO_TICKS(120));
    if (!write_cmd_data8(0xFE, 0x00) || !write_cmd_data8(0xC4, 0x80) ||
        !write_cmd_data8(0x3A, 0x55) || !write_cmd_data8(0x53, 0x20) ||
        !write_cmd_data8(0x63, 0xFF) || !write_cmd_data8(0x51, 0x00) ||
        !write_cmd_data8(0x58, 0x00) || !write_cmd_data8(0x35, 0x00)) return false;
    s_display_sleeping = false;
    gpio_intr_enable(LCD_TE_PIN);
    return true;
}

bool display_wake_display_on(uint8_t target_brightness) {
    if (!spi_dev || s_display_sleeping || !display_wait_flush_done()) return false;
    __atomic_store_n(&s_pending_brightness, -1, __ATOMIC_RELEASE);
    if (!write_cmd(0x29)) return false;
    vTaskDelay(pdMS_TO_TICKS(20));
    for (int step = 1; step <= 4; step++) {
        uint8_t b = (uint8_t)((target_brightness * step) / 4);
        if (!write_cmd_data8(0x51, b)) return false;
        if (step < 4) vTaskDelay(pdMS_TO_TICKS(5));
    }
    s_saved_brightness = target_brightness;
    return true;
}

void display_set_brightness_immediate(uint8_t level) {
    if (!spi_dev || s_display_sleeping) return;
    __atomic_store_n(&s_pending_brightness, (int)level, __ATOMIC_RELEASE);
}

void display_sleep_exit(void) {
    if (!spi_dev || !s_display_sleeping) return;
    if (display_wake_prepare()) display_wake_display_on(s_saved_brightness);
}

bool display_is_sleeping(void) {
    return s_display_sleeping;
}

void display_draw_bitmap(int16_t x, int16_t y, const uint16_t *bitmap, int16_t w, int16_t h) {
    if (!spi_dev || !bitmap || w <= 0 || h <= 0) return;
    if (!display_wait_flush_done()) return;

    if (x < 0) x = 0;
    if (y < 0) y = 0;
    if (x + w > LCD_W) w = LCD_W - x;
    if (y + h > LCD_H) h = LCD_H - y;
    if (w <= 0 || h <= 0) return;

    uint16_t x0 = x + LCD_COL_OFFSET;
    uint16_t x1 = x + w - 1 + LCD_COL_OFFSET;
    uint16_t y0 = y + LCD_ROW_OFFSET;
    uint16_t y1 = y + h - 1 + LCD_ROW_OFFSET;

    if (!write_cmd_data16_data16(0x2A, x0, x1) ||
        !write_cmd_data16_data16(0x2B, y0, y1) || !write_cmd(0x2C)) return;

    uint32_t total_bytes = (uint32_t)w * h * 2;
    const uint8_t *ptr = (const uint8_t *)bitmap;
    const uint32_t MAX_DMA_CHUNK = 32000; // SPI hardware transaction limit is 32764 bytes

    bool first_send = true;
    CS_LOW();
    while (total_bytes > 0) {
        uint32_t chunk = (total_bytes > MAX_DMA_CHUNK) ? MAX_DMA_CHUNK : total_bytes;
        spi_transaction_ext_t t;
        memset(&t, 0, sizeof(t));

        if (first_send) {
            t.base.flags = SPI_TRANS_MODE_QIO; // 1-1-4 QSPI Data Stream with cmd=0x32 and addr=0x003C00
            t.base.cmd = 0x32;
            t.base.addr = 0x003C00;
            first_send = false;
        } else {
            // Subsequent chunks: suppress CMD and ADDR to prevent 4-byte header injection into GRAM
            t.base.flags = SPI_TRANS_MODE_QIO | SPI_TRANS_VARIABLE_CMD | SPI_TRANS_VARIABLE_ADDR | SPI_TRANS_VARIABLE_DUMMY;
            t.command_bits = 0;
            t.address_bits = 0;
            t.dummy_bits = 0;
        }

        t.base.tx_buffer = ptr;
        t.base.length = chunk * 8; // in bits
        spi_device_polling_transmit(spi_dev, (spi_transaction_t *)&t);
        ptr += chunk;
        total_bytes -= chunk;
    }
    CS_HIGH();
}


static spi_transaction_ext_t s_async_trans_pool[4];

bool display_draw_bitmap_async_tagged(int16_t x, int16_t y, const uint16_t *bitmap, int16_t w, int16_t h,
                                      uint32_t refresh_id, uint16_t band_idx, bool is_last_band) {
    bool is_lvgl = (refresh_id != WF_NON_LVGL_RID);
    if (!spi_dev || !bitmap || w <= 0 || h <= 0) {
        if (is_lvgl && s_in_flight_chunks == 0 && !s_tx_faulted) {
            s_lvgl_ack_pending = true;
            complete_lvgl_ack_if_idle();
        }
        return false;
    }

    /* Prevent overlapping panel commands or overwriting shared descriptor pool */
    if (s_command_pending || s_in_flight_chunks > 0 || s_tx_faulted) {
        if (!display_reap_done(0)) {
            if (is_lvgl) {
                s_lvgl_ack_pending = true;
                s_partial_abort_pending = true;
            }
            s_tx_fault_count++;
            s_last_fault_us = (uint32_t)esp_timer_get_time();
            return false;
        }
    }

    s_last_owner = is_lvgl ? DISP_OWNER_LVGL : DISP_OWNER_COMPOSITOR;

    if (x < 0) x = 0;
    if (y < 0) y = 0;
    if (x + w > LCD_W) w = LCD_W - x;
    if (y + h > LCD_H) h = LCD_H - y;
    if (w <= 0 || h <= 0) {
        if (is_lvgl) {
            s_lvgl_ack_pending = true;
            complete_lvgl_ack_if_idle();
        }
        return false;
    }

    uint32_t total_bytes = (uint32_t)w * h * 2;
    const uint32_t MAX_DMA_CHUNK = 32000;
    uint32_t needed_chunks = (total_bytes + MAX_DMA_CHUNK - 1U) / MAX_DMA_CHUNK;
    if (needed_chunks == 0 || needed_chunks > 4 || (s_in_flight_chunks + (int)needed_chunks) > 8) {
        s_tx_fault_count++;
        s_last_fault_err = (int32_t)ESP_ERR_INVALID_SIZE;
        s_last_fault_us = (uint32_t)esp_timer_get_time();
        if (is_lvgl) {
            s_partial_abort_pending = true;
            s_lvgl_ack_pending = true;
            complete_lvgl_ack_if_idle();
        }
        return false;
    }

    /* Verify enough free tag slots exist before claiming buffer or pulling CS low */
    wf_spi_tag_t *chosen_tags[4] = {NULL, NULL, NULL, NULL};
    uint8_t cursor = s_tag_cursor;
    for (uint32_t c = 0; c < needed_chunks; c++) {
        wf_spi_tag_t *found = NULL;
        for (int tries = 0; tries < 8; tries++) {
            uint8_t idx = (uint8_t)((cursor + tries) & 7U);
            bool already_picked = false;
            for (uint32_t p = 0; p < c; p++) {
                if (chosen_tags[p] == &s_async_tag_pool[idx]) {
                    already_picked = true;
                    break;
                }
            }
            if (!already_picked && !s_async_tag_pool[idx].in_use) {
                found = &s_async_tag_pool[idx];
                cursor = (uint8_t)((idx + 1U) & 7U);
                break;
            }
        }
        if (!found) {
            s_tx_fault_count++;
            s_last_fault_err = (int32_t)ESP_ERR_NO_MEM;
            s_last_fault_us = (uint32_t)esp_timer_get_time();
            if (is_lvgl) {
                s_partial_abort_pending = true;
                s_lvgl_ack_pending = true;
                complete_lvgl_ack_if_idle();
            }
            return false;
        }
        chosen_tags[c] = found;
    }
    s_tag_cursor = cursor;

    /* Record LVGL acknowledgement obligation before starting panel window / chunk queue */
    if (is_lvgl) {
        s_lvgl_ack_pending = true;
    }

    uint16_t x0 = x + LCD_COL_OFFSET;
    uint16_t x1 = x + w - 1 + LCD_COL_OFFSET;
    uint16_t y0 = y + LCD_ROW_OFFSET;
    uint16_t y1 = y + h - 1 + LCD_ROW_OFFSET;

    uint64_t t_cmd0 = esp_timer_get_time();
    s_spi_stage = 6;
    if (!write_cmd_data16_data16(0x2A, x0, x1) ||
        !write_cmd_data16_data16(0x2B, y0, y1) || !write_cmd(0x2C)) {
        if (is_lvgl) {
            s_partial_abort_pending = true;
            complete_lvgl_ack_if_idle();
        }
        return false;
    }
    s_last_spi_cmd_time_us = (uint32_t)(esp_timer_get_time() - t_cmd0);

    const uint8_t *ptr = (const uint8_t *)bitmap;
    int buf_id = display_buf_id_from_ptr(bitmap);
    if (buf_id == 0 || buf_id == 1) s_buf_states[buf_id] = DISP_BUF_QUEUED;

    int chunk_idx = 0;
    bool first_send = true;
    bool all_queued = true;
    s_spi_stage = 7;
    CS_LOW();
    s_last_dma_start_us = esp_timer_get_time();
    s_last_tx_valid = false;
    s_dma_flush_in_progress = true;

    uint64_t t_q0 = esp_timer_get_time();
    while (total_bytes > 0 && chunk_idx < (int)needed_chunks) {
        uint32_t chunk = (total_bytes > MAX_DMA_CHUNK) ? MAX_DMA_CHUNK : total_bytes;
        spi_transaction_ext_t *t = &s_async_trans_pool[chunk_idx];
        memset(t, 0, sizeof(spi_transaction_ext_t));

        if (first_send) {
            t->base.flags = SPI_TRANS_MODE_QIO;
            t->base.cmd = 0x32;
            t->base.addr = 0x003C00;
            first_send = false;
        } else {
            t->base.flags = SPI_TRANS_MODE_QIO | SPI_TRANS_VARIABLE_CMD | SPI_TRANS_VARIABLE_ADDR | SPI_TRANS_VARIABLE_DUMMY;
            t->command_bits = 0;
            t->address_bits = 0;
            t->dummy_bits = 0;
        }

        t->base.tx_buffer = ptr;
        t->base.length = chunk * 8; // in bits

        ptr += chunk;
        total_bytes -= chunk;

        wf_spi_tag_t *tag = chosen_tags[chunk_idx];
        tag->refresh_id = refresh_id;
        tag->band_idx = band_idx;
        tag->buf_id = (int8_t)buf_id;
        tag->is_last_chunk = (total_bytes == 0);
        tag->is_last_band = is_last_band;
        tag->isr_done_us = 0;
        tag->dma_dur_us = 0;
        tag->in_use = true;
        t->base.user = tag;

        s_last_cmd_opcode = (chunk_idx == 0) ? 0x32 : 0x00;
        s_last_chunk_idx = (uint8_t)chunk_idx;
        esp_err_t qerr = spi_device_queue_trans(spi_dev, (spi_transaction_t *)t, pdMS_TO_TICKS(50));
        s_last_spi_ret = (int32_t)qerr;
        if (qerr != ESP_OK) {
            s_tx_fault_count++;
            s_last_fault_err = (int32_t)qerr;
            s_last_fault_us = (uint32_t)esp_timer_get_time();
            tag->in_use = false;
            all_queued = false;
            if (is_lvgl) {
                s_partial_abort_pending = true;
            }
            if (chunk_idx > 0 || s_in_flight_chunks > 0) {
                /* Reap already-accepted chunks; if timeout occurs, ownership and
                 * s_lvgl_ack_pending remain active until late reap completes all. */
                (void)display_reap_done(50);
            }
            if (s_in_flight_chunks == 0) {
                if (buf_id == 0 || buf_id == 1) s_buf_states[buf_id] = DISP_BUF_FREE;
                s_dma_flush_in_progress = false;
                s_tx_faulted = false;
                CS_HIGH();
                complete_lvgl_ack_if_idle();
            } else {
                s_tx_faulted = true;
            }
            break;
        }
        s_in_flight_chunks++;
        s_queued_chunks_total++;
        s_last_submit_us = (uint32_t)esp_timer_get_time();
        s_last_progress_us = s_last_submit_us;
        chunk_idx++;
    }
    s_last_queue_block_time_us = (uint32_t)(esp_timer_get_time() - t_q0);
    s_spi_stage = 0;
    return all_queued;
}

void display_draw_bitmap_async(int16_t x, int16_t y, const uint16_t *bitmap, int16_t w, int16_t h) {
    (void)display_draw_bitmap_async_tagged(x, y, bitmap, w, h, 0, 0, false);
}

void display_fill_screen(uint16_t color) {
    if (color == 0x07FF) color = COLOR_CYAN_FIX;
    if (!spi_dev) return;

    int chunk_lines = 20;
    size_t chunk_bytes = LCD_W * chunk_lines * sizeof(uint16_t);
    uint16_t *buf = (uint16_t *)heap_caps_aligned_alloc(64, chunk_bytes, MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL);
    if (!buf) return;

    uint8_t msb = (uint8_t)(color >> 8);
    uint8_t lsb = (uint8_t)(color & 0xFF);
    for (int i = 0; i < LCD_W * chunk_lines; i++) {
        ((uint8_t *)buf)[i * 2]     = msb;
        ((uint8_t *)buf)[i * 2 + 1] = lsb;
    }

    for (int y = 0; y < LCD_H; y += chunk_lines) {
        int h = (y + chunk_lines > LCD_H) ? (LCD_H - y) : chunk_lines;
        display_draw_bitmap(0, y, buf, LCD_W, h);
    }

    free(buf);
}

esp_err_t display_co5300_init(void) {
    ESP_LOGI(TAG, "Initializing CO5300 80MHz QSPI Display (Full Frame Direct DMA)...");

    // 1. OLED Power Enable (GPIO 8)
    gpio_config_t pwr_cfg = {
        .pin_bit_mask = (1ULL << LCD_EN_PIN) | (1ULL << LCD_CS_PIN),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    gpio_config(&pwr_cfg);
    gpio_set_level(LCD_EN_PIN, 1);
    gpio_set_drive_capability(LCD_EN_PIN, GPIO_DRIVE_CAP_3);
    CS_HIGH();
    vTaskDelay(pdMS_TO_TICKS(30));

    // 2. SPI Bus Configuration with explicit Quad SPI pin binding
    spi_bus_config_t buscfg;
    memset(&buscfg, 0, sizeof(buscfg));
    buscfg.sclk_io_num = LCD_SCLK_PIN;
    buscfg.data0_io_num = LCD_SDIO0_PIN;
    buscfg.data1_io_num = LCD_SDIO1_PIN;
    buscfg.data2_io_num = LCD_SDIO2_PIN;
    buscfg.data3_io_num = LCD_SDIO3_PIN;
    buscfg.quadwp_io_num = LCD_SDIO2_PIN;
    buscfg.quadhd_io_num = LCD_SDIO3_PIN;
    buscfg.data4_io_num = -1;
    buscfg.data5_io_num = -1;
    buscfg.data6_io_num = -1;
    buscfg.data7_io_num = -1;
    buscfg.max_transfer_sz = LCD_W * LCD_H * sizeof(uint16_t) + 64;
    buscfg.flags = SPICOMMON_BUSFLAG_MASTER | SPICOMMON_BUSFLAG_GPIO_PINS | SPICOMMON_BUSFLAG_QUAD;

    esp_err_t ret = spi_bus_initialize(SPI2_HOST, &buscfg, SPI_DMA_CH_AUTO);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "spi_bus_initialize failed: %s", esp_err_to_name(ret));
        return ret;
    }

    // 3. SPI Device Configuration (80MHz QSPI Half-Duplex)
    spi_device_interface_config_t devcfg = {
        .command_bits = 8,
        .address_bits = 24,
        .dummy_bits = 0,
        .mode = 0,
        .clock_speed_hz = 80 * 1000 * 1000, // 80MHz
        .spics_io_num = -1, // Manual CS control for lowest latency
        .flags = SPI_DEVICE_HALFDUPLEX,
        .queue_size = 8,
        .post_cb = spi_post_transfer_cb,
    };

    ret = spi_bus_add_device(SPI2_HOST, &devcfg, &spi_dev);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "spi_bus_add_device failed: %s", esp_err_to_name(ret));
        return ret;
    }

    // 4. Panel Init Sequence
    if (!write_cmd(0x01)) return ESP_FAIL; // Software Reset
    vTaskDelay(pdMS_TO_TICKS(120));

    if (!write_cmd(0x11)) return ESP_FAIL; // Sleep Out
    vTaskDelay(pdMS_TO_TICKS(120));

    if (!write_cmd_data8(0xFE, 0x00)) return ESP_FAIL;
    if (!write_cmd_data8(0xC4, 0x80)) return ESP_FAIL; // Enable Quad SPI mode
    if (!write_cmd_data8(0x3A, 0x55)) return ESP_FAIL; // 16-bit RGB565 format
    if (!write_cmd_data8(0x53, 0x20)) return ESP_FAIL; // Write CTRL Display1
    if (!write_cmd_data8(0x63, 0xFF)) return ESP_FAIL; // HBM Brightness (Max)
    if (!write_cmd(0x29)) return ESP_FAIL;             // Display ON
    vTaskDelay(pdMS_TO_TICKS(20));
    if (!write_cmd_data8(0x51, 0xFF)) return ESP_FAIL; // Normal Mode Brightness 100%
    if (!write_cmd_data8(0x58, 0x00)) return ESP_FAIL; // Contrast Off (Normal)
    vTaskDelay(pdMS_TO_TICKS(20));

    // 5. Enable Hardware Tearing Effect (TE) Line (Command 0x35: Mode 0 = V-Blank only)
    if (!write_cmd_data8(0x35, 0x00)) return ESP_FAIL;

    // 6. Configure Hardware TE Pin (GPIO 21) as Rising Edge Interrupt
    s_te_sem = xSemaphoreCreateBinary();
    s_dma_flush_sem = xSemaphoreCreateBinary();
    if (!s_te_sem || !s_dma_flush_sem) return ESP_ERR_NO_MEM;
    gpio_config_t te_cfg = {
        .pin_bit_mask = (1ULL << LCD_TE_PIN),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_POSEDGE,
    };
    gpio_config(&te_cfg);

    esp_err_t isr_ret = gpio_install_isr_service(0);
    if (isr_ret != ESP_OK && isr_ret != ESP_ERR_INVALID_STATE) {
        ESP_LOGW(TAG, "gpio_install_isr_service: %s", esp_err_to_name(isr_ret));
    }
    gpio_isr_handler_add(LCD_TE_PIN, te_gpio_isr_handler, NULL);

    // Clear entire screen to black
    display_fill_screen(0x0000);

    bool te_ok = display_wait_te(50);
    ESP_LOGI(TAG, "Hardware TE Pin Probing (GPIO %d): %s", LCD_TE_PIN, te_ok ? "PULSE DETECTED (60Hz VSYNC ACTIVE)" : "NO PULSE DETECTED (FALLBACK FREE-RUN)");

    ESP_LOGI(TAG, "CO5300 AMOLED Panel Initialized @ 80MHz successfully (Direct Polling QSPI with DMA Chunking)! ");
    return ESP_OK;
}
