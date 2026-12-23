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
    SCREEN_ID_MONITOR = 2,
    _SCREEN_ID_LAST = 2
};

typedef struct _objects_t {
    lv_obj_t *booting;
    lv_obj_t *monitor;
    lv_obj_t *obj0;
    lv_obj_t *boot_status_text;
    lv_obj_t *status_detail;
    lv_obj_t *pc_name;
    lv_obj_t *room_temp;
    lv_obj_t *room_humidity;
    lv_obj_t *dial_1;
    lv_obj_t *dial_arc_1;
    lv_obj_t *dial_temp_1;
    lv_obj_t *dial_percent_1;
    lv_obj_t *dial_name_1;
    lv_obj_t *dial_2;
    lv_obj_t *dial_arc_2;
    lv_obj_t *dial_temp_2;
    lv_obj_t *dial_percent_2;
    lv_obj_t *dial_name_2;
    lv_obj_t *drive_1;
    lv_obj_t *space_bar_1;
    lv_obj_t *space_free_1;
    lv_obj_t *drive_icon_1;
    lv_obj_t *drive_name_1;
    lv_obj_t *drive_2;
    lv_obj_t *space_bar_2;
    lv_obj_t *space_free_2;
    lv_obj_t *drive_icon_2;
    lv_obj_t *drive_name_2;
    lv_obj_t *drive_3;
    lv_obj_t *space_bar_3;
    lv_obj_t *space_free_3;
    lv_obj_t *drive_icon_3;
    lv_obj_t *drive_name_3;
    lv_obj_t *drive_4;
    lv_obj_t *space_bar_4;
    lv_obj_t *space_free_4;
    lv_obj_t *drive_icon_4;
    lv_obj_t *drive_name_4;
    lv_obj_t *connection_warning;
} objects_t;

extern objects_t objects;

void create_screen_booting();
void tick_screen_booting();

void create_screen_monitor();
void tick_screen_monitor();

void tick_screen_by_id(enum ScreensEnum screenId);
void tick_screen(int screen_index);

void create_screens();

// Color themes

enum Themes {
    THEME_ID_DEFAULT,
};
enum Colors {
    COLOR_ID_SCREEN_BG,
    COLOR_ID_BOOT_COLOUR,
    COLOR_ID_DIAL_BG,
};
void change_color_theme(uint32_t themeIndex);
extern uint32_t theme_colors[1][3];
extern uint32_t active_theme_index;

#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_SCREENS_H*/