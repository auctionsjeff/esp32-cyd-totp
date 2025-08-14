#include "totp_generator.h"

void draw_pin_screen() {
    // Switch to landscape for PIN entry
    tft.setRotation(1);
    tft.fillScreen(TFT_WHITE);
    
    // Title with cleaner font
    tft.setTextColor(TFT_BLACK);
    tft.setTextFont(4);
    tft.setTextSize(1);
    tft.drawCentreString("Enter PIN", 160, 20, 4);
    
    // PIN display area (centered in landscape) - larger for better visibility
    tft.drawRect(100, 55, 120, 50, TFT_BLACK);
    tft.fillRect(101, 56, 118, 48, TFT_WHITE);
    
    // Show entered PIN as asterisks with smaller, more reliable font
    String display_pin = "";
    for (int i = 0; i < entered_pin.length(); i++) {
        display_pin += "*";
    }
    tft.setTextFont(4);
    tft.setTextSize(2);
    tft.drawCentreString(display_pin, 160, 70, 4);
    
    // Draw keypad
    draw_keypad();
}

void draw_settings_screen() {
    // Switch to landscape for settings
    tft.setRotation(1);
    tft.fillScreen(TFT_WHITE);
    
    // Title with better font
    tft.setTextColor(TFT_BLACK);
    tft.setTextFont(4);
    tft.setTextSize(1);
    tft.drawCentreString("Settings", 160, 20, 4);
    
    // Update button labels - show full secret key, location, date, and time
    settings_buttons[0].label = "Secret: " + secret_key;
    settings_buttons[1].label = "Location: " + location_id;
    
    // Get fresh system time and update date variables
    struct timeval tv;
    gettimeofday(&tv, NULL);
    current_time = tv.tv_sec;  // Update our cached time
    
    struct tm *timeinfo = localtime(&current_time);
    current_year = timeinfo->tm_year + 1900;
    current_month = timeinfo->tm_mon + 1;
    current_day = timeinfo->tm_mday;
    
    // Format current date for display
    String date_str = (current_month < 10 ? "0" : "") + String(current_month) + "/" +
                     (current_day < 10 ? "0" : "") + String(current_day) + "/" +
                     String(current_year);
    settings_buttons[2].label = "Date: " + date_str;
    
    // Format current time for display
    time_t now = current_time;
    int hours = (now % 86400) / 3600;
    int minutes = (now % 3600) / 60;
    
    // Convert to 12-hour format for display
    bool display_pm = false;
    int display_hours = hours;
    if (hours == 0) {
        display_hours = 12;  // 12 AM
    } else if (hours > 12) {
        display_hours = hours - 12;
        display_pm = true;
    } else if (hours == 12) {
        display_pm = true;
    }
    
    String time_str = String(display_hours) + ":" + 
                     (minutes < 10 ? "0" : "") + String(minutes) + 
                     (display_pm ? " PM" : " AM");
    settings_buttons[3].label = "Time: " + time_str;
    
    // Draw setting buttons (adjusted for landscape)
    for (int i = 0; i < 6; i++) {
        draw_button(settings_buttons[i]);
    }
}

void draw_secret_confirm_screen() {
    // Switch to landscape for confirmation
    tft.setRotation(1);
    tft.fillScreen(TFT_WHITE);
    
    // Title
    tft.setTextColor(TFT_RED);
    tft.setTextFont(4);
    tft.setTextSize(1);
    tft.drawCentreString("Warning", 160, 20, 4);
    
    // Warning message
    tft.setTextColor(TFT_BLACK);
    tft.setTextFont(2);
    tft.setTextSize(1);
    tft.drawCentreString("Changing secret requires", 160, 60, 2);
    tft.drawCentreString("updates in VolCare.", 160, 80, 2);
    tft.drawCentreString("Are you sure?", 160, 100, 2);
    
    // Draw YES and NO buttons
    for (int i = 0; i < 2; i++) {
        draw_button(secret_confirm_buttons[i]);
    }
}

void draw_secret_display_screen() {
    // Switch to landscape for secret display
    tft.setRotation(1);
    tft.fillScreen(TFT_WHITE);
    
    // Title
    tft.setTextColor(TFT_BLACK);
    tft.setTextFont(4);
    tft.setTextSize(1);
    tft.drawCentreString("New Secret Generated", 160, 20, 4);
    
    // Instructions
    tft.setTextFont(2);
    tft.setTextSize(1);
    tft.drawCentreString("Enter this secret in VolCare:", 160, 50, 2);
    
    // Display the full secret key (large, readable font)
    tft.setTextColor(TFT_BLUE);
    tft.setTextFont(4);
    tft.setTextSize(1);
    
    // Split secret into two lines if too long
    if (new_secret_key.length() > 16) {
        String line1 = new_secret_key.substring(0, 16);
        String line2 = new_secret_key.substring(16);
        tft.drawCentreString(line1, 160, 80, 4);
        tft.drawCentreString(line2, 160, 110, 4);
    } else {
        tft.drawCentreString(new_secret_key, 160, 95, 4);
    }
    
    // Additional instructions
    tft.setTextColor(TFT_BLACK);
    tft.setTextFont(2);
    tft.drawCentreString("Copy this exactly (case sensitive)", 160, 150, 2);
    tft.drawCentreString("Then press the button below:", 160, 170, 2);
    
    // Draw confirmation button
    draw_button(secret_display_buttons[0]);
}

