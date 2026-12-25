#ifndef UI_MUSIC_H
#define UI_MUSIC_H

#include "lvgl.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

void ui_music_build_widget(lv_obj_t *tile_widgets);
void ui_music_build_app(lv_obj_t *scr);
void ui_music_build_library(lv_obj_t *scr);
void ui_music_build_search_kb(lv_obj_t *scr);
void ui_music_refresh_all(void);

// Thread-safe BLE ingestion (runs in NimBLE task; never calls LVGL directly)
void ui_music_on_art_line(const char *line);
void ui_music_on_media_page(uint32_t gen, bool has_prev, bool has_more, uint8_t count);
void ui_music_on_media_list(uint8_t total, uint8_t idx, const char *video_id, const char *title, const char *artist);
void ui_music_on_media_list_ex(uint32_t gen, uint8_t total, uint8_t idx, const char *video_id, const char *title, const char *artist);
void ui_music_on_playlist_list(uint8_t total, uint8_t idx, const char *playlist_id, const char *title, const char *track_count);

#ifdef __cplusplus
}
#endif

#endif // UI_MUSIC_H
