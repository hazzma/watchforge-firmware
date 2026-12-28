#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "driver/i2c_master.h"
#include "esp_err.h"
#include "esp_timer.h"
#include "freertos/semphr.h"
#include "max17048.h"

static struct mock_i2c_bus g_bus;
static struct mock_i2c_dev g_dev;
i2c_master_bus_handle_t i2c_bus_handle = &g_bus;
SemaphoreHandle_t i2c_bus_mutex = NULL;

static int64_t g_now_us = 100000;
int64_t esp_timer_get_time(void) { g_now_us += 1000; return g_now_us; }

static uint8_t g_last_reg = 0;
static uint16_t g_regs[256];
static esp_err_t g_rx_err[256];
static int g_cfg_writes = 0;
static int g_rx_calls = 0;
static int g_fail_vcell_count = 0;
static int g_fail_soc_count = 0;
static esp_err_t g_tx_err = ESP_OK;

esp_err_t i2c_master_probe(i2c_master_bus_handle_t bus, uint16_t addr, int to) {
    (void)bus; (void)addr; (void)to;
    return ESP_OK;
}

esp_err_t i2c_master_bus_add_device(i2c_master_bus_handle_t bus, const i2c_device_config_t *cfg, i2c_master_dev_handle_t *out) {
    (void)bus;
    g_dev.addr = (uint8_t)cfg->device_address;
    *out = &g_dev;
    return ESP_OK;
}

esp_err_t i2c_master_transmit(i2c_master_dev_handle_t dev, const uint8_t *buf, size_t len, int to) {
    (void)dev; (void)to;
    if (g_tx_err != ESP_OK) return g_tx_err;
    if (len == 1) {
        g_last_reg = buf[0];
    } else if (len == 3 && buf[0] == 0x0C) {
        g_cfg_writes++;
        g_regs[0x0C] = (uint16_t)(((uint16_t)buf[1] << 8) | buf[2]);
    }
    return ESP_OK;
}

esp_err_t i2c_master_receive(i2c_master_dev_handle_t dev, uint8_t *buf, size_t len, int to) {
    (void)dev; (void)to;
    assert(len == 2);
    g_rx_calls++;
    if (g_last_reg == 0x02 && g_fail_vcell_count > 0) {
        g_fail_vcell_count--;
        return ESP_ERR_TIMEOUT;
    }
    if (g_last_reg == 0x04 && g_fail_soc_count > 0) {
        g_fail_soc_count--;
        return ESP_ERR_TIMEOUT;
    }
    if (g_rx_err[g_last_reg] != ESP_OK) {
        return g_rx_err[g_last_reg];
    }
    buf[0] = (uint8_t)(g_regs[g_last_reg] >> 8);
    buf[1] = (uint8_t)(g_regs[g_last_reg] & 0xFF);
    return ESP_OK;
}

BaseType_t xSemaphoreTake(SemaphoreHandle_t s, TickType_t t) { (void)s; (void)t; return pdTRUE; }
BaseType_t xSemaphoreGive(SemaphoreHandle_t s) { (void)s; return pdTRUE; }

int main(void) {
    memset(g_regs, 0, sizeof(g_regs));
    memset(g_rx_err, 0, sizeof(g_rx_err));
    g_regs[0x08] = 0x0012; // Version
    g_regs[0x0C] = 0x971C; // Default CONFIG

    assert(max17048_init() == ESP_OK);
    assert(g_cfg_writes == 1);

    /* 1. VCELL=0xBC00 (~3.760V) with SOC timeout -> MUST reject */
    g_regs[0x02] = 0xBC00;
    g_regs[0x04] = 0x4200;
    g_rx_err[0x04] = ESP_ERR_TIMEOUT;
    float v = -1.0f, s = -1.0f;
    assert(!max17048_read(&v, &s));
    assert(v == -1.0f && s == -1.0f);
    assert(!max17048_read_filtered(&v, &s));
    max17048_diag_t d;
    max17048_get_diag(&d);
    assert(d.partial_err_count > 0);
    assert(!d.last_good_valid);
    g_rx_err[0x04] = ESP_OK;

    /* 2. VCELL timeout with SOC=0x4200 (66%) -> MUST reject */
    g_rx_err[0x02] = ESP_ERR_TIMEOUT;
    assert(!max17048_read(&v, &s));
    g_rx_err[0x02] = ESP_OK;

    /* 3. Valid zero SOC (VCELL=0xB000, SOC=0x0000, both ESP_OK) -> MUST accept */
    g_regs[0x02] = 0xB000;
    g_regs[0x04] = 0x0000;
    assert(max17048_read(&v, &s));
    assert(fabsf(s - 0.0f) < 0.001f);
    assert(v > 3.0f);

    /* 4. CRATE timeout -> MUST propagate error */
    g_rx_err[0x16] = ESP_ERR_TIMEOUT;
    float cr = 123.0f;
    assert(max17048_read_crate(&cr) == ESP_ERR_TIMEOUT);
    g_rx_err[0x16] = ESP_OK;

    /* 5. CONFIG read failure -> MUST NOT write 0x0C */
    int before_cfg = g_cfg_writes;
    g_rx_err[0x0C] = ESP_ERR_TIMEOUT;
    assert(max17048_set_alert_threshold(15) == ESP_ERR_TIMEOUT);
    assert(max17048_clear_alert() == ESP_ERR_TIMEOUT);
    assert(g_cfg_writes == before_cfg);
    g_rx_err[0x0C] = ESP_OK;

    /* 6. Partial filtered batch: 3/5 failures (only 2 valid) -> MUST reject */
    g_regs[0x02] = 0xBC00;
    g_regs[0x04] = 0x3200; // 50%
    g_fail_soc_count = 3;
    assert(!max17048_read_filtered(&v, &s));

    /* 7. Late recovery: 2/5 failures (3 valid) -> MUST accept sorted median */
    g_fail_vcell_count = 2;
    assert(max17048_read_filtered(&v, &s));
    assert(fabsf(s - 50.0f) < 0.01f);
    assert(fabsf(v - 3.760f) < 0.01f);

    printf("PASS: M3.7.3 max17048 fault-injection suite (partial VCELL/SOC, valid 0%%, CRATE, CONFIG guard, filter min-valid, recovery)\n");
    return 0;
}
