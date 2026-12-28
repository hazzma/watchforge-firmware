#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "driver/i2c_master.h"
#include "esp_err.h"
#include "freertos/semphr.h"
#include "lsm6dso.h"

static struct mock_i2c_bus g_bus;
static struct mock_i2c_dev g_dev;
i2c_master_bus_handle_t i2c_bus_handle = &g_bus;
SemaphoreHandle_t i2c_bus_mutex = NULL;
static struct { int dummy; } g_mux;

static bool g_probe_6a = false;
static bool g_probe_6b = false;
static uint8_t g_regs[256];
static esp_err_t g_rx_err[256];
static int g_cfg_writes = 0;
static int g_latched_src_reads = 0;
static uint8_t g_last_reg = 0;
static bool g_mux_timeout = false;

esp_err_t i2c_master_probe(i2c_master_bus_handle_t bus, uint16_t addr, int to) {
    (void)bus; (void)to;
    if (addr == 0x6A && g_probe_6a) return ESP_OK;
    if (addr == 0x6B && g_probe_6b) return ESP_OK;
    return ESP_ERR_NOT_FOUND;
}

esp_err_t i2c_master_bus_add_device(i2c_master_bus_handle_t bus, const i2c_device_config_t *cfg, i2c_master_dev_handle_t *out) {
    (void)bus;
    g_dev.addr = (uint8_t)cfg->device_address;
    *out = &g_dev;
    return ESP_OK;
}

esp_err_t i2c_master_transmit(i2c_master_dev_handle_t dev, const uint8_t *buf, size_t len, int to) {
    (void)dev; (void)to;
    if (len == 1) {
        g_last_reg = buf[0];
    } else if (len == 2) {
        g_regs[buf[0]] = buf[1];
        if (buf[0] != 0x01) g_cfg_writes++;
    }
    return ESP_OK;
}

esp_err_t i2c_master_receive(i2c_master_dev_handle_t dev, uint8_t *buf, size_t len, int to) {
    (void)dev; (void)to;
    if (g_last_reg == 0x1A || g_last_reg == 0x1B) g_latched_src_reads++;
    if (g_rx_err[g_last_reg] != ESP_OK) return g_rx_err[g_last_reg];
    for (size_t i = 0; i < len; i++) {
        buf[i] = g_regs[(uint8_t)(g_last_reg + i)];
    }
    return ESP_OK;
}

BaseType_t xSemaphoreTake(SemaphoreHandle_t s, TickType_t t) { (void)s; (void)t; return g_mux_timeout ? pdFALSE : pdTRUE; }
BaseType_t xSemaphoreGive(SemaphoreHandle_t s) { (void)s; return pdTRUE; }

int main(void) {
    memset(g_regs, 0, sizeof(g_regs));
    memset(g_rx_err, 0, sizeof(g_rx_err));
    lsm6dso_diag_t d;

    /* 1. Absent device -> no config writes, detected=false */
    g_probe_6a = g_probe_6b = false;
    g_cfg_writes = 0;
    assert(lsm6dso_init() == ESP_ERR_NOT_FOUND);
    lsm6dso_get_diag(&d);
    assert(d.status == LSM6DSO_ST_ABSENT);
    assert(!lsm6dso_is_detected() && !lsm6dso_is_healthy());
    assert(g_cfg_writes == 0);
    lsm6dso_data_t imu;
    assert(!lsm6dso_read(&imu));
    assert(!lsm6dso_set_gyro_enabled(false));

    /* 2. WHO_AM_I mismatch -> refuse config writes */
    g_probe_6a = true;
    g_regs[0x0F] = 0x55;
    g_cfg_writes = 0;
    assert(lsm6dso_init() == ESP_ERR_INVALID_RESPONSE);
    lsm6dso_get_diag(&d);
    assert(d.status == LSM6DSO_ST_ID_MISMATCH);
    assert(!lsm6dso_is_detected());
    assert(g_cfg_writes == 0);

    /* 3. Mutex timeout during WHO_AM_I read */
    i2c_bus_mutex = &g_mux;
    g_mux_timeout = true;
    assert(lsm6dso_init() == ESP_ERR_TIMEOUT);
    lsm6dso_get_diag(&d);
    assert(d.status == LSM6DSO_ST_MUTEX_TIMEOUT);
    g_mux_timeout = false;

    /* 4. Valid chip @0x6B */
    g_probe_6a = false;
    g_probe_6b = true;
    g_regs[0x0F] = 0x6C;
    assert(lsm6dso_init() == ESP_OK);
    lsm6dso_get_diag(&d);
    assert(d.status == LSM6DSO_ST_OK && d.addr == 0x6B && d.gyro_off_verified);
    assert(lsm6dso_is_healthy());

    /* 5. Non-destructive get_rtw_regs() MUST NOT touch 0x1A/0x1B */
    lsm6dso_rtw_regs_t r;
    g_latched_src_reads = 0;
    assert(lsm6dso_get_rtw_regs(&r));
    assert(!r.has_latched_src && g_latched_src_reads == 0);

    /* 6. Failing reads in get_info & get_rtw_regs MUST return false */
    uint8_t w = 0, c1 = 0, c2 = 0;
    g_rx_err[0x11] = ESP_ERR_TIMEOUT;
    assert(!lsm6dso_get_info(&w, &c1, &c2));
    assert(!lsm6dso_set_gyro_enabled(false));
    lsm6dso_get_diag(&d);
    assert(!d.gyro_off_verified);
    g_rx_err[0x11] = ESP_OK;

    g_rx_err[0x5E] = ESP_ERR_TIMEOUT;
    assert(!lsm6dso_get_rtw_regs(&r));
    g_rx_err[0x5E] = ESP_OK;

    /* 7. Recovery */
    assert(lsm6dso_set_gyro_enabled(false));
    lsm6dso_get_diag(&d);
    assert(d.gyro_off_verified && d.last_off_ctrl2_g == 0x00);

    printf("PASS: M3.7.3 lsm6dso fault-injection suite (absent, id_mismatch, mutex_timeout, 0x6B ok, non-destructive regs, read fails, gyro-off verify)\n");
    return 0;
}
