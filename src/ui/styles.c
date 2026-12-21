#include "styles.h"
#include "images.h"
#include "fonts.h"

#include "ui.h"
#include "screens.h"

//
// Style: dial_arc
//

void init_style_dial_arc_KNOB_DEFAULT(lv_style_t *style) {
    lv_style_set_bg_opa(style, 0);
};

lv_style_t *get_style_dial_arc_KNOB_DEFAULT() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_malloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_dial_arc_KNOB_DEFAULT(style);
    }
    return style;
};

void init_style_dial_arc_MAIN_DEFAULT(lv_style_t *style) {
    lv_style_set_arc_width(style, 16);
    lv_style_set_arc_rounded(style, true);
    lv_style_set_arc_color(style, lv_color_hex(theme_colors[active_theme_index][2]));
};

lv_style_t *get_style_dial_arc_MAIN_DEFAULT() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_malloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_dial_arc_MAIN_DEFAULT(style);
    }
    return style;
};

void init_style_dial_arc_INDICATOR_DEFAULT(lv_style_t *style) {
    lv_style_set_pad_top(style, 2);
    lv_style_set_pad_bottom(style, 2);
    lv_style_set_pad_left(style, 2);
    lv_style_set_pad_right(style, 2);
    lv_style_set_arc_width(style, 12);
    lv_style_set_arc_color(style, lv_color_hex(theme_colors[active_theme_index][1]));
};

lv_style_t *get_style_dial_arc_INDICATOR_DEFAULT() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_malloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_dial_arc_INDICATOR_DEFAULT(style);
    }
    return style;
};

void add_style_dial_arc(lv_obj_t *obj) {
    (void)obj;
    lv_obj_add_style(obj, get_style_dial_arc_KNOB_DEFAULT(), LV_PART_KNOB | LV_STATE_DEFAULT);
    lv_obj_add_style(obj, get_style_dial_arc_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_add_style(obj, get_style_dial_arc_INDICATOR_DEFAULT(), LV_PART_INDICATOR | LV_STATE_DEFAULT);
};

void remove_style_dial_arc(lv_obj_t *obj) {
    (void)obj;
    lv_obj_remove_style(obj, get_style_dial_arc_KNOB_DEFAULT(), LV_PART_KNOB | LV_STATE_DEFAULT);
    lv_obj_remove_style(obj, get_style_dial_arc_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_remove_style(obj, get_style_dial_arc_INDICATOR_DEFAULT(), LV_PART_INDICATOR | LV_STATE_DEFAULT);
};

//
// Style: dial_name
//

void init_style_dial_name_MAIN_DEFAULT(lv_style_t *style) {
    lv_style_set_text_font(style, &lv_font_montserrat_16);
    lv_style_set_text_align(style, LV_TEXT_ALIGN_CENTER);
    lv_style_set_text_color(style, lv_color_hex(0xffffff));
};

lv_style_t *get_style_dial_name_MAIN_DEFAULT() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_malloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_dial_name_MAIN_DEFAULT(style);
    }
    return style;
};

void add_style_dial_name(lv_obj_t *obj) {
    (void)obj;
    lv_obj_add_style(obj, get_style_dial_name_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
};

void remove_style_dial_name(lv_obj_t *obj) {
    (void)obj;
    lv_obj_remove_style(obj, get_style_dial_name_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
};

//
// Style: dial_percent
//

void init_style_dial_percent_MAIN_DEFAULT(lv_style_t *style) {
    lv_style_set_text_align(style, LV_TEXT_ALIGN_CENTER);
    lv_style_set_text_color(style, lv_color_hex(0xffffff));
    lv_style_set_text_font(style, &lv_font_montserrat_14);
};

lv_style_t *get_style_dial_percent_MAIN_DEFAULT() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_malloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_dial_percent_MAIN_DEFAULT(style);
    }
    return style;
};

void add_style_dial_percent(lv_obj_t *obj) {
    (void)obj;
    lv_obj_add_style(obj, get_style_dial_percent_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
};

void remove_style_dial_percent(lv_obj_t *obj) {
    (void)obj;
    lv_obj_remove_style(obj, get_style_dial_percent_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
};

//
// Style: dial_temp
//

void init_style_dial_temp_MAIN_DEFAULT(lv_style_t *style) {
    lv_style_set_text_font(style, &lv_font_montserrat_16);
    lv_style_set_text_color(style, lv_color_hex(0xffffff));
    lv_style_set_text_align(style, LV_TEXT_ALIGN_CENTER);
};

lv_style_t *get_style_dial_temp_MAIN_DEFAULT() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_malloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_dial_temp_MAIN_DEFAULT(style);
    }
    return style;
};

