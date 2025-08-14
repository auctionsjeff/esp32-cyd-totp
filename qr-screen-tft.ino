#include "totp_generator.h"

void setup() {
    Serial.begin(115200);
    
    // Initialize preferences
    preferences.begin("totp_config", false);
    
    // Load saved settings
    load_settings();
    
    // Setup hardware
    setup_display();
    setup_touch();
    
    // Initialize QRcode_eSPI with custom positioning
    // Use our modified init(offsetX, offsetY, width, height) method
    int qr_x = 2;
    int qr_y = QR_Y_START;
    qrcode.init(qr_x, qr_y, SCREEN_WIDTH, QR_AREA_HEIGHT);
    
    Serial.println("QR area: " + String(SCREEN_WIDTH) + "x" + String(QR_AREA_HEIGHT) + " (X=" + String(qr_x) + ", Y=" + String(qr_y) + ")");
    Serial.println("Text area: Y=" + String(TEXT_Y_START) + " to Y=" + String(SCREEN_HEIGHT) + " (" + String(SCREEN_HEIGHT - TEXT_Y_START) + "px)");
    
    // Check if secret_key is empty and auto-generate new secret if needed
    if (secret_key.length() == 0) {
        Serial.println("Secret key is empty - auto-generating new secret");
        new_secret_key = generate_random_secret();
        Serial.println("Generated new secret: " + new_secret_key);
        current_state = STATE_SECRET_DISPLAY;
        tft.setRotation(1); // Switch to landscape mode for secret display
        draw_secret_display_screen();
    } else {
        // Draw initial screen
        draw_main_screen();
        update_totp_display();
    }
    
    Serial.println("ESP32 TOTP Generator initialized for CYD with stock QRcode_eSPI");
}

void loop() {
    handle_touch();
    
    // Check PIN entry timeout
    if (current_state == STATE_PIN_ENTRY) {
        unsigned long current_millis = millis();
        if (current_millis - pin_entry_start_time >= PIN_TIMEOUT_MS) {
            Serial.println("PIN entry timed out - returning to main screen");
            entered_pin = "";
            current_state = STATE_MAIN;
            tft.setRotation(0); // Return to portrait mode
            draw_main_screen();
            update_totp_display();
        }
    }
    
    // Update settings screen time display every second (but not during time entry)
    if (current_state == STATE_SETTINGS) {
        static unsigned long last_settings_update = 0;
        unsigned long current_millis = millis();
        if (current_millis - last_settings_update >= 1000) {  // Update every second
            last_settings_update = current_millis;
            update_settings_time_display();  // Only update time/date buttons, no flicker
        }
    }
    
    // Update TOTP every 30 seconds if on main screen
    if (current_state == STATE_MAIN) {
        unsigned long current_millis = millis();
        
        // Initialize last_update on first run
        if (last_update == 0) {
            last_update = current_millis;
            Serial.println("Initialized timer at: " + String(current_millis));
        }
        
        if (current_millis - last_update >= TOTP_INTERVAL * 1000) {
            Serial.println("=== Time Update ===");
            Serial.println("Millis elapsed: " + String(current_millis - last_update));
            Serial.println("Old time: " + String(current_time));
            
            current_time += TOTP_INTERVAL;
            last_update = current_millis;
            
            Serial.println("New time: " + String(current_time));
            Serial.println("==================");
            
            update_totp_display();
        }
        
        // Debug: Show countdown every 5 seconds
        static unsigned long last_debug = 0;
        if (current_millis - last_debug >= 5000) {
            unsigned long remaining = TOTP_INTERVAL * 1000 - (current_millis - last_update);
            Serial.println("Next update in: " + String(remaining / 1000) + " seconds");
            last_debug = current_millis;
        }
    }
    
    delay(50);
}
