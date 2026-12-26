#ifndef TOUCH_CST9217_H
#define TOUCH_CST9217_H

#include <stdint.h>
#include <stdbool.h>
#include "esp_err.h"
#include "driver/i2c_master.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"

#define I2C_MASTER_SDA_IO 48
#define I2C_MASTER_SCL_IO 47
#define I2C_MASTER_FREQ_HZ 100000

#define CST9217_I2C_ADDR 0x5A

extern i2c_master_bus_handle_t i2c_bus_handle;
extern SemaphoreHandle_t i2c_bus_mutex;

void touch_cst9217_hw_reset(void);
esp_err_t touch_cst9217_init(void);
bool touch_read(uint16_t *x, uint16_t *y);
bool touch_read_ts(uint16_t *x, uint16_t *y, uint32_t *sample_ts_us);
bool touch_cst9217_poll_once(uint16_t *x, uint16_t *y);
void touch_cst9217_sleep(void);
void touch_cst9217_sleep_ex(bool keep_wake_irq);
void touch_cst9217_wake_rst_begin(void);
void touch_cst9217_wake_rst_finish(void);
void touch_cst9217_resume_task(void);

#endif // TOUCH_CST9217_H
