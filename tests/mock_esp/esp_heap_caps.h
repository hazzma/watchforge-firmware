#ifndef MOCK_ESP_HEAP_CAPS_H
#define MOCK_ESP_HEAP_CAPS_H
#include <stddef.h>
#include <stdlib.h>
#define MALLOC_CAP_DMA 1
#define MALLOC_CAP_INTERNAL 2
static inline void *heap_caps_aligned_alloc(size_t align, size_t size, int caps) {
    (void)align; (void)caps; return malloc(size);
}
#endif