void add_style_dial_temp(lv_obj_t *obj) {
    (void)obj;
    lv_obj_add_style(obj, get_style_dial_temp_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
};

void remove_style_dial_temp(lv_obj_t *obj) {
    (void)obj;
    lv_obj_remove_style(obj, get_style_dial_temp_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
};

//
// Style: space_bar
//

void init_style_space_bar_MAIN_DEFAULT(lv_style_t *style) {
    lv_style_set_pad_top(style, 2);
    lv_style_set_pad_bottom(style, 2);
    lv_style_set_pad_left(style, 2);
    lv_style_set_pad_right(style, 2);
    lv_style_set_bg_color(style, lv_color_hex(theme_colors[active_theme_index][2]));
    lv_style_set_bg_opa(style, 255);
};

lv_style_t *get_style_space_bar_MAIN_DEFAULT() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_malloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_space_bar_MAIN_DEFAULT(style);
    }
    return style;
};

void init_style_space_bar_INDICATOR_DEFAULT(lv_style_t *style) {
    lv_style_set_bg_color(style, lv_color_hex(theme_colors[active_theme_index][1]));
};

lv_style_t *get_style_space_bar_INDICATOR_DEFAULT() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_malloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_space_bar_INDICATOR_DEFAULT(style);
    }
    return style;
};

void add_style_space_bar(lv_obj_t *obj) {
    (void)obj;
    lv_obj_add_style(obj, get_style_space_bar_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_add_style(obj, get_style_space_bar_INDICATOR_DEFAULT(), LV_PART_INDICATOR | LV_STATE_DEFAULT);
};

void remove_style_space_bar(lv_obj_t *obj) {
    (void)obj;
    lv_obj_remove_style(obj, get_style_space_bar_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_remove_style(obj, get_style_space_bar_INDICATOR_DEFAULT(), LV_PART_INDICATOR | LV_STATE_DEFAULT);
};

//
// Style: space_free
//

void init_style_space_free_MAIN_DEFAULT(lv_style_t *style) {
    lv_style_set_text_color(style, lv_color_hex(0xffffff));
    lv_style_set_text_align(style, LV_TEXT_ALIGN_CENTER);
};

lv_style_t *get_style_space_free_MAIN_DEFAULT() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_malloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_space_free_MAIN_DEFAULT(style);
    }
    return style;
};

void add_style_space_free(lv_obj_t *obj) {
    (void)obj;
    lv_obj_add_style(obj, get_style_space_free_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
};

void remove_style_space_free(lv_obj_t *obj) {
    (void)obj;
    lv_obj_remove_style(obj, get_style_space_free_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
};

//
// Style: drive_name
//

void init_style_drive_name_MAIN_DEFAULT(lv_style_t *style) {
    lv_style_set_pad_left(style, 5);
    lv_style_set_text_color(style, lv_color_hex(0xffffff));
    lv_style_set_text_align(style, LV_TEXT_ALIGN_LEFT);
};

lv_style_t *get_style_drive_name_MAIN_DEFAULT() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_malloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_drive_name_MAIN_DEFAULT(style);
    }
    return style;
};

void add_style_drive_name(lv_obj_t *obj) {
    (void)obj;
    lv_obj_add_style(obj, get_style_drive_name_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
};

void remove_style_drive_name(lv_obj_t *obj) {
    (void)obj;
    lv_obj_remove_style(obj, get_style_drive_name_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
};

//
// Style: drive_icon
//

void init_style_drive_icon_MAIN_DEFAULT(lv_style_t *style) {
    lv_style_set_text_font(style, &ui_font_google_fonts_24);
    lv_style_set_text_color(style, lv_color_hex(0xffffff));
};

lv_style_t *get_style_drive_icon_MAIN_DEFAULT() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_malloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_drive_icon_MAIN_DEFAULT(style);
    }
    return style;
};

void add_style_drive_icon(lv_obj_t *obj) {
    (void)obj;
    lv_obj_add_style(obj, get_style_drive_icon_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
};

void remove_style_drive_icon(lv_obj_t *obj) {
    (void)obj;
    lv_obj_remove_style(obj, get_style_drive_icon_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
};

//
//
//

void add_style(lv_obj_t *obj, int32_t styleIndex) {
    typedef void (*AddStyleFunc)(lv_obj_t *obj);
    static const AddStyleFunc add_style_funcs[] = {
        add_style_dial_arc,
        add_style_dial_name,
        add_style_dial_percent,
        add_style_dial_temp,
        add_style_space_bar,
        add_style_space_free,
        add_style_drive_name,
        add_style_drive_icon,
    };
    add_style_funcs[styleIndex](obj);
}

void remove_style(lv_obj_t *obj, int32_t styleIndex) {
    typedef void (*RemoveStyleFunc)(lv_obj_t *obj);
    static const RemoveStyleFunc remove_style_funcs[] = {
        remove_style_dial_arc,
        remove_style_dial_name,
        remove_style_dial_percent,
        remove_style_dial_temp,
        remove_style_space_bar,
        remove_style_space_free,
        remove_style_drive_name,
        remove_style_drive_icon,
    };
    remove_style_funcs[styleIndex](obj);
}