void draw_location_entry_screen() {
    // Switch to landscape for location entry
    tft.setRotation(1);
    tft.fillScreen(TFT_WHITE);
    
    // Title with cleaner font
    tft.setTextColor(TFT_BLACK);
    tft.setTextFont(4);
    tft.setTextSize(1);
    tft.drawCentreString("Enter Location ID", 160, 20, 4);
    
    // Location display area - wider rectangle for more digits
    tft.drawRect(60, 55, 200, 50, TFT_BLACK);
    tft.fillRect(61, 56, 198, 48, TFT_WHITE);
    
    // Show entered location with smaller font, better centered vertically
    tft.setTextFont(4);
    tft.setTextSize(1);
    tft.drawCentreString(entered_location, 160, 72, 4);
    
    // Draw keypad
    draw_keypad();
}

void draw_time_entry_screen() {
    // Switch to landscape for time entry
    tft.setRotation(1);
    tft.fillScreen(TFT_WHITE);
    
    // Title - 5px top margin
    tft.setTextColor(TFT_BLACK);
    tft.setTextFont(4);
    tft.setTextSize(1);
    tft.drawCentreString("Set Time", 160, 5, 4);
    
    // Time display area - moved left and made narrower to fit AM/PM next to it
    tft.drawRect(40, 40, 160, 50, TFT_BLACK);
    tft.fillRect(41, 41, 158, 48, TFT_WHITE);
    
    // Format the entered time as HH:MM (4 digits)
    String formatted_time = "";
    for (int i = 0; i < 4; i++) {
        if (i < entered_time.length()) {
            formatted_time += entered_time[i];
        } else {
            formatted_time += "_";  // Show underscore for empty positions
        }
        if (i == 1) {
            formatted_time += ":";  // Add colon after hours
        }
    }
    
    // Show formatted time - adjusted for narrower input area
    tft.setTextFont(4);
    tft.setTextSize(2);
    tft.drawCentreString(formatted_time, 120, 55, 4);
    
    // Draw AM/PM toggle next to input rectangle
    Button ampm_btn = {210, 40, 70, 50, "AM/PM", -3};
    if (!is_pm) {
        // AM selected - draw AM in blue, PM in black
        tft.drawRect(ampm_btn.x, ampm_btn.y, ampm_btn.w, ampm_btn.h, TFT_BLACK);
        tft.fillRect(ampm_btn.x + 1, ampm_btn.y + 1, ampm_btn.w - 2, ampm_btn.h - 2, TFT_WHITE);
        tft.setTextFont(2);
        tft.setTextColor(TFT_BLUE);
        tft.drawCentreString("AM", ampm_btn.x + ampm_btn.w/2, ampm_btn.y + 10, 2);
        tft.setTextColor(TFT_BLACK);
        tft.drawCentreString("PM", ampm_btn.x + ampm_btn.w/2, ampm_btn.y + 25, 2);
    } else {
        // PM selected - draw PM in blue, AM in black
        tft.drawRect(ampm_btn.x, ampm_btn.y, ampm_btn.w, ampm_btn.h, TFT_BLACK);
        tft.fillRect(ampm_btn.x + 1, ampm_btn.y + 1, ampm_btn.w - 2, ampm_btn.h - 2, TFT_WHITE);
        tft.setTextFont(2);
        tft.setTextColor(TFT_BLACK);
        tft.drawCentreString("AM", ampm_btn.x + ampm_btn.w/2, ampm_btn.y + 10, 2);
        tft.setTextColor(TFT_BLUE);
        tft.drawCentreString("PM", ampm_btn.x + ampm_btn.w/2, ampm_btn.y + 25, 2);
    }
    tft.setTextColor(TFT_BLACK);
    
    // Draw time buttons (numbers, backspace, 0, OK) - skip AM/PM since it's drawn separately
    for (int i = 0; i < 12; i++) {
        Button btn = time_buttons[i];
        
        // Skip AM/PM button since we draw it next to input area
        if (btn.value != -3) {
            draw_button(btn);
        }
    }
}

