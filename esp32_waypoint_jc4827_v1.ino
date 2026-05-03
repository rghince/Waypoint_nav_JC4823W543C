// Tutorial : https://youtu.be/mnOzfRFQJIM
// LVGLv9 for the JC4827W543 development board
// Use board "ESP32S3 Dev Module" from esp32 Arduino Core by Espressif (last tested on v3.2.0)
// Do not forget to setup and configure lv_conf.h : https://docs.lvgl.io/master/get-started/platforms/arduino.html


/*
Tools menu settings (original) :

USB CDC on boot -> enabled
CPU frequency -> 240MHz
Core debug level -> error
USB DFU on boot -> disabled
Erase all flash... -> disabled
Events run on -> core1
Flash mode -> DIO (80Mhz)
Flash size -> 4MB
JTAG adapter -> disabled
Arduino runs on -> core1
USB firmware MSC on boot -> disabled
Partition scheme -> Huge App 3M
PSRAM -> OPI PSRAM
Upload mode -> UART0 / Hardware CDC
Upload speed -> 921600
USB mode -> Hardware CDC and JTAG
Zigbee mode -> disabled

*/

#include "ui.h"
#include "screens.h"
#include "actions.h"
#include "vars.h"
#include <lvgl.h>            // Install "lvgl" with the Library Manager (last tested on v9.2.2)
#include <PINS_JC4827W543.h> // Install "GFX Library for Arduino" with the Library Manager (last tested on v1.5.6)
                             // Install "Dev Device Pins" with the Library Manager (last tested on v0.0.2)
#include "TAMC_GT911.h"      // Install "TAMC_GT911" touch library with the Library Manager (last tested on v1.0.2)
#include <TinyGPS++.h>
#include <Preferences.h>
#include <SD.h>
#include <FS.h>
#include "Helpers.h"

// Touch Controller
#define TOUCH_SDA 8
#define TOUCH_SCL 4
#define TOUCH_INT 3
#define TOUCH_RST 38
#define TOUCH_WIDTH 480
#define TOUCH_HEIGHT 272
TAMC_GT911 touchController = TAMC_GT911(TOUCH_SDA, TOUCH_SCL, TOUCH_INT, TOUCH_RST, TOUCH_WIDTH, TOUCH_HEIGHT);

// int sck = 12;
// int miso = 13;
// int mosi = 11;
// int cs = 10;
static SPIClass spiSD{HSPI};
const char *sdMountPoint = "/sdcard"; 


// Display global variables
uint32_t screenWidth;
uint32_t screenHeight;
uint32_t bufSize;
lv_display_t *disp;
lv_color_t *disp_draw_buf;

//EEZ Studio native var declarations
int32_t spdunits_index;
int32_t alertrad_index;

#define RxPin         18
#define TxPin         17
#define BAUDRATE      9600
#define SER_BUF_SIZE  1024

TinyGPSPlus gps; // Instantiate GPS instance
HardwareSerial SerialGPS(1); // Use UART1
float currLat = 0.0, currLong = 0.0; // Lat and Lng are global for fast access when creating waypoints
uint8_t currHours = 0, currMinutes = 0, currSeconds = 0; 
uint16_t currYear = 0;
uint8_t currMonth = 0, currDay = 0;

