#ifndef DISPLAY_CO5300_H
#define DISPLAY_CO5300_H

#include <stdint.h>
#include <stdbool.h>
#include "esp_err.h"

#define LCD_W 410
#define LCD_H 502

#define LCD_CS_PIN    10
#define LCD_SCLK_PIN  12
#define LCD_SDIO0_PIN 11
#define LCD_SDIO1_PIN 13
#define LCD_SDIO2_PIN 14
#define LCD_SDIO3_PIN 9
#define LCD_RST_PIN   3
#define LCD_EN_PIN    8
#define LCD_TE_PIN    21

#define LCD_COL_OFFSET 22
#define LCD_ROW_OFFSET 0

#define COLOR_CYAN_FIX 0x07FE
#define SMART_TE_WINDOW_US 6000
#define WF_NON_LVGL_RID 0xFFFFFFFFU

esp_err_t display_co5300_init(void);
void display_draw_bitmap(int16_t x, int16_t y, const uint16_t *bitmap, int16_t w, int16_t h);
void display_draw_bitmap_async(int16_t x, int16_t y, const uint16_t *bitmap, int16_t w, int16_t h);
bool display_draw_bitmap_async_tagged(int16_t x, int16_t y, const uint16_t *bitmap, int16_t w, int16_t h,
                                      uint32_t refresh_id, uint16_t band_idx, bool is_last_band);
typedef void (*display_tx_result_cb_t)(uint32_t refresh_id, uint16_t band_idx, bool is_last_chunk, bool is_last_band,
                                         bool ok, bool is_timeout, uint32_t done_us, uint32_t dma_dur_us);
typedef void (*display_flush_ready_cb_t)(void);
typedef enum {
    DISP_BUF_FREE = 0,
    DISP_BUF_FILLING,
    DISP_BUF_QUEUED
} disp_buf_state_t;

typedef enum {
    DISP_OWNER_NONE = 0,
    DISP_OWNER_LVGL = 1,
    DISP_OWNER_COMPOSITOR = 2
} disp_tx_owner_t;

typedef struct {
    disp_tx_owner_t last_owner;
    uint32_t queued_chunks;
    uint32_t returned_chunks;
    int      in_flight_chunks;
    bool     command_pending;
    bool     lvgl_ack_pending;
    bool     tx_faulted;
    bool     partial_abort_pending;
    uint32_t fault_count;
    int32_t  last_err;
    uint32_t last_fault_us;
    uint32_t last_progress_us;
    uint32_t last_submit_us;
    uint32_t last_done_us;
    uint8_t  cs_level;
    uint32_t ack_callbacks;
} display_tx_postmortem_t;

void display_set_tx_result_cb(display_tx_result_cb_t cb);
void display_set_flush_ready_cb(display_flush_ready_cb_t cb);
void display_set_lvgl_ownership_enabled(bool enabled);
void display_get_tx_postmortem(display_tx_postmortem_t *out);
uint8_t display_get_spi_stage(void);
void display_get_spi_debug(uint8_t *out_opcode, uint8_t *out_chunk, int32_t *out_ret);
bool display_consume_partial_abort(void);
bool display_has_lvgl_ack_pending(void);
void display_buf_register(int buf_id, const void *ptr);
int  display_buf_id_from_ptr(const void *ptr);
disp_buf_state_t display_buf_get_state(int buf_id);
bool display_reap_done(uint32_t timeout_ms);
bool display_wait_fresh_te(uint32_t *out_seq, uint32_t *out_ts_us, uint32_t timeout_ms);
uint32_t display_get_tx_fault_count(void);
void display_get_te_snapshot(uint32_t *seq, uint32_t *ts_us);
int  display_get_spi_freq_khz(void);
bool display_wait_flush_done(void);
bool display_is_tx_faulted(void);
bool display_get_last_tx_completion(uint32_t *out_done_us, uint32_t *out_dur_us);
bool display_get_last_final_completion(uint32_t *out_rid, uint32_t *out_done_us, uint32_t *out_dur_us);
bool display_wait_te_smart(void);
void display_fill_screen(uint16_t color);
void display_set_brightness(uint8_t level);
void display_apply_pending_brightness(void);
bool display_sleep_enter(void);
void display_sleep_exit(void);
bool display_wake_prepare(void);
bool display_wake_display_on(uint8_t target_brightness);
void display_set_brightness_immediate(uint8_t level);
bool display_is_sleeping(void);
bool display_wait_te(uint32_t timeout_ms);
void display_set_te_smart_window_us(uint32_t window_us);
uint32_t display_get_last_dma_time_us(void);
uint32_t display_get_last_te_elapsed_us(void);
uint32_t display_get_last_spi_cmd_time_us(void);
uint32_t display_get_last_queue_block_time_us(void);
uint32_t display_get_last_buf_wait_time_us(void);
bool display_sync_slice_te(int16_t y1, int16_t y2);



#endif // DISPLAY_CO5300_H
