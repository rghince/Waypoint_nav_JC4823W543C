// Helper functions put here to keep main project file tidier

Preferences prefs; // Stored data eg settings

char getCharFromPrefs(char *name, char def_val) {
  // Get named char from prefs if exists. If it does not exist, create
  // it and set to default value supplied.

  uint8_t val = def_val; // Set to default now

  if (prefs.isKey(name)) {
    val = prefs.getChar(name); // 0 = kph, 1 = mph, 2 = m/s
  } else prefs.putChar(name, val);

  return val; // Might be the default

}

char getBoolFromPrefs(char *name, bool def_val) {
  // Get named char from prefs if exists. If it does not exist, create
  // it and set to default value supplied.

  bool val = def_val; // Set to default now

  if (prefs.isKey(name)) {
    val = prefs.getBool(name); // 0 = kph, 1 = mph, 2 = m/s
  } else prefs.putBool(name, val);

  return val; // Might be the default

}

void setObjVisibility(lv_obj_t * obj, bool visible) {
  // Easy way to change visibility of an object without all the confusing nonesense!
  if (visible == true) lv_obj_clear_flag(obj,LV_OBJ_FLAG_HIDDEN);
  else lv_obj_add_flag(obj,LV_OBJ_FLAG_HIDDEN);
}

void getPrefs(void) {
  // Get values from prefs (or set if they don't exist) and initialise all UI
  // elements accordingly. Note that anything on the settings screen will have its
  // state set in action_access_scrn_settings() prior to being shown, so we are only
  // concerned with main screen elements here.

  // Get speed units from prefs
  uint8_t spdunits =getCharFromPrefs("spdunits",0);
  
  if (spdunits == 0) {
    lv_label_set_text(objects.lbl_speed_units,"KPH");
    Serial.println("Speed units set to KPH");
  } else if (spdunits == 1) {
    lv_label_set_text(objects.lbl_speed_units,"MPH");
    Serial.println("Speed units set to MPH");
  } else {
    lv_label_set_text(objects.lbl_speed_units,"M/S");
    Serial.println("Speed units set to M/S");
  }

  // Get show alt. status from prefs
  bool showalt = getBoolFromPrefs("showalt",true);
  if (showalt == true) {
    Serial.println("Altitude display ON");
    setObjVisibility(objects.altitude_display, true);
  } else {
    Serial.println("Altitude display OFF");
    setObjVisibility(objects.altitude_display, false);
  }

  // Get show alt. status from prefs
  bool showlatlng = getBoolFromPrefs("showlatlng", true);
  if (showlatlng) {
    Serial.println("Lat/long display ON");
    setObjVisibility(objects.coords_display, true);
  } else {
    Serial.println("Lat/long display OFF");
    setObjVisibility(objects.coords_display, false);
  }

  // Get heading status from prefs
  bool showhead = getBoolFromPrefs("showhead", true);
  if (showhead) {
    Serial.println("Heading display ON");
    setObjVisibility(objects.heading_display, true);
  } else {
    Serial.println("Heading display OFF");
    setObjVisibility(objects.heading_display, false);
  }

}

void set_waypoint(float lat, float lng, uint8_t d, uint8_t m, uint16_t y, uint8_t hr, uint8_t min, uint8_t type) {
  // General set waypoint routine.
  // File is created if nonexistent.

  File f;
  char typestr[20];

  switch (type) {
    case 0 :  strcpy(typestr,"camera");
              break;
    case 1 :  strcpy(typestr,"address");
              break;
    case 2 :  strcpy(typestr,"restarea");
              break;
    case 3 :  strcpy(typestr,"roadworks");
              break;
    case 4 :  strcpy(typestr,"interest");
              break;
    case 5 :  strcpy(typestr,"other");
              break;
  }

  // Every line must be complete even if there is currently no description - so we add 'none'
  if (f = SD.open("/waypoints.txt", FILE_APPEND)) { // <- contrary to Arduino docs, FILE_WRITE does not work here!
    Serial.printf("Added waypoint : %f,%f,%02d/%02d/%02d,%02d:%02d,%s,\n", lat, lng, d, m, y, hr, min, typestr);
    f.printf("%f,%f,%02d/%02d/%02d,%02d:%02d,%s,none\n", lat, lng, d, m, y, hr, min, typestr);
    f.close();
  }  

}

