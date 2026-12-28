#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "esp_err.h"
#include "esp_timer.h"
#include "freertos/semphr.h"
#include "driver/gpio.h"
#include "driver/spi_master.h"
#include "display_co5300.h"

/* Production-linked SPI fault-injection test suite for main/display_co5300.c */

static int64_t g_now_us = 1000;
static int g_cs_level = 1;
static int g_poll_cmds = 0;
static int cmd_calls, reject_cmd, delayed_cmd;
static uint8_t last_cmd;
static uint8_t window[2][4];
static int g_flush_ready_calls = 0;
static void (*g_post_cb)(spi_transaction_t *) = NULL;
static spi_transaction_t *g_queue[8];
static int g_q_head = 0, g_q_tail = 0, g_q_count = 0;
static int g_q_accept_limit = 999; /* Reject when queued call index >= limit */
static int g_q_calls = 0;
static int g_res_timeout_left = 0; /* Return ESP_ERR_TIMEOUT for N result calls */
static int g_res_permanent_timeout = 0;
static int g_fake_dev_dummy = 1;
static int g_fake_sem_dummy = 1;
static uint16_t g_buf0[410 * 80];
static uint16_t g_buf1[410 * 80];

int64_t esp_timer_get_time(void) { g_now_us += 10; return g_now_us; }
SemaphoreHandle_t xSemaphoreCreateBinary(void) { return &g_fake_sem_dummy; }
BaseType_t xSemaphoreTake(SemaphoreHandle_t s, TickType_t ticks) { (void)s; (void)ticks; return pdFALSE; }
BaseType_t xSemaphoreGive(SemaphoreHandle_t s) { (void)s; return pdTRUE; }
BaseType_t xSemaphoreGiveFromISR(SemaphoreHandle_t s, BaseType_t *w) { (void)s; if (w) *w = pdFALSE; return pdTRUE; }
esp_err_t gpio_config(const gpio_config_t *cfg) { (void)cfg; return ESP_OK; }
esp_err_t gpio_set_level(int pin, uint32_t level) { if (pin == LCD_CS_PIN) g_cs_level = (int)level; return ESP_OK; }
esp_err_t gpio_set_drive_capability(int pin, int cap) { (void)pin; (void)cap; return ESP_OK; }
esp_err_t gpio_install_isr_service(int flags) { (void)flags; return ESP_OK; }
esp_err_t gpio_isr_handler_add(int pin, void (*fn)(void *), void *arg) { (void)pin; (void)fn; (void)arg; return ESP_OK; }
esp_err_t gpio_intr_disable(int pin) { (void)pin; return ESP_OK; }
esp_err_t gpio_intr_enable(int pin) { (void)pin; return ESP_OK; }
esp_err_t spi_bus_initialize(int host, const spi_bus_config_t *cfg, int dma) { (void)host; (void)cfg; (void)dma; return ESP_OK; }
esp_err_t spi_bus_add_device(int host, const spi_device_interface_config_t *cfg, spi_device_handle_t *out) {
    (void)host; g_post_cb = cfg->post_cb; *out = (spi_device_handle_t)&g_fake_dev_dummy; return ESP_OK;
}
esp_err_t spi_device_get_actual_freq(spi_device_handle_t dev, int *freq_khz) { (void)dev; *freq_khz = 80000; return ESP_OK; }
esp_err_t spi_device_polling_transmit(spi_device_handle_t dev, spi_transaction_t *trans) {
    (void)dev; (void)trans; g_poll_cmds++; return ESP_OK;
}
esp_err_t spi_device_queue_trans(spi_device_handle_t dev, spi_transaction_t *trans, TickType_t ticks) {
    (void)dev; (void)ticks;
    if (!trans->user) {
        assert(g_q_count == 0 && g_cs_level == 0 && ticks > 0);
        assert(trans->cmd == 0x02);
        last_cmd = (uint8_t)(trans->addr >> 8);
        if (last_cmd == 0x2a || last_cmd == 0x2b) {
            assert(trans->length == 32 && (trans->flags & SPI_TRANS_USE_TXDATA));
            memcpy(window[last_cmd-0x2a], trans->tx_data, 4);
        }
        if (++cmd_calls == reject_cmd) return ESP_ERR_NO_MEM;
    } else {
        int idx = g_q_calls++;
        if (idx >= g_q_accept_limit) return ESP_ERR_NO_MEM;
    }
    assert(g_q_count < 8);
    g_queue[g_q_tail] = trans;
    g_q_tail = (g_q_tail + 1) & 7;
    g_q_count++;
    return ESP_OK;
}
esp_err_t spi_device_get_trans_result(spi_device_handle_t dev, spi_transaction_t **out, TickType_t ticks) {
    (void)dev; (void)ticks;
    if (g_q_count && !g_queue[g_q_head]->user) {
        if (delayed_cmd && cmd_calls == delayed_cmd) return ESP_ERR_TIMEOUT;
    } else {
        if (g_res_permanent_timeout) return ESP_ERR_TIMEOUT;
        if (g_res_timeout_left > 0) { g_res_timeout_left--; return ESP_ERR_TIMEOUT; }
    }
    if (g_q_count == 0) return ESP_ERR_TIMEOUT;
    spi_transaction_t *t = g_queue[g_q_head];
    g_q_head = (g_q_head + 1) & 7;
    g_q_count--;
    if (g_post_cb) g_post_cb(t);
    *out = t;
    return ESP_OK;
}

