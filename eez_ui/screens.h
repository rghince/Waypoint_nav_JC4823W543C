#ifndef EEZ_LVGL_UI_SCREENS_H
#define EEZ_LVGL_UI_SCREENS_H

#include <lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif

// Screens

enum ScreensEnum {
    _SCREEN_ID_FIRST = 1,
    SCREEN_ID_MAIN = 1,
    SCREEN_ID_SETTINGS = 2,
    SCREEN_ID_NAME_ENTRY = 3,
    SCREEN_ID_FILE_MANAGEMENT = 4,
    _SCREEN_ID_LAST = 4
};

typedef struct _objects_t {
    lv_obj_t *main;
    lv_obj_t *settings;
    lv_obj_t *name_entry;
    lv_obj_t *file_management;
    lv_obj_t *screen_background;
    lv_obj_t *time_display;
    lv_obj_t *lbl_time;
    lv_obj_t *lbl_date;
    lv_obj_t *speed_display;
    lv_obj_t *lbl_speed;
    lv_obj_t *lbl_speed_units;
    lv_obj_t *compass_container;
    lv_obj_t *compass1;
    lv_obj_t *needle;
    lv_obj_t *heading_display;
    lv_obj_t *lbl_heading;
    lv_obj_t *coords_display;
    lv_obj_t *lbl_latitude;
    lv_obj_t *lbl_longitude;
    lv_obj_t *altitude_display;
    lv_obj_t *lbl_altitude;
    lv_obj_t *obj0;
    lv_obj_t *btn_settings;
    lv_obj_t *btn_mark_point;
    lv_obj_t *btn_delete_point;
    lv_obj_t *obj1;
    lv_obj_t *bar_targ_dist;
    lv_obj_t *ctr_waypoint_type;
    lv_obj_t *btn_cancel_waypoint;
    lv_obj_t *btn_camera;
    lv_obj_t *btn_address;
    lv_obj_t *btn_picnic_area;
    lv_obj_t *btn_road_works;
    lv_obj_t *btn_place_of_interest;
    lv_obj_t *btn_other;
    lv_obj_t *obj2;
    lv_obj_t *obj3;
    lv_obj_t *dd_alert_radius;
    lv_obj_t *obj4;
    lv_obj_t *btn_settings_quit;
    lv_obj_t *speed_units;
    lv_obj_t *obj5;
    lv_obj_t *dd_speed_units;
    lv_obj_t *speed_units_1;
    lv_obj_t *sw_show_alt;
    lv_obj_t *obj6;
    lv_obj_t *obj7;
    lv_obj_t *sw_show_lat_long;
    lv_obj_t *obj8;
    lv_obj_t *sw_show_heading;
    lv_obj_t *obj9;
    lv_obj_t *btn_file_management;
    lv_obj_t *obj10;
    lv_obj_t *keyboard1;
    lv_obj_t *btn_enter_text;
    lv_obj_t *kbd_text;
    lv_obj_t *obj11;
    lv_obj_t *btn_delete_waypoint_file;
    lv_obj_t *btn_quit_file_management;
    lv_obj_t *btn_edit_waypoint_description;
    lv_obj_t *dd_waypoint_list;
    lv_obj_t *ctr_delete_file_msg;
    lv_obj_t *btn_confirm_file_delete;
    lv_obj_t *btn_cancel_delete_waypoint_file;
    lv_obj_t *ctr_empty_list_msg;
    lv_obj_t *obj12;
} objects_t;

extern objects_t objects;

void create_screen_main();
void tick_screen_main();

void create_screen_settings();
void tick_screen_settings();

void create_screen_name_entry();
void tick_screen_name_entry();

void create_screen_file_management();
void tick_screen_file_management();

void tick_screen_by_id(enum ScreensEnum screenId);
void tick_screen(int screen_index);

void create_screens();

#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_SCREENS_H*/