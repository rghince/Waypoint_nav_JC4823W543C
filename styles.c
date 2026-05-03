#include "styles.h"
#include "images.h"
#include "fonts.h"

#include "ui.h"
#include "screens.h"

//
// Style: container1
//

void init_style_container1_MAIN_DEFAULT(lv_style_t *style) {
    lv_style_set_radius(style, 10);
    lv_style_set_bg_opa(style, 255);
    lv_style_set_bg_color(style, lv_color_hex(0x312e2e));
    lv_style_set_border_color(style, lv_color_hex(0xdb0d0d));
    lv_style_set_border_opa(style, 255);
    lv_style_set_border_width(style, 2);
    lv_style_set_arc_width(style, 2);
    lv_style_set_arc_rounded(style, true);
    lv_style_set_arc_color(style, lv_color_hex(0xb52424));
    lv_style_set_arc_opa(style, 255);
};

lv_style_t *get_style_container1_MAIN_DEFAULT() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_malloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_container1_MAIN_DEFAULT(style);
    }
    return style;
};

void add_style_container1(lv_obj_t *obj) {
    (void)obj;
    lv_obj_add_style(obj, get_style_container1_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
};

void remove_style_container1(lv_obj_t *obj) {
    (void)obj;
    lv_obj_remove_style(obj, get_style_container1_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
};

//
// Style: container2
//

void init_style_container2_MAIN_DEFAULT(lv_style_t *style) {
    lv_style_set_bg_color(style, lv_color_hex(0x3e4c49));
    lv_style_set_bg_opa(style, 255);
    lv_style_set_outline_width(style, 2);
    lv_style_set_outline_color(style, lv_color_hex(0xf80000));
    lv_style_set_radius(style, 10);
};

lv_style_t *get_style_container2_MAIN_DEFAULT() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_malloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_container2_MAIN_DEFAULT(style);
    }
    return style;
};

void add_style_container2(lv_obj_t *obj) {
    (void)obj;
    lv_obj_add_style(obj, get_style_container2_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
};

void remove_style_container2(lv_obj_t *obj) {
    (void)obj;
    lv_obj_remove_style(obj, get_style_container2_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
};

//
// Style: container3
//

void init_style_container3_MAIN_DEFAULT(lv_style_t *style) {
    lv_style_set_bg_color(style, lv_color_hex(0x14cda6));
    lv_style_set_bg_opa(style, 255);
    lv_style_set_outline_width(style, 2);
    lv_style_set_outline_color(style, lv_color_hex(0xf80000));
    lv_style_set_radius(style, 10);
    lv_style_set_shadow_width(style, 25);
    lv_style_set_shadow_ofs_x(style, 10);
    lv_style_set_shadow_ofs_y(style, 10);
};

lv_style_t *get_style_container3_MAIN_DEFAULT() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_malloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_container3_MAIN_DEFAULT(style);
    }
    return style;
};

void add_style_container3(lv_obj_t *obj) {
    (void)obj;
    lv_obj_add_style(obj, get_style_container3_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
};

void remove_style_container3(lv_obj_t *obj) {
    (void)obj;
    lv_obj_remove_style(obj, get_style_container3_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
};

//
// Style: Label1
//

void init_style_label1_MAIN_DEFAULT(lv_style_t *style) {
    lv_style_set_text_color(style, lv_color_hex(0xffffff));
    lv_style_set_text_opa(style, 255);
    lv_style_set_text_font(style, &lv_font_montserrat_12);
};

lv_style_t *get_style_label1_MAIN_DEFAULT() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_malloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_label1_MAIN_DEFAULT(style);
    }
    return style;
};

void add_style_label1(lv_obj_t *obj) {
    (void)obj;
    lv_obj_add_style(obj, get_style_label1_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
};

void remove_style_label1(lv_obj_t *obj) {
    (void)obj;
    lv_obj_remove_style(obj, get_style_label1_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
};

//
//
//

void add_style(lv_obj_t *obj, int32_t styleIndex) {
    typedef void (*AddStyleFunc)(lv_obj_t *obj);
    static const AddStyleFunc add_style_funcs[] = {
        add_style_container1,
        add_style_container2,
        add_style_container3,
        add_style_label1,
    };
    add_style_funcs[styleIndex](obj);
}

void remove_style(lv_obj_t *obj, int32_t styleIndex) {
    typedef void (*RemoveStyleFunc)(lv_obj_t *obj);
    static const RemoveStyleFunc remove_style_funcs[] = {
        remove_style_container1,
        remove_style_container2,
        remove_style_container3,
        remove_style_label1,
    };
    remove_style_funcs[styleIndex](obj);
}