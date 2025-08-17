#include "totp_generator.h"

void update_system_datetime() {
    // Convert date and current time to proper timestamp
    struct tm timeinfo;
    timeinfo.tm_year = current_year - 1900;  // years since 1900
    timeinfo.tm_mon = current_month - 1;     // months since January (0-11)
    timeinfo.tm_mday = current_day;          // day of the month (1-31)
    
    // Extract time from current_time (current day's seconds)
    time_t day_seconds = current_time % 86400;
    timeinfo.tm_hour = day_seconds / 3600;
    timeinfo.tm_min = (day_seconds % 3600) / 60;
    timeinfo.tm_sec = day_seconds % 60;
    
    timeinfo.tm_isdst = 0;  // Not daylight saving time
    
    // Convert to timestamp
    time_t new_timestamp = mktime(&timeinfo);
    
    // Set both our variable and system time
    current_time = new_timestamp;
    
    struct timeval tv;
    tv.tv_sec = new_timestamp;
    tv.tv_usec = 0;
    settimeofday(&tv, NULL);
    
    // Also update the RTC
    set_rtc_time(new_timestamp);
    
    Serial.printf("System date+time updated to: %02d/%02d/%04d %02d:%02d:%02d\n", 
                  current_month, current_day, current_year,
                  timeinfo.tm_hour, timeinfo.tm_min, timeinfo.tm_sec);
}

void handle_pin_input(int x, int y) {
    Serial.printf("PIN input at: %d, %d\n", x, y);
    
    // Reset timeout timer on any activity
    pin_entry_start_time = millis();
    
    // Check keypad buttons
    for (int i = 0; i < 12; i++) {
        Button btn = keypad_buttons[i];
        Serial.printf("Checking button %d: (%d,%d) %dx%d\n", i, btn.x, btn.y, btn.w, btn.h);
        
        if (point_in_rect(x, y, btn.x, btn.y, btn.w, btn.h)) {
            Serial.printf("Button %d pressed: %s\n", i, btn.label.c_str());
            
            // Visual feedback
            draw_button(btn, true);
            delay(100);
            draw_button(btn, false);
            
            if (btn.value >= 0 && btn.value <= 9) {
                // Number button
                if (entered_pin.length() < 4) {
                    entered_pin += String(btn.value);
                    Serial.printf("PIN now: %s\n", entered_pin.c_str());
                }
            } else if (btn.value == -1) {
                // Clear button
                entered_pin = "";
                Serial.println("PIN cleared");
            } else if (btn.value == -2) {
                // OK button
                Serial.printf("Checking PIN: '%s' vs '%s'\n", entered_pin.c_str(), correct_pin.c_str());
                if (entered_pin == correct_pin) {
                    Serial.println("PIN correct - going to settings");
                    current_state = STATE_SETTINGS;
                    draw_settings_screen();
                } else {
                    // Wrong PIN
                    Serial.println("PIN wrong");
                    entered_pin = "";
                    tft.setTextColor(TFT_RED);
                    tft.setTextFont(2);
                    tft.drawCentreString("Wrong PIN!", 160, 50, 2);
                    delay(1000);
                    tft.fillRect(0, 50, 320, 20, TFT_WHITE);
                }
            }
            
            // Update PIN display
            if (current_state == STATE_PIN_ENTRY) {
                // Ensure we're in landscape mode for PIN display
                tft.setRotation(1);
                // Clear the larger input area
                tft.fillRect(101, 56, 118, 48, TFT_WHITE);
                String display_pin = "";
                for (int i = 0; i < entered_pin.length(); i++) {
                    display_pin += "*";
                }
                tft.setTextColor(TFT_BLACK);
                tft.setTextFont(4);
                tft.setTextSize(2);
                tft.drawCentreString(display_pin, 160, 70, 4);
            }
            break;
        }
    }
}