static void on_flush_ready(void) { g_flush_ready_calls++; }

static void reset_env(void) {
    g_flush_ready_calls = 0;
    g_poll_cmds = 0;
    g_q_head = g_q_tail = g_q_count = 0;
    g_q_calls = 0;
    g_q_accept_limit = 999;
    g_res_timeout_left = 0;
    g_res_permanent_timeout = 0;
    delayed_cmd = reject_cmd = 0;
    assert(display_co5300_init() == ESP_OK);
    display_buf_register(0, g_buf0);
    display_buf_register(1, g_buf1);
    display_set_flush_ready_cb(on_flush_ready);
    display_set_lvgl_ownership_enabled(true);
    g_poll_cmds = cmd_calls = 0;
}

int main(void) {
    display_tx_postmortem_t pm;

    /* 1. Normal 3-chunk LVGL flush (410x80 = 65600 B -> 3 chunks) */
    reset_env();
    assert(display_draw_bitmap_async_tagged(0, 0, g_buf0, 410, 80, 1, 0, true));
    assert(g_q_count == 3);
    assert(cmd_calls == 3 && last_cmd == 0x2c && !g_poll_cmds);
    assert(memcmp(window[0], (uint8_t[]){0,22,1,175}, 4)==0);
    assert(memcmp(window[1], (uint8_t[]){0,0,0,79}, 4)==0);
    assert(g_flush_ready_calls == 0);
    assert(display_buf_get_state(0) == DISP_BUF_QUEUED);
    assert(display_wait_flush_done());
    assert(g_flush_ready_calls == 1);
    assert(g_cs_level == 1);
    assert(display_buf_get_state(0) == DISP_BUF_FREE);
    assert(!display_has_lvgl_ack_pending());

    /* 2. Late success (timeout on first wait, succeeds on second) */
    reset_env();
    g_res_timeout_left = 1;
    assert(display_draw_bitmap_async_tagged(0, 0, g_buf0, 410, 80, 2, 0, true));
    assert(display_wait_flush_done()); /* 1st reap times out, 2nd reap drains all 3 */
    assert(g_flush_ready_calls == 1);
    assert(g_q_count == 0 && g_cs_level == 1);

    /* 3. Reject-first chunk (chunk 0 rejected immediately) */
    reset_env();
    g_q_accept_limit = 0;
    assert(!display_draw_bitmap_async_tagged(0, 0, g_buf0, 410, 80, 3, 0, true));
    assert(g_q_count == 0 && g_cs_level == 1);
    assert(display_buf_get_state(0) == DISP_BUF_FREE);
    assert(g_flush_ready_calls == 1); /* Exactly one ack so LVGL never hangs */
    assert(display_consume_partial_abort());

    /* 4. Partial immediate drain (accept 1, reject 2, reap 1 succeeds immediately) */
    reset_env();
    g_q_accept_limit = 1;
    assert(!display_draw_bitmap_async_tagged(0, 0, g_buf0, 410, 80, 4, 0, true));
    assert(g_q_count == 0 && g_cs_level == 1);
    assert(display_buf_get_state(0) == DISP_BUF_FREE);
    assert(g_flush_ready_calls == 1);
    assert(display_consume_partial_abort());

    /* 5. Partial late Case A: accept 1, reject 2, 3 timeouts (1 in submit + 2 in immediate wait),
     *    then later wait drains chunk 1 -> MUST emit EXACTLY 1 LVGL ack! */
    reset_env();
    g_q_accept_limit = 1;
    g_res_timeout_left = 3;
    assert(!display_draw_bitmap_async_tagged(0, 0, g_buf0, 410, 80, 5, 0, true));
    assert(g_flush_ready_calls == 0);
    assert(g_cs_level == 0);
    assert(display_buf_get_state(0) == DISP_BUF_QUEUED);
    assert(display_has_lvgl_ack_pending());
    assert(!display_wait_flush_done()); /* 2 more timeouts -> still 0 acks */
    assert(g_flush_ready_calls == 0);
    assert(g_cs_level == 0);
    assert(display_buf_get_state(0) == DISP_BUF_QUEUED);
    assert(display_is_tx_faulted());
    assert(display_has_lvgl_ack_pending());
    assert(!display_consume_partial_abort()); /* Must NOT signal redraw while in flight */
    /* Overlapping submit attempt while faulted must NOT emit panel cmds or overwrite ack */
    int prev_polls = g_poll_cmds;
    g_res_timeout_left = 1;
    assert(!display_draw_bitmap_async_tagged(0, 80, g_buf1, 410, 80, 6, 1, false));
    assert(g_poll_cmds == prev_polls);
    assert(g_flush_ready_calls == 0);
    /* Now chunk 1 finally returns on later wait_cb */
    assert(display_wait_flush_done());
    assert(g_q_count == 0 && g_cs_level == 1);
    assert(display_buf_get_state(0) == DISP_BUF_FREE);
    assert(!display_is_tx_faulted());
    assert(!display_has_lvgl_ack_pending());
    assert(g_flush_ready_calls == 1);
    assert(display_consume_partial_abort());
    /* 10. Next LVGL flush after Case A recovery */
    g_q_calls = 0; g_q_accept_limit = 999;
    assert(display_draw_bitmap_async_tagged(0, 0, g_buf0, 410, 80, 7, 0, true));
    assert(display_wait_flush_done());
    assert(g_flush_ready_calls == 2);

    /* 6. Partial late Case B: accept 1 & 2, reject 3, 3 timeouts, repeated waits, then late drain */
    reset_env();
    g_q_accept_limit = 2;
    g_res_timeout_left = 5;
    assert(!display_draw_bitmap_async_tagged(0, 0, g_buf0, 410, 80, 8, 0, true));
    assert(g_flush_ready_calls == 0);
    assert(!display_wait_flush_done()); /* timeouts 2 & 3 */
    assert(g_flush_ready_calls == 0);
    assert(!display_wait_flush_done()); /* timeouts 4 & 5 */
    assert(g_flush_ready_calls == 0);
    assert(display_has_lvgl_ack_pending());
    assert(display_wait_flush_done());  /* both chunks 1 & 2 drain now */
    assert(g_q_count == 0 && g_cs_level == 1);
    assert(g_flush_ready_calls == 1);
    assert(!display_has_lvgl_ack_pending());
    assert(display_consume_partial_abort());

    /* 7. Compositor success & partial late failure -> ZERO LVGL acks! */
    reset_env();
    assert(display_draw_bitmap_async_tagged(0, 0, g_buf0, 410, 80, WF_NON_LVGL_RID, 0, false));
    assert(display_wait_flush_done());
    assert(g_flush_ready_calls == 0);
    g_q_calls = 0; g_q_accept_limit = 1; g_res_timeout_left = 3;
    assert(!display_draw_bitmap_async_tagged(0, 0, g_buf0, 410, 80, WF_NON_LVGL_RID, 0, false));
    assert(!display_wait_flush_done());
    assert(display_wait_flush_done());
    assert(g_q_count == 0 && g_cs_level == 1);
    assert(g_flush_ready_calls == 0);
    display_get_tx_postmortem(&pm);
    assert(pm.last_owner == DISP_OWNER_COMPOSITOR && !pm.lvgl_ack_pending && pm.in_flight_chunks == 0);

    // Command failures never start pixel DMA or permit a second window.
    for (int fail = 1; fail <= 3; ++fail) {
        reset_env();
        reject_cmd = fail;
        assert(!display_draw_bitmap_async_tagged(0,0,g_buf0,410,80,1,0,true));
        assert(g_cs_level && !g_q_calls && g_flush_ready_calls == 1 && cmd_calls == fail);
        assert(display_consume_partial_abort());
        reset_env();
        delayed_cmd = fail;
        assert(!display_draw_bitmap_async_tagged(0,0,g_buf0,410,80,1,0,true));
        assert(!g_cs_level && !g_q_calls && !g_flush_ready_calls && g_q_count == 1);
        assert(!display_sleep_enter() && !display_is_sleeping());
        assert(!display_wake_prepare() && !display_wake_display_on(210));
        display_get_tx_postmortem(&pm);
        assert(pm.command_pending && pm.lvgl_ack_pending && cmd_calls == fail);
        delayed_cmd = 0;
        assert(display_wait_flush_done() && display_wait_flush_done());
        assert(g_cs_level && g_flush_ready_calls == 1 && display_consume_partial_abort());
    }
    reset_env();
    delayed_cmd = 2;
    assert(!display_draw_bitmap_async_tagged(0,0,g_buf0,410,80,WF_NON_LVGL_RID,0,true));
    assert(!display_draw_bitmap_async_tagged(0,0,g_buf0,410,80,1,0,true));
    assert(!g_flush_ready_calls && !g_cs_level && cmd_calls == 2);
    delayed_cmd = 0;
    assert(display_wait_flush_done() && g_flush_ready_calls == 1);
    assert(display_consume_partial_abort());
    reset_env();
    assert(display_sleep_enter() && display_is_sleeping() && last_cmd == 0x10);
    reject_cmd = cmd_calls + 1;
    assert(!display_wake_prepare() && display_is_sleeping() && last_cmd == 0x11);
    assert(display_wake_prepare() && !display_is_sleeping() && last_cmd == 0x35);
    assert(display_wake_display_on(24) && last_cmd == 0x51);
    assert(!g_flush_ready_calls && g_cs_level);
    reset_env();
    delayed_cmd = 3;
    assert(!display_sleep_enter() && !g_cs_level && display_is_sleeping());
    assert(!display_sleep_enter());
    assert(!display_wake_prepare() && cmd_calls == 3 && last_cmd == 0x10);
    delayed_cmd = 0;
    assert(display_wake_prepare() && display_wake_display_on(24));
    assert(g_cs_level && !display_is_sleeping());
    puts("PASS: bounded commands, late results, sleep/wake interlocks and window bytes");

    /* 8. Permanent timeout -> 0 early releases, ownership preserved (must run last) */
    reset_env();
    g_res_permanent_timeout = 1;
    assert(display_draw_bitmap_async_tagged(0, 0, g_buf0, 410, 80, 9, 0, true));
    assert(!display_wait_flush_done());
    assert(!display_wait_flush_done());
    assert(g_flush_ready_calls == 0);
    assert(g_cs_level == 0);
    assert(display_buf_get_state(0) == DISP_BUF_QUEUED);
    display_get_tx_postmortem(&pm);
    assert(pm.in_flight_chunks == 3 && pm.lvgl_ack_pending && pm.tx_faulted && pm.last_owner == DISP_OWNER_LVGL);

    puts("PASS: M3.7.2 display_co5300 fault-injection suite (normal, late, reject-first, partial immediate/late A+B, permanent timeout, compositor, recovery)");
    return 0;
}
