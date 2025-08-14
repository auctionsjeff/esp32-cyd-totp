#include "totp_generator.h"

// State variables
UIState current_state = STATE_MAIN;
String entered_pin = "";
String correct_pin = "0000";
String entered_location = "";
String entered_time = "";
String entered_date = "";
bool is_pm = false;
int cursor_pos = 0;
int date_field = 0;  // 0=month, 1=day, 2=year
int current_month = 1, current_day = 1, current_year = 2022;

// Configuration variables
String base_url = "https://volcare-staging.laravel.cloud/scan-qr";
String secret_key = ""; // Default TOTP secret (Base32)
String new_secret_key = ""; // Temporary storage for new secret
String location_id = "123";

// Time variables
unsigned long last_update = 0;
time_t current_time = 1640995200; // Default time (Jan 1, 2022)

// PIN timeout variables
unsigned long pin_entry_start_time = 0;
const unsigned long PIN_TIMEOUT_MS = 3000; // 3 seconds timeout

// Button layout for numeric keypad (landscape layout)
Button keypad_buttons[] = {
    {40, 110, 50, 35, "1", 1}, {100, 110, 50, 35, "2", 2}, {160, 110, 50, 35, "3", 3},
    {40, 150, 50, 35, "4", 4}, {100, 150, 50, 35, "5", 5}, {160, 150, 50, 35, "6", 6},
    {40, 190, 50, 35, "7", 7}, {100, 190, 50, 35, "8", 8}, {160, 190, 50, 35, "9", 9},
    {220, 110, 60, 35, "CLR", -1}, {220, 150, 60, 35, "0", 0}, {220, 190, 60, 35, "OK", -2}
};

// Settings screen buttons (landscape layout)
Button settings_buttons[] = {
    {20, 60, 280, 30, "Secret: " + secret_key.substring(0, 8) + "...", 1},
    {20, 100, 280, 30, "Location: " + location_id, 2},
    {20, 140, 135, 30, "Date: 01/01/2022", 3},  // Left half for date
    {165, 140, 135, 30, "Time: 12:00 AM", 4},   // Right half for time
    {80, 180, 80, 40, "SAVE", 99},              // Save button (left side)
    {160, 180, 80, 40, "CANCEL", 98}            // Cancel button (right side)
};

// Secret confirmation screen buttons (landscape layout)
Button secret_confirm_buttons[] = {
    {50, 120, 80, 40, "YES", 1},
    {190, 120, 80, 40, "NO", 0}
};

// Secret display screen buttons (landscape layout)
Button secret_display_buttons[] = {
    {80, 200, 160, 40, "I have entered this", 1}
};

// Time entry buttons - number pad plus backspace, 0, OK vertically stacked
Button time_buttons[] = {
    // Number buttons 1-9 (3x3 grid)
    {40, 95, 50, 35, "1", 1}, {100, 95, 50, 35, "2", 2}, {160, 95, 50, 35, "3", 3},
    {40, 135, 50, 35, "4", 4}, {100, 135, 50, 35, "5", 5}, {160, 135, 50, 35, "6", 6},
    {40, 175, 50, 35, "7", 7}, {100, 175, 50, 35, "8", 8}, {160, 175, 50, 35, "9", 9},
    // Right column: backspace, 0, OK stacked vertically
    {220, 95, 60, 35, "<-", -1},   // Backspace where AM/PM was
    {220, 135, 60, 35, "0", 0},   // 0 key under backspace  
    {220, 175, 60, 35, "OK", -2}, // OK button at bottom
    // AM/PM toggle (handled separately in drawing code, but needs to be in touch handler)
    {210, 40, 70, 50, "AM/PM", -3}
};

// Date entry buttons - number pad plus OK
Button date_buttons[] = {
    // Number buttons 1-9 (3x3 grid)
    {40, 135, 50, 35, "1", 1}, {100, 135, 50, 35, "2", 2}, {160, 135, 50, 35, "3", 3},
    {40, 175, 50, 35, "4", 4}, {100, 175, 50, 35, "5", 5}, {160, 175, 50, 35, "6", 6},
    {40, 215, 50, 35, "7", 7}, {100, 215, 50, 35, "8", 8}, {160, 215, 50, 35, "9", 9},
    // Right column: backspace, 0, OK
    {220, 135, 60, 35, "<-", -1},   // Backspace
    {220, 175, 60, 35, "0", 0},     // 0 key
    {220, 215, 60, 35, "OK", -2}    // OK button
};

void save_settings() {
    preferences.putString("secret_key", secret_key);
    preferences.putString("location_id", location_id);
    preferences.putULong64("current_time", current_time);
    Serial.println("Settings saved to NVS");
    
    // Visual feedback
    tft.setTextColor(TFT_GREEN);
    tft.setTextFont(2);
    tft.drawCentreString("Settings Saved!", 160, 220, 2);
    delay(1000);
}

void load_settings() {
    secret_key = preferences.getString("secret_key", "");
    location_id = preferences.getString("location_id", "123");
    current_time = preferences.getULong64("current_time", 1640995200);
    
    // Initialize date variables from current_time
    struct tm *timeinfo = localtime(&current_time);
    current_year = timeinfo->tm_year + 1900;
    current_month = timeinfo->tm_mon + 1;
    current_day = timeinfo->tm_mday;
    
    Serial.printf("Settings loaded from NVS - Date: %02d/%02d/%04d\n", 
                  current_month, current_day, current_year);
}
