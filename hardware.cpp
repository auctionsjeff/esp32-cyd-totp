#include "totp_generator.h"

// Global hardware objects
TFT_eSPI tft = TFT_eSPI();
SPIClass touchSPI = SPIClass(VSPI);
XPT2046_Touchscreen touch(XPT2046_CS, XPT2046_IRQ);
Preferences preferences;
QRcode_eSPI qrcode(&tft);
RTC_DS3231 rtc;

void setup_display() {
    tft.init();
    tft.setRotation(0); // Portrait orientation for main screens
    tft.fillScreen(TFT_WHITE);
}

void setup_touch() {
    touchSPI.begin(XPT2046_CLK, XPT2046_MISO, XPT2046_MOSI, XPT2046_CS);
    touch.begin(touchSPI);
    touch.setRotation(0); // Match display rotation
}

void setup_rtc() {
    // Initialize I2C with custom pins: SDA=27, SCL=22
    Serial.println("Initializing I2C on pins SDA=27, SCL=22...");
    Wire.begin(27, 22);
    Wire.setClock(100000); // Set to 100kHz for better compatibility
    
    Serial.println("Attempting to connect to DS3231 RTC...");
    if (!rtc.begin()) {
        Serial.println("ERROR: RTC not found! Please check:");
        Serial.println("- RTC module is connected");
        Serial.println("- VCC to 3.3V, GND to GND");
        Serial.println("- SDA to IO27, SCL to IO22");
        Serial.println("- RTC module has backup battery");
        return;
    }
    
    Serial.println("RTC found and connected!");
    
    DateTime now = rtc.now();
    Serial.printf("RTC reports time: %04d-%02d-%02d %02d:%02d:%02d\n", 
                  now.year(), now.month(), now.day(), 
                  now.hour(), now.minute(), now.second());
    
    // Check if RTC time is valid (between 2020 and 2050)
    bool rtc_time_invalid = (now.year() < 2020 || now.year() > 2050);
    
    if (rtc.lostPower() || rtc_time_invalid) {
        if (rtc.lostPower()) {
            Serial.println("RTC lost power, setting time to compile time");
        } else {
            Serial.println("RTC time invalid, setting time to compile time");
        }
        rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
        
        // Read back the corrected time
        now = rtc.now();
        Serial.printf("RTC time corrected to: %04d-%02d-%02d %02d:%02d:%02d\n", 
                      now.year(), now.month(), now.day(), 
                      now.hour(), now.minute(), now.second());
    }
    
    // Synchronize ESP32 system time with RTC
    time_t rtc_time = now.unixtime();
    struct timeval tv;
    tv.tv_sec = rtc_time;
    tv.tv_usec = 0;
    settimeofday(&tv, NULL);
    
    // Verify system time was set
    struct timeval verify_tv;
    gettimeofday(&verify_tv, NULL);
    struct tm *timeinfo = localtime(&verify_tv.tv_sec);
    Serial.printf("System date+time updated to: %02d/%02d/%04d %02d:%02d:%02d\n",
                  timeinfo->tm_mon + 1, timeinfo->tm_mday, timeinfo->tm_year + 1900,
                  timeinfo->tm_hour, timeinfo->tm_min, timeinfo->tm_sec);
    
    Serial.println("RTC initialized successfully");
}

time_t get_rtc_time() {
    if (!rtc.begin()) {
        // RTC not available, fall back to system time
        struct timeval tv;
        gettimeofday(&tv, NULL);
        return tv.tv_sec;
    }
    DateTime now = rtc.now();
    return now.unixtime();
}

void set_rtc_time(time_t timestamp) {
    rtc.adjust(DateTime(timestamp));
    Serial.println("RTC time updated");
    
    // Also update ESP32 system time
    struct timeval tv;
    tv.tv_sec = timestamp;
    tv.tv_usec = 0;
    settimeofday(&tv, NULL);
    
    // Verify system time was set
    struct timeval verify_tv;
    gettimeofday(&verify_tv, NULL);
    struct tm *timeinfo = localtime(&verify_tv.tv_sec);
    Serial.printf("System date+time updated to: %02d/%02d/%04d %02d:%02d:%02d\n",
                  timeinfo->tm_mon + 1, timeinfo->tm_mday, timeinfo->tm_year + 1900,
                  timeinfo->tm_hour, timeinfo->tm_min, timeinfo->tm_sec);
}

void sync_system_time_with_rtc() {
    if (!rtc.begin()) {
        return; // RTC not available
    }
    
    DateTime now = rtc.now();
    time_t rtc_time = now.unixtime();
    
    struct timeval tv;
    tv.tv_sec = rtc_time;
    tv.tv_usec = 0;
    settimeofday(&tv, NULL);
}