void handle_settings_input(int x, int y) {
    for (int i = 0; i < 6; i++) {
        Button btn = settings_buttons[i];
        if (point_in_rect(x, y, btn.x, btn.y, btn.w, btn.h)) {
            draw_button(btn, true);
            delay(100);
            draw_button(btn, false);
            
            if (i == 0) {
                // Secret key - show confirmation screen
                current_state = STATE_SECRET_CONFIRM;
                draw_secret_confirm_screen();
                return;
            } else if (i == 1) {
                // Location ID - go to location entry screen
                entered_location = location_id;  // Pre-fill with current value
                current_state = STATE_LOCATION_ENTRY;
                draw_location_entry_screen();
                return;
            } else if (i == 2) {
                // Date setting - go to date entry screen
                date_field = 0;  // Start with month field
                entered_date = "";  // Clear any previous entry
                current_state = STATE_DATE_ENTRY;
                draw_date_entry_screen();
                return;
            } else if (i == 3) {
                // Time setting - go to time entry screen
                entered_time = "";  // Clear any previous entry
                is_pm = false;  // Default to AM
                current_state = STATE_TIME_ENTRY;
                draw_time_entry_screen();
                return;
            } else if (i == 4) {
                // Save button
                save_settings();
                
                // Return to portrait mode and main screen
                tft.setRotation(0);
                current_state = STATE_MAIN;
                draw_main_screen();
                update_totp_display();
                return;
            } else if (i == 5) {
                // Cancel button - return without saving
                Serial.println("Settings cancelled - returning to main screen");
                
                // Return to portrait mode and main screen without saving
                tft.setRotation(0);
                current_state = STATE_MAIN;
                draw_main_screen();
                update_totp_display();
                return;
            }
            
            // Refresh settings screen
            draw_settings_screen();
            break;
        }
    }
}

void handle_location_input(int x, int y) {
    Serial.printf("Location input at: %d, %d\n", x, y);
    
    // Check keypad buttons
    for (int i = 0; i < 12; i++) {
        Button btn = keypad_buttons[i];
        
        if (point_in_rect(x, y, btn.x, btn.y, btn.w, btn.h)) {
            Serial.printf("Button %d pressed: %s\n", i, btn.label.c_str());
            
            // Visual feedback
            draw_button(btn, true);
            delay(100);
            draw_button(btn, false);
            
            if (btn.value >= 0 && btn.value <= 9) {
                // Number button - add to location (allow longer than PIN)
                if (entered_location.length() < 10) {  // Allow up to 10 digits for location
                    entered_location += String(btn.value);
                    Serial.printf("Location now: %s\n", entered_location.c_str());
                }
            } else if (btn.value == -1) {
                // Clear button
                entered_location = "";
                Serial.println("Location cleared");
            } else if (btn.value == -2) {
                // OK button - save location and return to settings
                Serial.printf("Saving location: '%s'\n", entered_location.c_str());
                if (entered_location.length() > 0) {
                    location_id = entered_location;
                    entered_location = "";  // Clear for next time
                    current_state = STATE_SETTINGS;
                    draw_settings_screen();
                } else {
                    // Show error message for empty location
                    tft.setTextColor(TFT_RED);
                    tft.setTextFont(2);
                    tft.drawCentreString("Enter a location!", 160, 50, 2);
                    delay(1000);
                    tft.fillRect(0, 50, 320, 20, TFT_WHITE);
                }
            }
            
            // Update location display
            if (current_state == STATE_LOCATION_ENTRY) {
                // Ensure we're in landscape mode
                tft.setRotation(1);
                // Clear the wider input area
                tft.fillRect(61, 56, 198, 48, TFT_WHITE);
                tft.setTextColor(TFT_BLACK);
                tft.setTextFont(4);
                tft.setTextSize(1);
                tft.drawCentreString(entered_location, 160, 72, 4);
            }
            break;
        }
    }
}

