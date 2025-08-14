#include "totp_generator.h"

void handle_secret_confirm_input(int x, int y) {
    for (int i = 0; i < 2; i++) {
        Button btn = secret_confirm_buttons[i];
        if (point_in_rect(x, y, btn.x, btn.y, btn.w, btn.h)) {
            draw_button(btn, true);
            delay(100);
            draw_button(btn, false);
            
            if (btn.value == 1) {
                // YES - generate new secret and show it
                new_secret_key = generate_random_secret();
                Serial.println("Generated new secret: " + new_secret_key);
                current_state = STATE_SECRET_DISPLAY;
                draw_secret_display_screen();
            } else {
                // NO - return to settings
                current_state = STATE_SETTINGS;
                draw_settings_screen();
            }
            break;
        }
    }
}

void handle_secret_display_input(int x, int y) {
    Button btn = secret_display_buttons[0];
    if (point_in_rect(x, y, btn.x, btn.y, btn.w, btn.h)) {
        draw_button(btn, true);
        delay(100);
        draw_button(btn, false);
        
        // User confirmed they entered the secret in VolCare
        // Update the actual secret key and return to settings
        secret_key = new_secret_key;
        new_secret_key = ""; // Clear temporary storage
        
        Serial.println("Secret key updated to: " + secret_key);
        
        // Update settings button label
        settings_buttons[0].label = "Secret: " + secret_key.substring(0, 8) + "...";
        
        current_state = STATE_SETTINGS;
        draw_settings_screen();
    }
}

String generate_random_secret() {
    // Generate a random 16-character Base32 secret (same length as default)
    const char base32_chars[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ234567";
    String random_secret = "";
    
    // Seed random number generator with current time and analog noise
    randomSeed(millis() + analogRead(0));
    
    for (int i = 0; i < 16; i++) {
        random_secret += base32_chars[random(32)];
    }
    
    return random_secret;
}
