#ifndef EEZ_LVGL_UI_SCREENS_H
#define EEZ_LVGL_UI_SCREENS_H

#include <lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif

// Screens

enum ScreensEnum {
    _SCREEN_ID_FIRST = 1,
    SCREEN_ID_BOOTING = 1,
    SCREEN_ID_MAIN = 2,
    _SCREEN_ID_LAST = 2
};

typedef struct _objects_t {
    lv_obj_t *booting;
    lv_obj_t *main;
    lv_obj_t *obj0;
    lv_obj_t *boot_status_text;
    lv_obj_t *status_detail;
} objects_t;

extern objects_t objects;

void create_screen_booting();
void tick_screen_booting();

void create_screen_main();
void tick_screen_main();

void tick_screen_by_id(enum ScreensEnum screenId);
void tick_screen(int screen_index);

void create_screens();

// Color themes

enum Themes {
    THEME_ID_DEFAULT,
};
enum Colors {
    COLOR_ID_SCREEN_BG,
    COLOR_ID_WIFI_CONNECTING,
    COLOR_ID_NTP_UPDATING,
    COLOR_ID_BLACK,
};
void change_color_theme(uint32_t themeIndex);
extern uint32_t theme_colors[1][4];
extern uint32_t active_theme_index;

#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_SCREENS_H*/