void handle_time_input(int x, int y) {
    Serial.printf("Time input at: %d, %d\n", x, y);
    
    // Check time buttons (now 13 buttons including AM/PM)
    for (int i = 0; i < 13; i++) {
        Button btn = time_buttons[i];
        
        if (point_in_rect(x, y, btn.x, btn.y, btn.w, btn.h)) {
            Serial.printf("Time button pressed: %s\n", btn.label.c_str());
            
            // Visual feedback
            draw_button(btn, true);
            delay(100);
            
            if (btn.value >= 0 && btn.value <= 9) {
                // Number button - add to time (max 4 digits for HHMM)
                if (entered_time.length() < 4) {
                    entered_time += String(btn.value);
                    Serial.printf("Time now: %s\n", entered_time.c_str());
                }
            } else if (btn.value == -1) {
                // Backspace button - remove last digit
                if (entered_time.length() > 0) {
                    entered_time.remove(entered_time.length() - 1);
                    Serial.printf("Time after backspace: %s\n", entered_time.c_str());
                }
            } else if (btn.value == -3) {
                // AM/PM toggle button
                is_pm = !is_pm;
                Serial.printf("%s selected\n", is_pm ? "PM" : "AM");
            } else if (btn.value == -2) {
                // OK button - convert time and return to settings
                Serial.printf("OK button pressed, entered_time: '%s', length: %d\n", entered_time.c_str(), entered_time.length());
                if (entered_time.length() == 4) {
                    // Parse the time (HHMM format)
                    int hours = entered_time.substring(0, 2).toInt();
                    int minutes = entered_time.substring(2, 4).toInt();
                    
                    Serial.printf("Parsed time: hours=%d, minutes=%d\n", hours, minutes);
                    
                    // Validate time - allow hours 1-12 for 12-hour format
                    if (hours >= 1 && hours <= 12 && minutes < 60) {
                        // Convert to 24-hour format
                        if (!is_pm && hours == 12) {
                            hours = 0;  // 12 AM is 00:00
                        } else if (is_pm && hours != 12) {
                            hours += 12;  // PM hours (except 12 PM)
                        }
                        
                        // Calculate seconds since midnight (set seconds to 0)
                        time_t new_time = hours * 3600 + minutes * 60;
                        
                        // Update current_time to today at this time
                        current_time = (current_time / 86400) * 86400 + new_time;
                        
                        // Update system date+time
                        update_system_datetime();
                        
                        Serial.printf("Time set to %02d:%02d:00 and ESP32 system time updated\n", hours, minutes);
                        
                        // Clear entered time for next use
                        entered_time = "";
                        is_pm = false;
                        
                        // Return to settings
                        current_state = STATE_SETTINGS;
                        draw_settings_screen();
                    } else {
                        // Invalid time
                        Serial.printf("Invalid time: hours=%d, minutes=%d\n", hours, minutes);
                        tft.setRotation(1);
                        tft.setTextColor(TFT_RED);
                        tft.setTextFont(2);
                        tft.drawCentreString("Invalid time!", 160, 30, 2);
                        delay(1500);
                        draw_time_entry_screen();
                    }
                } else {
                    // Not enough digits
                    Serial.printf("Not enough digits: length=%d\n", entered_time.length());
                    tft.setRotation(1);
                    tft.setTextColor(TFT_RED);
                    tft.setTextFont(2);
                    tft.drawCentreString("Enter 4 digits!", 160, 30, 2);
                    delay(1500);
                    draw_time_entry_screen();
                }
            }
            
            // Update time display if still on time entry screen
            if (current_state == STATE_TIME_ENTRY) {
                draw_time_entry_screen();
            }
            break;
        }
    }
}

