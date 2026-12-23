#include <string.h>

#include "screens.h"
#include "images.h"
#include "fonts.h"
#include "actions.h"
#include "vars.h"
#include "styles.h"
#include "ui.h"

#include <string.h>

objects_t objects;

//
// Event handlers
//

lv_obj_t *tick_value_change_obj;

//
// Screens
//

void create_screen_booting() {
    lv_obj_t *obj = lv_obj_create(0);
    objects.booting = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 320, 240);
    lv_obj_set_style_bg_color(obj, lv_color_hex(theme_colors[active_theme_index][0]), LV_PART_MAIN | LV_STATE_DEFAULT);
    {
        lv_obj_t *parent_obj = obj;
        {
            lv_obj_t *obj = lv_spinner_create(parent_obj);
            objects.obj0 = obj;
            lv_obj_set_pos(obj, 120, 55);
            lv_obj_set_size(obj, 80, 80);
            lv_obj_set_style_arc_color(obj, lv_color_hex(theme_colors[active_theme_index][1]), LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_arc_width(obj, 10, LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_arc_width(obj, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_arc_color(obj, lv_color_hex(0x333333), LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // boot_status_text
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.boot_status_text = obj;
            lv_obj_set_pos(obj, 0, 164);
            lv_obj_set_size(obj, LV_PCT(100), LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_color(obj, lv_color_hex(theme_colors[active_theme_index][1]), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "");
        }
        {
            // status_detail
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.status_detail = obj;
            lv_obj_set_pos(obj, 0, 194);
            lv_obj_set_size(obj, LV_PCT(100), LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_color(obj, lv_color_hex(theme_colors[active_theme_index][1]), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "");
        }
    }
    
    tick_screen_booting();
}

void tick_screen_booting() {
    {
        const char *new_val = get_var_boot_status_text();
        const char *cur_val = lv_label_get_text(objects.boot_status_text);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.boot_status_text;
            lv_label_set_text(objects.boot_status_text, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_status_details_text();
        const char *cur_val = lv_label_get_text(objects.status_detail);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.status_detail;
            lv_label_set_text(objects.status_detail, new_val);
            tick_value_change_obj = NULL;
        }
    }
}

void create_screen_monitor() {
    lv_obj_t *obj = lv_obj_create(0);
    objects.monitor = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 320, 240);
    lv_obj_remove_flag(obj, LV_OBJ_FLAG_PRESS_LOCK|LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_SNAPPABLE|LV_OBJ_FLAG_SCROLL_ELASTIC|LV_OBJ_FLAG_SCROLL_MOMENTUM|LV_OBJ_FLAG_SCROLL_CHAIN_HOR|LV_OBJ_FLAG_SCROLL_CHAIN_VER);
    lv_obj_set_style_bg_color(obj, lv_color_hex(theme_colors[active_theme_index][0]), LV_PART_MAIN | LV_STATE_DEFAULT);
    {
        lv_obj_t *parent_obj = obj;
        {
            // pc_name
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.pc_name = obj;
            lv_obj_set_pos(obj, 0, 5);
            lv_obj_set_size(obj, LV_PCT(100), LV_SIZE_CONTENT);
            lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x4dff4a), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &lv_font_montserrat_14, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "");
        }
        {
            // room_temp
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.room_temp = obj;
            lv_obj_set_pos(obj, 0, 40);
            lv_obj_set_size(obj, LV_PCT(100), LV_SIZE_CONTENT);
            add_style_dial_temp(obj);
            lv_obj_set_style_text_color(obj, lv_color_hex(0xffdead), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &lv_font_montserrat_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "");
        }
        {
            // room_humidity
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.room_humidity = obj;
            lv_obj_set_pos(obj, 0, 60);
            lv_obj_set_size(obj, LV_PCT(100), LV_SIZE_CONTENT);
            add_style_dial_percent(obj);
            lv_obj_set_style_text_color(obj, lv_color_hex(0xffdead), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "");
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 0, 89);
            lv_obj_set_size(obj, LV_PCT(100), LV_SIZE_CONTENT);
            add_style_dial_name(obj);
            lv_label_set_text_static(obj, "ROOM");
        }
        {
            // dial_1
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.dial_1 = obj;
            lv_obj_set_pos(obj, 10, 0);
            lv_obj_set_size(obj, 110, 110);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_GESTURE_BUBBLE|LV_OBJ_FLAG_PRESS_LOCK|LV_OBJ_FLAG_SCROLLABLE|LV_OBJ_FLAG_SCROLL_CHAIN_HOR|LV_OBJ_FLAG_SCROLL_CHAIN_VER|LV_OBJ_FLAG_SCROLL_ELASTIC|LV_OBJ_FLAG_SCROLL_MOMENTUM|LV_OBJ_FLAG_SCROLL_WITH_ARROW|LV_OBJ_FLAG_SNAPPABLE);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // dial_arc_1
                    lv_obj_t *obj = lv_arc_create(parent_obj);
                    objects.dial_arc_1 = obj;
                    lv_obj_set_pos(obj, 5, 5);
                    lv_obj_set_size(obj, 100, 100);
                    lv_arc_set_range(obj, 0, 1000);
                    lv_arc_set_value(obj, 345);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE);
                    add_style_dial_arc(obj);
                }
                {
                    // dial_temp_1
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.dial_temp_1 = obj;
                    lv_obj_set_pos(obj, 0, 40);
                    lv_obj_set_size(obj, LV_PCT(100), LV_SIZE_CONTENT);
                    lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                    add_style_dial_temp(obj);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_16, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "");
                }
                {
                    // dial_percent_1
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.dial_percent_1 = obj;
                    lv_obj_set_pos(obj, 0, 60);
                    lv_obj_set_size(obj, LV_PCT(100), LV_SIZE_CONTENT);
                    lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                    add_style_dial_percent(obj);
                    lv_label_set_text(obj, "");
                }
                {
                    // dial_name_1
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.dial_name_1 = obj;
                    lv_obj_set_pos(obj, 0, 89);
                    lv_obj_set_size(obj, LV_PCT(100), LV_SIZE_CONTENT);
                    add_style_dial_name(obj);
                    lv_label_set_text_static(obj, "CPU");
                }
            }
        }
        {
            // dial_2
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.dial_2 = obj;
            lv_obj_set_pos(obj, 200, 0);
            lv_obj_set_size(obj, 110, 110);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_GESTURE_BUBBLE|LV_OBJ_FLAG_PRESS_LOCK|LV_OBJ_FLAG_SCROLLABLE|LV_OBJ_FLAG_SCROLL_CHAIN_HOR|LV_OBJ_FLAG_SCROLL_CHAIN_VER|LV_OBJ_FLAG_SCROLL_ELASTIC|LV_OBJ_FLAG_SCROLL_MOMENTUM|LV_OBJ_FLAG_SCROLL_WITH_ARROW|LV_OBJ_FLAG_SNAPPABLE);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // dial_arc_2
                    lv_obj_t *obj = lv_arc_create(parent_obj);
                    objects.dial_arc_2 = obj;
                    lv_obj_set_pos(obj, 5, 5);
                    lv_obj_set_size(obj, 100, 100);
                    lv_arc_set_range(obj, 0, 1000);
                    lv_arc_set_value(obj, 35);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE);
                    add_style_dial_arc(obj);
                }
                {
                    // dial_temp_2
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.dial_temp_2 = obj;
                    lv_obj_set_pos(obj, 0, 40);
                    lv_obj_set_size(obj, LV_PCT(100), LV_SIZE_CONTENT);
                    lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                    add_style_dial_temp(obj);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_16, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "");
                }
                {
                    // dial_percent_2
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.dial_percent_2 = obj;
                    lv_obj_set_pos(obj, 0, 60);
                    lv_obj_set_size(obj, LV_PCT(100), LV_SIZE_CONTENT);
                    lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                    add_style_dial_percent(obj);
                    lv_label_set_text(obj, "");
                }
                {
                    // dial_name_2
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.dial_name_2 = obj;
                    lv_obj_set_pos(obj, 0, 89);
                    lv_obj_set_size(obj, LV_PCT(100), LV_SIZE_CONTENT);
                    add_style_dial_name(obj);
                    lv_label_set_text_static(obj, "GPU");
                }
            }
        }
        {
            // drive_1
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.drive_1 = obj;
            lv_obj_set_pos(obj, 0, 110);
            lv_obj_set_size(obj, 160, 65);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_GESTURE_BUBBLE|LV_OBJ_FLAG_PRESS_LOCK|LV_OBJ_FLAG_SCROLLABLE|LV_OBJ_FLAG_SCROLL_CHAIN_HOR|LV_OBJ_FLAG_SCROLL_CHAIN_VER|LV_OBJ_FLAG_SCROLL_ELASTIC|LV_OBJ_FLAG_SCROLL_MOMENTUM|LV_OBJ_FLAG_SCROLL_WITH_ARROW|LV_OBJ_FLAG_SNAPPABLE);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // space_bar_1
                    lv_obj_t *obj = lv_bar_create(parent_obj);
                    objects.space_bar_1 = obj;
                    lv_obj_set_pos(obj, 4, 25);
                    lv_obj_set_size(obj, 150, 14);
                    add_style_space_bar(obj);
                }
                {
                    // space_free_1
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.space_free_1 = obj;
                    lv_obj_set_pos(obj, 0, 42);
                    lv_obj_set_size(obj, LV_PCT(100), LV_SIZE_CONTENT);
                    lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                    add_style_space_free(obj);
                    lv_label_set_text(obj, "");
                }
                {
                    // drive_icon_1
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.drive_icon_1 = obj;
                    lv_obj_set_pos(obj, 4, 4);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    add_style_drive_icon(obj);
                    lv_label_set_text_static(obj, "\uf80e");
                }
                {
                    // drive_name_1
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.drive_name_1 = obj;
                    lv_obj_set_pos(obj, 28, 7);
                    lv_obj_set_size(obj, 126, LV_SIZE_CONTENT);
                    lv_label_set_long_mode(obj, LV_LABEL_LONG_SCROLL_CIRCULAR);
                    add_style_drive_name(obj);
                    lv_label_set_text(obj, "");
                }
            }
        }
        {
            // drive_2
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.drive_2 = obj;
            lv_obj_set_pos(obj, 160, 110);
            lv_obj_set_size(obj, 160, 65);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_GESTURE_BUBBLE|LV_OBJ_FLAG_PRESS_LOCK|LV_OBJ_FLAG_SCROLLABLE|LV_OBJ_FLAG_SCROLL_CHAIN_HOR|LV_OBJ_FLAG_SCROLL_CHAIN_VER|LV_OBJ_FLAG_SCROLL_ELASTIC|LV_OBJ_FLAG_SCROLL_MOMENTUM|LV_OBJ_FLAG_SCROLL_WITH_ARROW|LV_OBJ_FLAG_SNAPPABLE);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // space_bar_2
                    lv_obj_t *obj = lv_bar_create(parent_obj);
                    objects.space_bar_2 = obj;
                    lv_obj_set_pos(obj, 4, 25);
                    lv_obj_set_size(obj, 150, 14);
                    add_style_space_bar(obj);
                }
                {
                    // space_free_2
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.space_free_2 = obj;
                    lv_obj_set_pos(obj, 0, 42);
                    lv_obj_set_size(obj, LV_PCT(100), LV_SIZE_CONTENT);
                    lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                    add_style_space_free(obj);
                    lv_label_set_text(obj, "");
                }
                {
                    // drive_icon_2
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.drive_icon_2 = obj;
                    lv_obj_set_pos(obj, 4, 4);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    add_style_drive_icon(obj);
                    lv_label_set_text_static(obj, "\uf80e");
                }
                {
                    // drive_name_2
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.drive_name_2 = obj;
                    lv_obj_set_pos(obj, 28, 7);
                    lv_obj_set_size(obj, 126, LV_SIZE_CONTENT);
                    lv_label_set_long_mode(obj, LV_LABEL_LONG_SCROLL_CIRCULAR);
                    add_style_drive_name(obj);
                    lv_label_set_text(obj, "");
                }
            }
        }
        {
            // drive_3
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.drive_3 = obj;
            lv_obj_set_pos(obj, 0, 175);
            lv_obj_set_size(obj, 160, 65);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_GESTURE_BUBBLE|LV_OBJ_FLAG_PRESS_LOCK|LV_OBJ_FLAG_SCROLLABLE|LV_OBJ_FLAG_SCROLL_CHAIN_HOR|LV_OBJ_FLAG_SCROLL_CHAIN_VER|LV_OBJ_FLAG_SCROLL_ELASTIC|LV_OBJ_FLAG_SCROLL_MOMENTUM|LV_OBJ_FLAG_SCROLL_WITH_ARROW|LV_OBJ_FLAG_SNAPPABLE);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // space_bar_3
                    lv_obj_t *obj = lv_bar_create(parent_obj);
                    objects.space_bar_3 = obj;
                    lv_obj_set_pos(obj, 4, 25);
                    lv_obj_set_size(obj, 150, 14);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE);
                    add_style_space_bar(obj);
                }
                {
                    // space_free_3
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.space_free_3 = obj;
                    lv_obj_set_pos(obj, 0, 42);
                    lv_obj_set_size(obj, LV_PCT(100), LV_SIZE_CONTENT);
                    lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                    add_style_space_free(obj);
                    lv_label_set_text(obj, "");
                }
                {
                    // drive_icon_3
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.drive_icon_3 = obj;
                    lv_obj_set_pos(obj, 4, 4);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    add_style_drive_icon(obj);
                    lv_label_set_text_static(obj, "\uf80e");
                }
                {
                    // drive_name_3
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.drive_name_3 = obj;
                    lv_obj_set_pos(obj, 28, 7);
                    lv_obj_set_size(obj, 126, LV_SIZE_CONTENT);
                    lv_label_set_long_mode(obj, LV_LABEL_LONG_SCROLL_CIRCULAR);
                    add_style_drive_name(obj);
                    lv_label_set_text(obj, "");
                }
            }
        }
        {
            // drive_4
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.drive_4 = obj;
            lv_obj_set_pos(obj, 160, 175);
            lv_obj_set_size(obj, 160, 65);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_GESTURE_BUBBLE|LV_OBJ_FLAG_PRESS_LOCK|LV_OBJ_FLAG_SCROLLABLE|LV_OBJ_FLAG_SCROLL_CHAIN_HOR|LV_OBJ_FLAG_SCROLL_CHAIN_VER|LV_OBJ_FLAG_SCROLL_ELASTIC|LV_OBJ_FLAG_SCROLL_MOMENTUM|LV_OBJ_FLAG_SCROLL_WITH_ARROW|LV_OBJ_FLAG_SNAPPABLE);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // space_bar_4
                    lv_obj_t *obj = lv_bar_create(parent_obj);
                    objects.space_bar_4 = obj;
                    lv_obj_set_pos(obj, 4, 25);
                    lv_obj_set_size(obj, 150, 14);
                    add_style_space_bar(obj);
                }
                {
                    // space_free_4
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.space_free_4 = obj;
                    lv_obj_set_pos(obj, 0, 42);
                    lv_obj_set_size(obj, LV_PCT(100), LV_SIZE_CONTENT);
                    lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                    add_style_space_free(obj);
                    lv_label_set_text(obj, "");
                }
                {
                    // drive_icon_4
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.drive_icon_4 = obj;
                    lv_obj_set_pos(obj, 4, 4);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    add_style_drive_icon(obj);
                    lv_label_set_text_static(obj, "\uf80e");
                }
                {
                    // drive_name_4
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.drive_name_4 = obj;
                    lv_obj_set_pos(obj, 28, 7);
                    lv_obj_set_size(obj, 126, LV_SIZE_CONTENT);
                    lv_label_set_long_mode(obj, LV_LABEL_LONG_SCROLL_CIRCULAR);
                    add_style_drive_name(obj);
                    lv_label_set_text(obj, "");
                }
            }
        }
        {
            // connection_warning
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.connection_warning = obj;
            lv_obj_set_pos(obj, 288, 0);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &lv_font_montserrat_28, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0xff0000), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "\uf071");
        }
    }
    
    tick_screen_monitor();
}

