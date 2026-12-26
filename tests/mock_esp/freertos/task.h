#ifndef MOCK_TASK_H
#define MOCK_TASK_H
#include "freertos/FreeRTOS.h"
static inline void vTaskDelay(TickType_t t) { (void)t; }
#endif
