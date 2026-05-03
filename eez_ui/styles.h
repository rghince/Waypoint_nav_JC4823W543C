#ifndef EEZ_LVGL_UI_STYLES_H
#define EEZ_LVGL_UI_STYLES_H

#include <lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif

// Style: container1
lv_style_t *get_style_container1_MAIN_DEFAULT();
void add_style_container1(lv_obj_t *obj);
void remove_style_container1(lv_obj_t *obj);

// Style: container2
lv_style_t *get_style_container2_MAIN_DEFAULT();
void add_style_container2(lv_obj_t *obj);
void remove_style_container2(lv_obj_t *obj);

// Style: container3
lv_style_t *get_style_container3_MAIN_DEFAULT();
void add_style_container3(lv_obj_t *obj);
void remove_style_container3(lv_obj_t *obj);

// Style: Label1
lv_style_t *get_style_label1_MAIN_DEFAULT();
void add_style_label1(lv_obj_t *obj);
void remove_style_label1(lv_obj_t *obj);

#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_STYLES_H*/