uint8_t findSubToken(char * source, uint8_t srcptr, char * target, char terminator) {
  // Shifts characters from source to target starting at position srcptr until terminator char is found.
  // Returns position in source following the terminator position

  uint8_t tgt_pos = 0;

  while (source[srcptr] != terminator) {
    target[tgt_pos++] = source[srcptr++];
  }
  target[tgt_pos] = '\0';
  
  return srcptr + 1;

}

void tokeniseWaypointString(char * str, char * lat, char * lng, char * date, char * time, char * type, char * desc) {
  // Split a stored waypoint string into its individual parts

  float flat, flng;
  uint8_t pos = 0;

  // Use a sub-function to avoid repeating code, saves space
  pos = findSubToken(str,0,lat,',');
  pos = findSubToken(str,pos,lng,',');
  pos = findSubToken(str,pos,date,',');
  pos = findSubToken(str,pos,time,',');
  pos = findSubToken(str,pos,type,',');
  pos = findSubToken(str,pos,desc,'\0');

  Serial.printf("(%0.2f,%0.2f) %s @ %s; [%s] - %s\n", flat, flng, date, time, type, desc);

}

void reloadWaypointList(void) {
  
  File f;
  char c;
  char buf[110]; // Line read from file
  buf[0] = '\0';
  uint8_t bufptr = 0;
  uint8_t added = 0;
  // String objects for tokenisation purposes
  char lat[12];
  char lng[12];
  char date[12];
  char time[12];
  char type[12];
  char desc[60];
  float flat, flng;

  // Clear drop down list
  lv_dropdown_clear_options(objects.dd_waypoint_list);

  // List cleared, repopulate from file (this is done when the file management
  // screen is accessed or the usere updates one of the values later)
  
  // We need to get each string from the waypoint file and reformat it into something
  // a little more presentable for our drop down list
  if (f = SD.open("/waypoints.txt", FILE_READ)) { // <- contrary to Arduino docs, FILE_WRITE does not work here!
    while (f.available()) {
      c = f.read();
      if (c == 13) {
      } else if (c == 10) {
        // Get individual tokens 
        tokeniseWaypointString(buf, lat, lng, date, time, type, desc);
        // Convert string values to float equivalents
        flat = strtof(lat,NULL);
        flng = strtof(lng,NULL);
        // Create the 'presentable' string for the drop down; we can re-use our buffer for this
        sprintf(buf,"(%0.2f,%0.2f) %s @ %s; [%s] - %s", flat, flng, date, time, type, desc);
        // Add the reformatted string to the list
        lv_dropdown_add_option(objects.dd_waypoint_list, buf, added); // Add to end of list       
        bufptr = 0;
        buf[bufptr] = '\0';
        added++;
      } else {
        buf[bufptr++] = c;
        buf[bufptr] = '\0';
      }
    }
    f.close();
  } else added = 0; // We arrive here when we cannot open file (nonexistent)  

  if (added == 0) {
    lv_dropdown_add_option(objects.dd_waypoint_list, "Empty waypoint file",0);
    lv_dropdown_set_selected(objects.dd_waypoint_list, 0);
  }

}

bool getLineFromWaypoints(uint16_t line_no, char * line) {
  // Get requested line from waypoint file
  // Returns false on error or true otherwise

  File f;
  char c;
  uint8_t strptr = 0;
  uint8_t found = 0;
  
  // We need to get each string from the waypoint file until we reach the index requested
  if (f = SD.open("/waypoints.txt", FILE_READ)) {
    while (f.available()) {
      c = f.read();
      if (c == 13) {
      } else if (c == 10) {
        if (found == line_no) { // This is the line we want
          f.close();;
          return true;
        } else { 
          strptr = 0;
          line[strptr] = '\0';
          found++;
        }
      } else {
        line[strptr++] = c;
        line[strptr] = '\0';
      }
    }
    f.close();
  }

  return false; // Index wasn't found in the file

}