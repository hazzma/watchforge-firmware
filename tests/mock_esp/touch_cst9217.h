#ifndef MOCK_TOUCH_CST9217_H
#define MOCK_TOUCH_CST9217_H
#include "driver/i2c_master.h"
#include "freertos/semphr.h"
extern i2c_master_bus_handle_t i2c_bus_handle;
extern SemaphoreHandle_t i2c_bus_mutex;
#endif
