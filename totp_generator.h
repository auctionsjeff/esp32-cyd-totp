#ifndef TOTP_GENERATOR_H
#define TOTP_GENERATOR_H

#include <TFT_eSPI.h>
#include <XPT2046_Touchscreen.h>
#include <Preferences.h>
#include <qrcode_espi.h>
#include <mbedtls/md.h>
#include <mbedtls/base64.h>
#include <time.h>
#include <sys/time.h>
#include <Wire.h>
#include <RTClib.h>

// CYD Pin definitions
#define XPT2046_IRQ 36
#define XPT2046_MOSI 32
#define XPT2046_MISO 39
#define XPT2046_CLK 25
#define XPT2046_CS 33

// Display configuration
#define SCREEN_WIDTH 240
#define SCREEN_HEIGHT 320
#define TEXT_HEIGHT 70      // Height needed for TOTP text
#define TEXT_Y_START 240    // Start text at Y=240 (80px from bottom)
#define QR_AREA_HEIGHT 230  // QR gets Y=5 to Y=235 (230px)
#define QR_Y_START 5        // QR starts at Y=5

// Touch calibration for CYD - from RandomNerd tutorial
#define TOUCH_MIN_X 200
#define TOUCH_MAX_X 3700
#define TOUCH_MIN_Y 240  
#define TOUCH_MAX_Y 3800

// TOTP configuration
#define TOTP_INTERVAL 30
#define TOTP_DIGITS 4

// UI States
enum UIState {
    STATE_MAIN,
    STATE_PIN_ENTRY,
    STATE_SETTINGS,
    STATE_SECRET_CONFIRM,
    STATE_SECRET_DISPLAY,
    STATE_LOCATION_ENTRY,
    STATE_TIME_ENTRY,
    STATE_DATE_ENTRY
};

// Button structure
struct Button {
    int x, y, w, h;
    String label;
    int value; // -1 for special buttons
};

// Global variables
extern TFT_eSPI tft;
extern SPIClass touchSPI;
extern XPT2046_Touchscreen touch;
extern Preferences preferences;
extern QRcode_eSPI qrcode;
extern RTC_DS3231 rtc;

// State variables
extern UIState current_state;
extern String entered_pin;
extern String correct_pin;
extern String entered_location;
extern String entered_time;
extern String entered_date;
extern bool is_pm;
extern int cursor_pos;
extern int date_field;  // 0=month, 1=day, 2=year
extern int current_month, current_day, current_year;

// Configuration variables
extern String base_url;
extern String secret_key;
extern String new_secret_key;
extern String location_id;

// Time variables
extern unsigned long last_update;
extern time_t current_time;

// PIN timeout variables
extern unsigned long pin_entry_start_time;
extern const unsigned long PIN_TIMEOUT_MS;

// Button arrays
extern Button keypad_buttons[];
extern Button settings_buttons[];
extern Button secret_confirm_buttons[];
extern Button secret_display_buttons[];
extern Button time_buttons[];
extern Button date_buttons[];

// Include all module headers
#include "hardware.h"
#include "display.h"
#include "touch_handler.h"
#include "totp_crypto.h"
#include "storage.h"
#include "ui_screens.h"

#endif
