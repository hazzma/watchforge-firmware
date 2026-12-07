#include "app_memo.h"
#include "esp_timer.h"
#include <stdio.h>
#include <string.h>

typedef struct {
    char title[24];
    uint16_t dur_sec;
    bool valid;
} memo_entry_t;

static memo_entry_t s_memos[DM_MEMO_MAX];
static uint8_t s_memo_cnt = 0;
static uint8_t s_selected = 0;
static uint32_t s_next_num = 1;
static bool s_recording = false;
static int64_t s_rec_start_us = 0;

uint8_t app_memo_count(void) {
    return s_memo_cnt;
}

bool app_memo_get(uint8_t idx, char *title, size_t tlen, uint16_t *dur_sec) {
    if (idx >= s_memo_cnt || !s_memos[idx].valid) {
        if (title && tlen > 0) snprintf(title, tlen, "--");
        if (dur_sec) *dur_sec = 0;
        return false;
    }
    if (title && tlen > 0) snprintf(title, tlen, "%s", s_memos[idx].title);
    if (dur_sec) *dur_sec = s_memos[idx].dur_sec;
    return true;
}

void app_memo_rec_start(void) {
    s_recording = true;
    s_rec_start_us = esp_timer_get_time();
}

uint16_t app_memo_rec_elapsed_sec(void) {
    if (!s_recording) return 0;
    int64_t diff = esp_timer_get_time() - s_rec_start_us;
    if (diff < 0) return 0;
    return (uint16_t)(diff / 1000000LL);
}

void app_memo_rec_stop(void) {
    if (!s_recording) return;
    uint16_t dur = app_memo_rec_elapsed_sec();
    if (dur == 0) dur = 1;
    s_recording = false;

    if (s_memo_cnt < DM_MEMO_MAX) {
        s_memo_cnt++;
    }
    for (int i = (int)s_memo_cnt - 1; i > 0; i--) {
        s_memos[i] = s_memos[i - 1];
    }
    snprintf(s_memos[0].title, sizeof(s_memos[0].title), "Memo #%lu", (unsigned long)s_next_num++);
    s_memos[0].dur_sec = dur;
    s_memos[0].valid = true;
    s_selected = 0;
}

bool app_memo_is_recording(void) {
    return s_recording;
}

void app_memo_select(uint8_t idx) {
    if (idx < s_memo_cnt) s_selected = idx;
}

uint8_t app_memo_get_selected(void) {
    return s_selected;
}

void app_memo_delete(uint8_t idx) {
    if (idx >= s_memo_cnt) return;
    for (uint8_t i = idx; i + 1 < s_memo_cnt; i++) {
        s_memos[i] = s_memos[i + 1];
    }
    s_memo_cnt--;
    s_memos[s_memo_cnt].valid = false;
    if (s_selected >= s_memo_cnt && s_memo_cnt > 0) s_selected = s_memo_cnt - 1;
    else if (s_memo_cnt == 0) s_selected = 0;
}

void app_memo_clear_all(void) {
    memset(s_memos, 0, sizeof(s_memos));
    s_memo_cnt = 0;
    s_selected = 0;
}