void draw_date_entry_screen() {
    // Switch to landscape for date entry
    tft.setRotation(1);
    tft.fillScreen(TFT_WHITE);
    
    // Title - 5px top margin
    tft.setTextColor(TFT_BLACK);
    tft.setTextFont(4);
    tft.setTextSize(1);
    tft.drawCentreString("Set Date", 160, 5, 4);
    
    // Three input rectangles for MM/DD/YYYY
    int rect_y = 40;
    int rect_h = 35;
    
    // Month rectangle (MM)
    int month_x = 40, month_w = 60;
    tft.drawRect(month_x, rect_y, month_w, rect_h, TFT_BLACK);
    if (date_field == 0) {
        tft.fillRect(month_x + 1, rect_y + 1, month_w - 2, rect_h - 2, TFT_LIGHTGREY);
    } else {
        tft.fillRect(month_x + 1, rect_y + 1, month_w - 2, rect_h - 2, TFT_WHITE);
    }
    tft.setTextFont(2);
    tft.setTextColor(TFT_BLACK);
    tft.drawCentreString("MM", month_x + month_w/2, rect_y - 20, 2);
    String month_str = (current_month < 10 ? "0" : "") + String(current_month);
    tft.setTextFont(4);
    tft.drawCentreString(month_str, month_x + month_w/2, rect_y + 10, 4);
    
    // Day rectangle (DD)
    int day_x = 110, day_w = 60;
    tft.drawRect(day_x, rect_y, day_w, rect_h, TFT_BLACK);
    if (date_field == 1) {
        tft.fillRect(day_x + 1, rect_y + 1, day_w - 2, rect_h - 2, TFT_LIGHTGREY);
    } else {
        tft.fillRect(day_x + 1, rect_y + 1, day_w - 2, rect_h - 2, TFT_WHITE);
    }
    tft.setTextFont(2);
    tft.setTextColor(TFT_BLACK);
    tft.drawCentreString("DD", day_x + day_w/2, rect_y - 20, 2);
    String day_str = (current_day < 10 ? "0" : "") + String(current_day);
    tft.setTextFont(4);
    tft.drawCentreString(day_str, day_x + day_w/2, rect_y + 10, 4);
    
    // Year rectangle (YYYY)
    int year_x = 180, year_w = 80;
    tft.drawRect(year_x, rect_y, year_w, rect_h, TFT_BLACK);
    if (date_field == 2) {
        tft.fillRect(year_x + 1, rect_y + 1, year_w - 2, rect_h - 2, TFT_LIGHTGREY);
    } else {
        tft.fillRect(year_x + 1, rect_y + 1, year_w - 2, rect_h - 2, TFT_WHITE);
    }
    tft.setTextFont(2);
    tft.setTextColor(TFT_BLACK);
    tft.drawCentreString("YYYY", year_x + year_w/2, rect_y - 20, 2);
    tft.setTextFont(4);
    tft.drawCentreString(String(current_year), year_x + year_w/2, rect_y + 10, 4);
    
    // Show current entry in selected field
    tft.setTextColor(TFT_BLUE);
    tft.setTextFont(2);
    String field_name = (date_field == 0) ? "Month" : (date_field == 1) ? "Day" : "Year";
    String max_val = (date_field == 0) ? "12" : (date_field == 1) ? "31" : "2099";
    tft.drawCentreString("Enter " + field_name + " (max " + max_val + "):", 160, 85, 2);
    
    // Show entered digits
    tft.setTextFont(4);
    tft.setTextSize(1);
    String display_entry = entered_date;
    for (int i = entered_date.length(); i < ((date_field == 2) ? 4 : 2); i++) {
        display_entry += "_";
    }
    tft.drawCentreString(display_entry, 160, 105, 4);
    
    // Draw date buttons
    for (int i = 0; i < 12; i++) {
        draw_button(date_buttons[i]);
    }
}

void update_settings_time_display() {
    // Only update if we're actually on the settings screen
    if (current_state != STATE_SETTINGS) {
        return;
    }
    
    // Get fresh system time (only for time display)
    struct timeval tv;
    gettimeofday(&tv, NULL);
    current_time = tv.tv_sec;
    
    // Format current time for display
    time_t now = current_time;
    int hours = (now % 86400) / 3600;
    int minutes = (now % 3600) / 60;
    
    // Convert to 12-hour format for display
    bool display_pm = false;
    int display_hours = hours;
    if (hours == 0) {
        display_hours = 12;  // 12 AM
    } else if (hours > 12) {
        display_hours = hours - 12;
        display_pm = true;
    } else if (hours == 12) {
        display_pm = true;
    }
    
    String time_str = String(display_hours) + ":" + 
                     (minutes < 10 ? "0" : "") + String(minutes) + 
                     (display_pm ? " PM" : " AM");
    settings_buttons[3].label = "Time: " + time_str;
    
    // Ensure we're in landscape mode
    tft.setRotation(1);
    
    // Only redraw the time button (button 3)
    draw_button(settings_buttons[3]);
}