void handle_date_input(int x, int y) {
    Serial.printf("Date input at: %d, %d\n", x, y);
    
    // Check if user clicked on one of the date field rectangles to switch fields
    // Month rectangle (MM)
    if (point_in_rect(x, y, 40, 40, 60, 35)) {
        if (date_field != 0) {
            date_field = 0;
            entered_date = "";
            draw_date_entry_screen();
            return;
        }
    }
    // Day rectangle (DD)  
    else if (point_in_rect(x, y, 110, 40, 60, 35)) {
        if (date_field != 1) {
            date_field = 1;
            entered_date = "";
            draw_date_entry_screen();
            return;
        }
    }
    // Year rectangle (YYYY)
    else if (point_in_rect(x, y, 180, 40, 80, 35)) {
        if (date_field != 2) {
            date_field = 2;
            entered_date = "";
            draw_date_entry_screen();
            return;
        }
    }
    
    // Check date buttons
    for (int i = 0; i < 12; i++) {
        Button btn = date_buttons[i];
        
        if (point_in_rect(x, y, btn.x, btn.y, btn.w, btn.h)) {
            Serial.printf("Date button pressed: %s\n", btn.label.c_str());
            
            // Visual feedback
            draw_button(btn, true);
            delay(100);
            draw_button(btn, false);
            
            if (btn.value >= 0 && btn.value <= 9) {
                // Number button - add to current field
                int max_digits = (date_field == 2) ? 4 : 2;  // Year=4 digits, month/day=2 digits
                if (entered_date.length() < max_digits) {
                    entered_date += String(btn.value);
                    Serial.printf("Date field %d now: %s\n", date_field, entered_date.c_str());
                }
            } else if (btn.value == -1) {
                // Backspace button - remove last digit
                if (entered_date.length() > 0) {
                    entered_date.remove(entered_date.length() - 1);
                    Serial.printf("Date field %d after backspace: %s\n", date_field, entered_date.c_str());
                }
            } else if (btn.value == -2) {
                // OK button - validate and move to next field or save
                if (date_field == 0) {
                    // Month field
                    if (entered_date.length() > 0) {
                        int month = entered_date.toInt();
                        if (month >= 1 && month <= 12) {
                            current_month = month;
                            date_field = 1;  // Move to day
                            entered_date = "";
                        } else {
                            // Invalid month
                            tft.setRotation(1);
                            tft.setTextColor(TFT_RED);
                            tft.setTextFont(2);
                            tft.drawCentreString("Invalid month (1-12)!", 160, 30, 2);
                            delay(1500);
                        }
                    }
                } else if (date_field == 1) {
                    // Day field
                    if (entered_date.length() > 0) {
                        int day = entered_date.toInt();
                        if (day >= 1 && day <= 31) {  // Basic validation
                            current_day = day;
                            date_field = 2;  // Move to year
                            entered_date = "";
                        } else {
                            // Invalid day
                            tft.setRotation(1);
                            tft.setTextColor(TFT_RED);
                            tft.setTextFont(2);
                            tft.drawCentreString("Invalid day (1-31)!", 160, 30, 2);
                            delay(1500);
                        }
                    }
                } else if (date_field == 2) {
                    // Year field - complete date entry
                    if (entered_date.length() == 4) {
                        int year = entered_date.toInt();
                        if (year >= 2020 && year <= 2099) {
                            current_year = year;
                            
                            // Update system date+time
                            update_system_datetime();
                            
                            Serial.printf("Date set to %02d/%02d/%04d\n", current_month, current_day, current_year);
                            
                            // Clear and return to settings
                            entered_date = "";
                            date_field = 0;
                            current_state = STATE_SETTINGS;
                            draw_settings_screen();
                        } else {
                            // Invalid year
                            tft.setRotation(1);
                            tft.setTextColor(TFT_RED);
                            tft.setTextFont(2);
                            tft.drawCentreString("Invalid year (2020-2099)!", 160, 30, 2);
                            delay(1500);
                        }
                    } else {
                        // Not enough digits
                        tft.setRotation(1);
                        tft.setTextColor(TFT_RED);
                        tft.setTextFont(2);
                        tft.drawCentreString("Enter 4 digits for year!", 160, 30, 2);
                        delay(1500);
                    }
                }
            }
            
            // Update date display if still on date entry screen
            if (current_state == STATE_DATE_ENTRY) {
                draw_date_entry_screen();
            }
            break;
        }
    }
}