void setup()
{
  Serial.begin(115200);
  Serial.println("Arduino_GFX LVGL_Arduino_v9 example ");
  String LVGL_Arduino = String('V') + lv_version_major() + "." + lv_version_minor() + "." + lv_version_patch();
  Serial.println(LVGL_Arduino);

  SerialGPS.begin(9600, SERIAL_8N1, 18, 17); // Serial port of GPS module

  // Init Display
  if (!gfx->begin())
  {
    Serial.println("gfx->begin() failed!");
    while (true)
    {
      /* no need to continue */
    }
  }
  // Set the backlight of the screen to High intensity
  pinMode(GFX_BL, OUTPUT);
  digitalWrite(GFX_BL, HIGH);
  gfx->fillScreen(RGB565_BLACK);

  // SD Card initialization
  spiSD.begin(SD_SCK, SD_MISO, SD_MOSI, SD_CS);
  if (!SD.begin(SD_CS, spiSD, 10000000, sdMountPoint))
  {
    Serial.println("ERROR: SD Card mount failed!");
    while (true)
    {
      /* no need to continue */
    }
  }

  // Init touch device
  touchController.begin();
  touchController.setRotation(ROTATION_INVERTED); // Change as needed

  prefs.begin("appdata", false); // Start storage namespace in r/w mode


  // init LVGL
  lv_init();

  // Set a tick source so that LVGL will know how much time elapsed
  lv_tick_set_cb(millis_cb);

  // register print function for debugging
#if LV_USE_LOG != 0
  lv_log_register_print_cb(my_print);
#endif

  screenWidth = gfx->width();
  screenHeight = gfx->height();
  bufSize = screenWidth * 40;

  disp_draw_buf = (lv_color_t *)heap_caps_malloc(bufSize * 2, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
  if (!disp_draw_buf)
  {
    // remove MALLOC_CAP_INTERNAL flag try again
    disp_draw_buf = (lv_color_t *)heap_caps_malloc(bufSize * 2, MALLOC_CAP_8BIT);
  }
  if (!disp_draw_buf)
  {
    Serial.println("LVGL disp_draw_buf allocate failed!");
    while (true)
    {
      /* no need to continue */
    }
  }

  disp = lv_display_create(screenWidth, screenHeight);
  lv_display_set_flush_cb(disp, my_disp_flush);
  lv_display_set_buffers(disp, disp_draw_buf, NULL, bufSize * 2, LV_DISPLAY_RENDER_MODE_PARTIAL);

  // Create input device (touchpad of the JC4827W543)
  lv_indev_t *indev = lv_indev_create();
  lv_indev_set_type(indev, LV_INDEV_TYPE_POINTER);
  lv_indev_set_read_cb(indev, my_touchpad_read);

  ui_init();

  getPrefs(); // Get stored settings from flash

  Serial.println("Setup done");
}

void loop()
{

  static const double LONDON_LAT = 51.508131, LONDON_LON = -0.128002;
  static uint32_t oldCourse, newCourse;
  static uint8_t oldHours = 0, oldMinutes = 0, oldSeconds = 0;
  static uint8_t oldMonth = 0, oldDay = 0;
  static uint16_t oldYear = 0;
  static float oldLat = 0.0, oldLong = 0.0;
  static float oldAlt = 0, currAlt = 0;
  static uint32_t update_t = millis() + 100;
  char buf[10];

  lv_task_handler(); /* let the GUI do its work */
  ui_tick();

  // Dispatch incoming characters
  while (SerialGPS.available() > 0) {
    // Serial.print("*");
    gps.encode(SerialGPS.read());
    if (gps.location.isValid()) {
      if (lv_obj_is_visible(objects.compass1)) {
        newCourse = (uint32_t)gps.course.deg() * 10;
        if (newCourse != oldCourse) {
          //Serial.printf("Course:%d\n",newCourse);
          sprintf(buf,"%0.0f\0",gps.course.deg());
          lv_label_set_text(objects.lbl_heading, buf);
        }

        oldCourse = newCourse;

        if (gps.speed.isUpdated()) {
          uint8_t opt = lv_dropdown_get_selected(objects.dd_speed_units); // The option selected in the speed units dropdown
          if (opt == 0) sprintf(buf,"%0.0f\0",gps.speed.kmph());
          else if (opt == 1) sprintf(buf,"%0.0f\0",gps.speed.mph());
          else sprintf(buf,"%0.0f\0",gps.speed.mps());
          lv_label_set_text(objects.lbl_speed, buf);
        }

        // Update time variables
        currHours = gps.time.hour();
        currMinutes = gps.time.minute();
        currSeconds = gps.time.second();

        currYear  = gps.date.year();
        currMonth = gps.date.month();
        currDay   = gps.date.day();

        currLat   = gps.location.lat();
        currLong  = gps.location.lng();
        currAlt   = gps.altitude.meters();

      }
    }
  }


  if (millis() >= update_t) {
    // Check compass rotation
    updateNeedle(newCourse, 10);
    if (currHours != oldHours || currMinutes != oldMinutes || currSeconds != oldSeconds) {
      sprintf(buf, "%02d:%02d:%02d", currHours, currMinutes, currSeconds);
      lv_label_set_text(objects.lbl_time, buf);
    }
    if (currYear != oldYear || currMonth != oldMonth || currDay != oldDay) {
      sprintf(buf, "%02d/%02d/%02d", currDay, currMonth, currYear-2000);
      lv_label_set_text(objects.lbl_date, buf);
    }
    if (currLat != oldLat || currLong != oldLong) {
      sprintf(buf, "%3.5f", currLat);
      lv_label_set_text(objects.lbl_latitude, buf);
      sprintf(buf, "%3.5f", currLong);
      lv_label_set_text(objects.lbl_longitude, buf);
    }
    if (currAlt != oldAlt) {
      sprintf(buf, "%0.1f", currAlt);
      lv_label_set_text(objects.lbl_altitude, buf);
    }
  }

  // Save curr time values
  oldHours = currHours;
  oldMinutes = currMinutes;
  // Save curr date values
  oldDay = currDay;
  oldMonth = currMonth;
  oldYear = currYear;

}



void updateNeedle(int32_t target_r, int16_t inc) {
  // If target value not yet reached, increments by value given
  // Otherwise does nothing

  uint32_t curr_r, new_r;

  curr_r = lv_image_get_rotation(objects.needle); // Current rotation value (0-3599)
  if (curr_r == target_r) return; // Nothing to do

  // Movement is required so continue
  int32_t vals[3];        // The calculation array
  uint8_t min_ind = -1;   // The index of the smallest number
  int32_t min_val = 4000; // The actual smallest absolute value
  bool rot_cw = false;    // True is rotation is cw, false if ccw

  // Find smallest rotation distance and direction
  vals[0] = target_r - curr_r;
  vals[1] = target_r - curr_r + 3600;
  vals[2] = target_r - curr_r - 3600;

  // Determine smallest absolute number
  for (int i = 0; i < 3; i++) {
    if (abs(vals[i]) < min_val) {
        min_val = abs(vals[i]);
        min_ind = i;
    }
  }

  if (min_val <= inc) inc = 1; // The distance to be moved < increment, set rotation to 1  

  // Determine if rotation should be clockwise or anticlockwise
  if (vals[min_ind] > 0) rot_cw = true; 

  if (rot_cw) {
    // Move clockwise
    curr_r = curr_r + inc;
    if (curr_r > 3600) curr_r = curr_r - 3600;
  } else {
    // Move counterclockwise
    curr_r = curr_r - inc;
    if (curr_r < 0) curr_r = 3600 - curr_r;
  }

  lv_image_set_rotation(objects.needle, curr_r); // Update rotation. Completed

}

// LVGL calls this function to print log information
void my_print(lv_log_level_t level, const char *buf)
{
  LV_UNUSED(level);
  Serial.println(buf);
  Serial.flush();
}

// LVGL calls this function to retrieve elapsed time
uint32_t millis_cb(void)
{
  return millis();
}

// LVGL calls this function when a rendered image needs to copied to the display
void my_disp_flush(lv_display_t *disp, const lv_area_t *area, uint8_t *px_map)
{
  uint32_t w = lv_area_get_width(area);
  uint32_t h = lv_area_get_height(area);

  // lv_draw_sw_rgb565_swap(disp_draw_buf,bufSize);
  // lv_draw_sw_rgb565_swap(px_map, lv_area_get_size(&offset_area));
  gfx->draw16bitRGBBitmap(area->x1, area->y1, (uint16_t *)px_map, w, h);

  lv_disp_flush_ready(disp);
}

// LVGL calls this function to read the touchpad
void my_touchpad_read(lv_indev_t *indev, lv_indev_data_t *data)
{
  // Update the touch data from the GT911 touch controller
  touchController.read();

  // If a touch is detected, update the LVGL data structure with the first point's coordinates.
  if (touchController.isTouched && touchController.touches > 0)
  {
    data->point.x = touchController.points[0].x;
    data->point.y = touchController.points[0].y;
    data->state = LV_INDEV_STATE_PRESSED; // Touch is pressed
  }
  else
  {
    data->state = LV_INDEV_STATE_RELEASED; // No touch detected
  }
}

// EEZ Studio action functions follow

void action_alert_radius_change(lv_event_t * e) {
  // User changed desired alert radius
  int8_t sel;

  sel = lv_dropdown_get_selected(objects.dd_alert_radius); // 0 = 1500m, 1 = 1000m, 2 = 500m

  // Set the scale of the distance bar and its current value
  switch (sel) {
    case 0  : lv_bar_set_range(objects.bar_targ_dist, 0, 1500);
              lv_bar_set_value(objects.bar_targ_dist, 1500, LV_ANIM_ON);
              break;
    case 1  : lv_bar_set_range(objects.bar_targ_dist, 0, 1000);
              lv_bar_set_value(objects.bar_targ_dist, 1000, LV_ANIM_ON);
              break;
    case 2  : lv_bar_set_range(objects.bar_targ_dist, 0, 500);
              lv_bar_set_value(objects.bar_targ_dist, 500, LV_ANIM_ON);
              break;
  }

}


void action_kbd_press(lv_event_t * e) {
    
  Serial.println("kbd_press");

  lv_indev_t * indev = (lv_indev_t *)lv_event_get_target(e); /*Same as lv_indev_active()*/
  //if(lv_indev_get_state(indev) == LV_INDEV_STATE_PRESSED) {
      //LV_LOG_USER("%c", (char) lv_indev_get_key(indev));
      //Serial.printf("%d\n", (char) lv_indev_get_key(indev));
      Serial.printf("%d\n", (char) lv_indev_get_key(indev));
      //Serial.printf("%d\n", (char) lv_indev_get_key(objects.keyboard1));
      
  //}
}

void action_access_scrn_settings(lv_event_t * e) {
  // We are about to access the settings screen. Any items that need to be changed before
  // we do so, must be changed here.
  uint8_t charval;
  bool boolval;

  // Speed units dropdown
  charval = prefs.getChar("spdunits"); // 0 = kph, 1 = mph, 2 = m/s
  set_var_spdunits_index((int32_t)charval);

  // Alert radius dropdown
  charval = prefs.getChar("alertrad"); // 0 = 1500m, 1 = 1000m, 2 = 500m
  set_var_alertrad_index((int32_t)charval);

  // Show alt switch
  boolval = prefs.getBool("showalt");
  if (boolval) lv_obj_add_state(objects.sw_show_alt,LV_STATE_CHECKED);
  else lv_obj_clear_state(objects.sw_show_alt,LV_STATE_CHECKED);

  // Show lat/lng switch
  boolval = prefs.getBool("showlatlng");
  if (boolval) lv_obj_add_state(objects.sw_show_lat_long,LV_STATE_CHECKED);
  else lv_obj_clear_state(objects.sw_show_lat_long,LV_STATE_CHECKED);

  // Show heading switch
  boolval = prefs.getBool("showhead");
  if (boolval) lv_obj_add_state(objects.sw_show_heading,LV_STATE_CHECKED);
  else lv_obj_clear_state(objects.sw_show_heading,LV_STATE_CHECKED);

}

void action_exit_settings_screen(lv_event_t * e) {
  // We have exited the settings screen, so we will check if any elements have changed
  // and if they have we will update prefs. This is to reduce the number of writes to
  // flash storage (values not changed aren't re-written pointlessly)

  int8_t sel, saved_sel;
  bool curr, saved;

  Serial.println("Exit settings - checking saved vars");

  sel = lv_dropdown_get_selected(objects.dd_speed_units); // 0 = KPH, 1 = MPH, 2 = M/S
  Serial.printf("speed units curr. selected index is %d\n", sel);
  saved_sel = prefs.getChar("spdunits");
  Serial.printf("speed units saved index is %d\n", saved_sel);
  if (sel != saved_sel) {
    prefs.putChar("spdunits",sel); // Save var in preferences data
    Serial.println("Speed unit setting saved to flash");
  }

  sel = lv_dropdown_get_selected(objects.dd_alert_radius); // 0 = 1500m, 1 = 1000m, 2 = 500m
  saved_sel = prefs.getChar("alertrad");
  if (sel != saved_sel) prefs.putChar("alertrad",sel); // Save var in preferences data

  if (lv_obj_has_state(objects.sw_show_alt, LV_STATE_CHECKED)) curr = true;
  else curr = false;
  saved = prefs.getBool("showalt");
  if (curr != saved) {
    Serial.printf("altitude setting changed to %d, updating stored value\n",curr);
    prefs.putBool("showalt",curr);
  }

  if (lv_obj_has_state(objects.sw_show_lat_long, LV_STATE_CHECKED)) curr = true;
  else curr = false;
  saved = prefs.getBool("showlatlng");
  if (curr != saved) prefs.putBool("showlatlng",curr);

  if (lv_obj_has_state(objects.sw_show_heading, LV_STATE_CHECKED)) curr = true;
  else curr = false;
  saved = prefs.getBool("showhead");
  if (curr != saved) {
    Serial.printf("heading setting changed to %d, updating stored value\n",curr);
    prefs.putBool("showhead",curr);
  }

}

void action_set_waypoint_camera(lv_event_t * e) {
  // Store current waypoint in file "waypoints"
  // Uses currLat & currLong globals
  Serial.println("Camera.");
  // set_waypoint is in Helpers.h
  set_waypoint(currLat,currLong,currDay,currMonth,currYear,currHours,currMinutes, 0); // 0 is camera
}

void action_set_waypoint_address(lv_event_t * e) {
  // Store current waypoint in file "waypoints"
  // Uses currLat & currLong globals
  Serial.println("Address.");
  // set_waypoint is in Helpers.h
  set_waypoint(currLat,currLong,currDay,currMonth,currYear,currHours,currMinutes, 1); // 0 is address
}

void action_set_waypoint_restarea(lv_event_t * e) {
  // Store current waypoint in file "waypoints"
  // Uses currLat & currLong globals
  Serial.println("Rest area.");
  // set_waypoint is in Helpers.h
  set_waypoint(currLat,currLong,currDay,currMonth,currYear,currHours,currMinutes, 2); // 2 is rest area
}

void action_set_waypoint_roadworks(lv_event_t * e) {
  // Store current waypoint in file "waypoints"
  // Uses currLat & currLong globals
  Serial.println("Roadworks.");
  // set_waypoint is in Helpers.h
  set_waypoint(currLat,currLong,currDay,currMonth,currYear,currHours,currMinutes, 3); // 3 is roadworks
}

void action_set_waypoint_interest(lv_event_t * e) {
  // Store current waypoint in file "waypoints"
  // Uses currLat & currLong globals
  Serial.println("Point of interest.");
  // set_waypoint is in Helpers.h
  set_waypoint(currLat,currLong,currDay,currMonth,currYear,currHours,currMinutes, 4); // 4 is point of interest
}

void action_set_waypoint_other(lv_event_t * e) {
  // Store current waypoint in file "waypoints"
  // Uses currLat & currLong globals
  Serial.println("Other.");
  // set_waypoint is in Helpers.h
  set_waypoint(currLat,currLong,currDay,currMonth,currYear,currHours,currMinutes, 5); // 5 is 'other' waypoint
}


void action_delete_waypoint_file(lv_event_t * e) {
  // DELETE THE WAYPOINT FILE!!!
  if (SD.exists("/waypoints.txt")) {
    SD.remove("/waypoints.txt");
    Serial.println("waypoints file has been deleted.");
    reloadWaypointList();
  } else Serial.println("No waypoint file found.");
}

void action_populate_waypoint_list(lv_event_t * e) {
  // Called when waypoint drop down list is drawn.
  // list id is dd_waypoint_list

  reloadWaypointList(); // See Helpers.h

}

void action_edit_waypoint_desc(lv_event_t * e) {
  // Called when user wishes to change the description of the currently
  // selected waypoint

  char buf[110]; // To hold text of selected index

  // First, get the drop down selected index and associated text of dd_waypoint_list.
  // This will correspond to the line in the file that we will need to edit, as long as
  // the content of the selected index is not "Empty waypoint file"
  int currindex = lv_dropdown_get_selected(objects.dd_waypoint_list);
  lv_dropdown_get_selected_str(objects.dd_waypoint_list, buf, 0);

  // If the waypoint list is empty, we need to show the empty list dialog
  // NOTE LVGL hides dialog automatically when 'OK' button is clicked
  if (strcmp(buf,"Empty waypoint file") == 0) lv_obj_remove_flag(objects.ctr_empty_list_msg, LV_OBJ_FLAG_HIDDEN);
  else {
    // Execute the rename
    lv_scr_load(objects.name_entry); // Load the screen
  }

}


void action_entry_done(lv_event_t * e) {
  // Called when the user clicks ENTER on text entry screen
  // At present this is only when a new waypopint description has been entered

  const char * txt = lv_textarea_get_text(objects.kbd_text); // Save pointer to text area
  int currindex = lv_dropdown_get_selected(objects.dd_waypoint_list); // Curr item index

  // What we need to do now is get the line from the waypoint file that corresponds to the
  // current drop down index, and extract the desciption part of the line. We can then compare
  // the new description to the stored, and if they differ we will update.
  char buf[110];
  if (getLineFromWaypoints(currindex, buf)) {
    // Found the line
    char lat[12];
    char lng[12];
    char date[12];
    char time[12];
    char type[12];
    char desc[60];
    tokeniseWaypointString(buf, lat, lng, date, time, type, desc); // We may need all of these later
    // We can now compare 
    Serial.printf("File line %d is %s\n", currindex, buf);
  }

}

// EEZ Studio native variable interface functions

int32_t get_var_spdunits_index() {
    return spdunits_index;
}

void set_var_spdunits_index(int32_t value) {
    spdunits_index = value;
}

int32_t get_var_alertrad_index() {
    return alertrad_index;
}

void set_var_alertrad_index(int32_t value) {
    alertrad_index = value;
}

/* SD CARD FUNCTIONS FOLLOW */

void listDir(fs::FS &fs, const char *dirname, uint8_t levels) {
  Serial.printf("Listing directory: %s\n", dirname);

  File root = fs.open(dirname);
  if (!root) {
    Serial.println("Failed to open directory");
    return;
  }
  if (!root.isDirectory()) {
    Serial.println("Not a directory");
    return;
  }

  File file = root.openNextFile();
  while (file) {
    if (file.isDirectory()) {
      Serial.print("  DIR : ");
      Serial.println(file.name());
      if (levels) {
        listDir(fs, file.path(), levels - 1);
      }
    } else {
      Serial.print("  FILE: ");
      Serial.print(file.name());
      Serial.print("  SIZE: ");
      Serial.println(file.size());
    }
    file = root.openNextFile();
  }
}