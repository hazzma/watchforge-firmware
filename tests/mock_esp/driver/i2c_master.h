#ifndef MOCK_I2C_MASTER_H
#define MOCK_I2C_MASTER_H
#include <stddef.h>
#include <stdint.h>
#include "esp_err.h"
#define I2C_ADDR_BIT_LEN_7 0
typedef struct mock_i2c_bus { int id; } *i2c_master_bus_handle_t;
typedef struct mock_i2c_dev { uint8_t addr; } *i2c_master_dev_handle_t;
typedef struct {
    int dev_addr_length;
    uint16_t device_address;
    uint32_t scl_speed_hz;
} i2c_device_config_t;
esp_err_t i2c_master_probe(i2c_master_bus_handle_t bus, uint16_t addr, int timeout_ms);
esp_err_t i2c_master_bus_add_device(i2c_master_bus_handle_t bus, const i2c_device_config_t *cfg, i2c_master_dev_handle_t *out);
esp_err_t i2c_master_transmit(i2c_master_dev_handle_t dev, const uint8_t *buf, size_t len, int timeout_ms);
esp_err_t i2c_master_receive(i2c_master_dev_handle_t dev, uint8_t *buf, size_t len, int timeout_ms);
#endif
