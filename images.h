#ifndef EEZ_LVGL_UI_IMAGES_H
#define EEZ_LVGL_UI_IMAGES_H

#include <lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif

extern const lv_img_dsc_t img_compass_needle;
extern const lv_img_dsc_t img_compass_light_3;
extern const lv_img_dsc_t img_camera;
extern const lv_img_dsc_t img_address;
extern const lv_img_dsc_t img_picnic;
extern const lv_img_dsc_t img_other;
extern const lv_img_dsc_t img_interest;
extern const lv_img_dsc_t img_roadworks;

#ifndef EXT_IMG_DESC_T
#define EXT_IMG_DESC_T
typedef struct _ext_img_desc_t {
    const char *name;
    const lv_img_dsc_t *img_dsc;
} ext_img_desc_t;
#endif

extern const ext_img_desc_t images[8];

#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_IMAGES_H*/