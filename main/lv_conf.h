#ifndef LV_CONF_H
#define LV_CONF_H

#include <stdint.h>
#include <stdlib.h>
#include "esp_attr.h"
#include "esp_heap_caps.h"

#define LV_ATTRIBUTE_FAST_MEM IRAM_ATTR
#define LV_COLOR_DEPTH 16
#define LV_COLOR_16_SWAP 1

/* Route LVGL object/style/anim heap to Internal SRAM for zero PSRAM cache misses */
#define LV_MEM_CUSTOM 0
#define LV_MEM_SIZE (32U * 1024U)
#if LV_MEM_CUSTOM
    #define LV_MEM_CUSTOM_INCLUDE "esp_heap_caps.h"
    #define LV_MEM_CUSTOM_ALLOC(size)        heap_caps_malloc_prefer(size, 2, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT)
    #define LV_MEM_CUSTOM_FREE(ptr)          free(ptr)
    #define LV_MEM_CUSTOM_REALLOC(ptr, size) heap_caps_realloc_prefer(ptr, size, 2, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT)
#endif

#define LV_DISP_DEF_REFR_PERIOD 5
#define LV_INDEV_DEF_READ_PERIOD 5
#define LV_IMG_CACHE_DEF_SIZE 16

#define LV_USE_LOG 0
#define LV_LOG_LEVEL LV_LOG_LEVEL_WARN

#define LV_USE_PERF_MONITOR 0
#define LV_USE_PERF_MONITOR_POS LV_ALIGN_BOTTOM_RIGHT
#define LV_USE_MEM_MONITOR 0
#define LV_USE_MEM_MONITOR_POS LV_ALIGN_BOTTOM_LEFT

/* Montserrat Fonts */
#define LV_FONT_MONTSERRAT_8 1
#define LV_FONT_MONTSERRAT_10 1
#define LV_FONT_MONTSERRAT_12 1
#define LV_FONT_MONTSERRAT_14 1
#define LV_FONT_MONTSERRAT_16 1
#define LV_FONT_MONTSERRAT_18 1
#define LV_FONT_MONTSERRAT_20 1
#define LV_FONT_MONTSERRAT_22 1
#define LV_FONT_MONTSERRAT_24 1
#define LV_FONT_MONTSERRAT_26 1
#define LV_FONT_MONTSERRAT_28 1
#define LV_FONT_MONTSERRAT_30 1
#define LV_FONT_MONTSERRAT_32 1
#define LV_FONT_MONTSERRAT_34 1
#define LV_FONT_MONTSERRAT_36 1
#define LV_FONT_MONTSERRAT_38 1
#define LV_FONT_MONTSERRAT_40 1
#define LV_FONT_MONTSERRAT_42 1
#define LV_FONT_MONTSERRAT_44 1
#define LV_FONT_MONTSERRAT_46 1
#define LV_FONT_MONTSERRAT_48 1

/* Widgets */
#define LV_USE_LABEL 1
#define LV_USE_IMG 1
#define LV_USE_BTN 1
#define LV_USE_BTNMATRIX 1
#define LV_USE_TILEVIEW 1
#define LV_USE_ARC 1
#define LV_USE_BAR 1
#define LV_USE_SLIDER 1
#define LV_USE_SWITCH 1
#define LV_USE_CHECKBOX 1
#define LV_USE_DROPDOWN 1
#define LV_USE_ROLLER 1

#endif // LV_CONF_H

#define LV_USE_SNAPSHOT 1
