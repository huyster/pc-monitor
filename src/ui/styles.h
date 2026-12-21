#ifndef EEZ_LVGL_UI_STYLES_H
#define EEZ_LVGL_UI_STYLES_H

#include <lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif

// Style: dial_arc
lv_style_t *get_style_dial_arc_KNOB_DEFAULT();
lv_style_t *get_style_dial_arc_MAIN_DEFAULT();
lv_style_t *get_style_dial_arc_INDICATOR_DEFAULT();
void add_style_dial_arc(lv_obj_t *obj);
void remove_style_dial_arc(lv_obj_t *obj);

// Style: dial_name
lv_style_t *get_style_dial_name_MAIN_DEFAULT();
void add_style_dial_name(lv_obj_t *obj);
void remove_style_dial_name(lv_obj_t *obj);

// Style: dial_percent
lv_style_t *get_style_dial_percent_MAIN_DEFAULT();
void add_style_dial_percent(lv_obj_t *obj);
void remove_style_dial_percent(lv_obj_t *obj);

// Style: dial_temp
lv_style_t *get_style_dial_temp_MAIN_DEFAULT();
void add_style_dial_temp(lv_obj_t *obj);
void remove_style_dial_temp(lv_obj_t *obj);

// Style: space_bar
lv_style_t *get_style_space_bar_MAIN_DEFAULT();
lv_style_t *get_style_space_bar_INDICATOR_DEFAULT();
void add_style_space_bar(lv_obj_t *obj);
void remove_style_space_bar(lv_obj_t *obj);

// Style: space_free
lv_style_t *get_style_space_free_MAIN_DEFAULT();
void add_style_space_free(lv_obj_t *obj);
void remove_style_space_free(lv_obj_t *obj);

// Style: drive_name
lv_style_t *get_style_drive_name_MAIN_DEFAULT();
void add_style_drive_name(lv_obj_t *obj);
void remove_style_drive_name(lv_obj_t *obj);

// Style: drive_icon
lv_style_t *get_style_drive_icon_MAIN_DEFAULT();
void add_style_drive_icon(lv_obj_t *obj);
void remove_style_drive_icon(lv_obj_t *obj);

#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_STYLES_H*/