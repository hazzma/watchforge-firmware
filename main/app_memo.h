#ifndef APP_MEMO_H
#define APP_MEMO_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

#define DM_MEMO_MAX 3

uint8_t app_memo_count(void);
bool app_memo_get(uint8_t idx, char *title, size_t tlen, uint16_t *dur_sec);

void app_memo_rec_start(void);
uint16_t app_memo_rec_elapsed_sec(void);
void app_memo_rec_stop(void);
bool app_memo_is_recording(void);

void app_memo_select(uint8_t idx);
uint8_t app_memo_get_selected(void);
void app_memo_delete(uint8_t idx);
void app_memo_clear_all(void);

#ifdef __cplusplus
}
#endif

#endif // APP_MEMO_H
