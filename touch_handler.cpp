#include "totp_generator.h"

void handle_touch() {
    if (touch.touched()) {
        TS_Point p = touch.getPoint();
        
        // Standard CYD touch mapping from RandomNerd tutorial
        int touchX, touchY;
        
        if (current_state == STATE_SETTINGS || current_state == STATE_PIN_ENTRY || 
            current_state == STATE_SECRET_CONFIRM || current_state == STATE_SECRET_DISPLAY ||
            current_state == STATE_LOCATION_ENTRY || current_state == STATE_TIME_ENTRY ||
            current_state == STATE_DATE_ENTRY) {
            // Landscape mode for settings and PIN screens (display rotation 1)
            touchX = map(p.y, TOUCH_MIN_Y, TOUCH_MAX_Y, 0, SCREEN_HEIGHT);
            touchY = map(p.x, TOUCH_MIN_X, TOUCH_MAX_X, SCREEN_WIDTH, 0);
        } else {
            // Portrait mode for main screen (display rotation 0)
            touchX = map(p.x, TOUCH_MIN_X, TOUCH_MAX_X, 0, SCREEN_WIDTH);
            touchY = map(p.y, TOUCH_MIN_Y, TOUCH_MAX_Y, 0, SCREEN_HEIGHT);
        }
        
        // Constrain to screen bounds
        if (current_state == STATE_SETTINGS || current_state == STATE_PIN_ENTRY || 
            current_state == STATE_SECRET_CONFIRM || current_state == STATE_SECRET_DISPLAY ||
            current_state == STATE_LOCATION_ENTRY || current_state == STATE_TIME_ENTRY ||
            current_state == STATE_DATE_ENTRY) {
            touchX = constrain(touchX, 0, SCREEN_HEIGHT - 1);
            touchY = constrain(touchY, 0, SCREEN_WIDTH - 1);
        } else {
            touchX = constrain(touchX, 0, SCREEN_WIDTH - 1);
            touchY = constrain(touchY, 0, SCREEN_HEIGHT - 1);
        }
        
        Serial.printf("Raw: %d, %d -> Mapped: %d, %d\n", p.x, p.y, touchX, touchY);
        
        // Handle based on current state
        switch (current_state) {
            case STATE_MAIN:
                current_state = STATE_PIN_ENTRY;
                entered_pin = "";
                pin_entry_start_time = millis(); // Start timeout timer
                draw_pin_screen();
                break;
                
            case STATE_PIN_ENTRY:
                handle_pin_input(touchX, touchY);
                break;
                
            case STATE_SETTINGS:
                handle_settings_input(touchX, touchY);
                break;
                
            case STATE_SECRET_CONFIRM:
                handle_secret_confirm_input(touchX, touchY);
                break;
                
            case STATE_SECRET_DISPLAY:
                handle_secret_display_input(touchX, touchY);
                break;
                
            case STATE_LOCATION_ENTRY:
                handle_location_input(touchX, touchY);
                break;
                
            case STATE_TIME_ENTRY:
                handle_time_input(touchX, touchY);
                break;
                
            case STATE_DATE_ENTRY:
                handle_date_input(touchX, touchY);
                break;
        }
        
        // Wait for touch release
        while (touch.touched()) {
            delay(10);
        }
        delay(100); // Debounce
    }
}

bool point_in_rect(int px, int py, int rx, int ry, int rw, int rh) {
    return (px >= rx && px <= rx + rw && py >= ry && py <= ry + rh);
}
