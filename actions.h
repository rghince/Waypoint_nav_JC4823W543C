#ifndef EEZ_LVGL_UI_EVENTS_H
#define EEZ_LVGL_UI_EVENTS_H

#include <lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif

extern void action_alert_radius_change(lv_event_t * e);
extern void action_kbd_press(lv_event_t * e);
extern void action_exit_settings_screen(lv_event_t * e);
extern void action_access_scrn_settings(lv_event_t * e);
extern void action_set_waypoint_camera(lv_event_t * e);
extern void action_delete_waypoint_file(lv_event_t * e);
extern void action_set_waypoint_address(lv_event_t * e);
extern void action_set_waypoint_restarea(lv_event_t * e);
extern void action_set_waypoint_roadworks(lv_event_t * e);
extern void action_set_waypoint_interest(lv_event_t * e);
extern void action_set_waypoint_other(lv_event_t * e);
extern void action_populate_waypoint_list(lv_event_t * e);
extern void action_edit_waypoint_desc(lv_event_t * e);
extern void action_entry_done(lv_event_t * e);

#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_EVENTS_H*/