void tick_screen_monitor() {
    {
        const char *new_val = get_var_pc_name();
        const char *cur_val = lv_label_get_text(objects.pc_name);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.pc_name;
            lv_label_set_text(objects.pc_name, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_room_temp();
        const char *cur_val = lv_label_get_text(objects.room_temp);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.room_temp;
            lv_label_set_text(objects.room_temp, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_room_humidity();
        const char *cur_val = lv_label_get_text(objects.room_humidity);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.room_humidity;
            lv_label_set_text(objects.room_humidity, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_cpu_temp();
        const char *cur_val = lv_label_get_text(objects.dial_temp_1);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.dial_temp_1;
            lv_label_set_text(objects.dial_temp_1, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_cpu_load_str();
        const char *cur_val = lv_label_get_text(objects.dial_percent_1);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.dial_percent_1;
            lv_label_set_text(objects.dial_percent_1, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_gpu_temp();
        const char *cur_val = lv_label_get_text(objects.dial_temp_2);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.dial_temp_2;
            lv_label_set_text(objects.dial_temp_2, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_gpu_load_str();
        const char *cur_val = lv_label_get_text(objects.dial_percent_2);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.dial_percent_2;
            lv_label_set_text(objects.dial_percent_2, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        int32_t new_val = get_var_drive_load_1();
        int32_t cur_val = lv_bar_get_value(objects.space_bar_1);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.space_bar_1;
            lv_bar_set_value(objects.space_bar_1, new_val, LV_ANIM_OFF);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_drive_free_1();
        const char *cur_val = lv_label_get_text(objects.space_free_1);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.space_free_1;
            lv_label_set_text(objects.space_free_1, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_drive_name_1();
        const char *cur_val = lv_label_get_text(objects.drive_name_1);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.drive_name_1;
            lv_label_set_text(objects.drive_name_1, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        int32_t new_val = get_var_drive_load_2();
        int32_t cur_val = lv_bar_get_value(objects.space_bar_2);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.space_bar_2;
            lv_bar_set_value(objects.space_bar_2, new_val, LV_ANIM_OFF);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_drive_free_2();
        const char *cur_val = lv_label_get_text(objects.space_free_2);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.space_free_2;
            lv_label_set_text(objects.space_free_2, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_drive_name_2();
        const char *cur_val = lv_label_get_text(objects.drive_name_2);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.drive_name_2;
            lv_label_set_text(objects.drive_name_2, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        int32_t new_val = get_var_drive_load_3();
        int32_t cur_val = lv_bar_get_value(objects.space_bar_3);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.space_bar_3;
            lv_bar_set_value(objects.space_bar_3, new_val, LV_ANIM_OFF);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_drive_free_3();
        const char *cur_val = lv_label_get_text(objects.space_free_3);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.space_free_3;
            lv_label_set_text(objects.space_free_3, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_drive_name_3();
        const char *cur_val = lv_label_get_text(objects.drive_name_3);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.drive_name_3;
            lv_label_set_text(objects.drive_name_3, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        int32_t new_val = get_var_drive_load_4();
        int32_t cur_val = lv_bar_get_value(objects.space_bar_4);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.space_bar_4;
            lv_bar_set_value(objects.space_bar_4, new_val, LV_ANIM_OFF);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_drive_free_4();
        const char *cur_val = lv_label_get_text(objects.space_free_4);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.space_free_4;
            lv_label_set_text(objects.space_free_4, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_drive_name_4();
        const char *cur_val = lv_label_get_text(objects.drive_name_4);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.drive_name_4;
            lv_label_set_text(objects.drive_name_4, new_val);
            tick_value_change_obj = NULL;
        }
    }
}

typedef void (*tick_screen_func_t)();
tick_screen_func_t tick_screen_funcs[] = {
    tick_screen_booting,
    tick_screen_monitor,
};
void tick_screen(int screen_index) {
    if (screen_index >= 0 && screen_index < 2) {
        tick_screen_funcs[screen_index]();
    }
}
void tick_screen_by_id(enum ScreensEnum screenId) {
    tick_screen(screenId - 1);
}

//
// Fonts
//

ext_font_desc_t fonts[] = {
    { "google_fonts_24", &ui_font_google_fonts_24 },
#if LV_FONT_MONTSERRAT_8
    { "MONTSERRAT_8", &lv_font_montserrat_8 },
#endif
#if LV_FONT_MONTSERRAT_10
    { "MONTSERRAT_10", &lv_font_montserrat_10 },
#endif
#if LV_FONT_MONTSERRAT_12
    { "MONTSERRAT_12", &lv_font_montserrat_12 },
#endif
#if LV_FONT_MONTSERRAT_14
    { "MONTSERRAT_14", &lv_font_montserrat_14 },
#endif
#if LV_FONT_MONTSERRAT_16
    { "MONTSERRAT_16", &lv_font_montserrat_16 },
#endif
#if LV_FONT_MONTSERRAT_18
    { "MONTSERRAT_18", &lv_font_montserrat_18 },
#endif
#if LV_FONT_MONTSERRAT_20
    { "MONTSERRAT_20", &lv_font_montserrat_20 },
#endif
#if LV_FONT_MONTSERRAT_22
    { "MONTSERRAT_22", &lv_font_montserrat_22 },
#endif
#if LV_FONT_MONTSERRAT_24
    { "MONTSERRAT_24", &lv_font_montserrat_24 },
#endif
#if LV_FONT_MONTSERRAT_26
    { "MONTSERRAT_26", &lv_font_montserrat_26 },
#endif
#if LV_FONT_MONTSERRAT_28
    { "MONTSERRAT_28", &lv_font_montserrat_28 },
#endif
#if LV_FONT_MONTSERRAT_30
    { "MONTSERRAT_30", &lv_font_montserrat_30 },
#endif
#if LV_FONT_MONTSERRAT_32
    { "MONTSERRAT_32", &lv_font_montserrat_32 },
#endif
#if LV_FONT_MONTSERRAT_34
    { "MONTSERRAT_34", &lv_font_montserrat_34 },
#endif
#if LV_FONT_MONTSERRAT_36
    { "MONTSERRAT_36", &lv_font_montserrat_36 },
#endif
#if LV_FONT_MONTSERRAT_38
    { "MONTSERRAT_38", &lv_font_montserrat_38 },
#endif
#if LV_FONT_MONTSERRAT_40
    { "MONTSERRAT_40", &lv_font_montserrat_40 },
#endif
#if LV_FONT_MONTSERRAT_42
    { "MONTSERRAT_42", &lv_font_montserrat_42 },
#endif
#if LV_FONT_MONTSERRAT_44
    { "MONTSERRAT_44", &lv_font_montserrat_44 },
#endif
#if LV_FONT_MONTSERRAT_46
    { "MONTSERRAT_46", &lv_font_montserrat_46 },
#endif
#if LV_FONT_MONTSERRAT_48
    { "MONTSERRAT_48", &lv_font_montserrat_48 },
#endif
};

//
// Color themes
//

uint32_t active_theme_index = 0;
void change_color_theme(uint32_t theme_index) {
    active_theme_index = theme_index;
    
    {
        lv_obj_set_style_bg_color(objects.booting, lv_color_hex(theme_colors[theme_index][0]), LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_set_style_arc_color(objects.obj0, lv_color_hex(theme_colors[theme_index][1]), LV_PART_INDICATOR | LV_STATE_DEFAULT);
        lv_obj_set_style_text_color(objects.boot_status_text, lv_color_hex(theme_colors[theme_index][1]), LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_set_style_text_color(objects.status_detail, lv_color_hex(theme_colors[theme_index][1]), LV_PART_MAIN | LV_STATE_DEFAULT);
    }
    {
        lv_obj_set_style_bg_color(objects.monitor, lv_color_hex(theme_colors[theme_index][0]), LV_PART_MAIN | LV_STATE_DEFAULT);
    }
    lv_style_set_arc_color(get_style_dial_arc_MAIN_DEFAULT(), lv_color_hex(theme_colors[theme_index][2]));
    lv_style_set_arc_color(get_style_dial_arc_INDICATOR_DEFAULT(), lv_color_hex(theme_colors[theme_index][1]));
    lv_style_set_bg_color(get_style_space_bar_MAIN_DEFAULT(), lv_color_hex(theme_colors[theme_index][2]));
    lv_style_set_bg_color(get_style_space_bar_INDICATOR_DEFAULT(), lv_color_hex(theme_colors[theme_index][1]));
    lv_obj_invalidate(objects.booting);
    lv_obj_invalidate(objects.monitor);
}
uint32_t theme_colors[1][3] = {
    { 0xff000000, 0xff2af0fe, 0xff171717 },
};

//
//
//

void create_screens() {

// Set default LVGL theme
    lv_display_t *dispp = lv_display_get_default();
    lv_theme_t *theme = lv_theme_default_init(dispp, lv_palette_main(LV_PALETTE_BLUE), lv_palette_main(LV_PALETTE_RED), false, LV_FONT_DEFAULT);
    lv_display_set_theme(dispp, theme);
    
    // Initialize screens
    // Create screens
    create_screen_booting();
    create_screen_monitor();
}