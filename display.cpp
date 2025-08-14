#include "totp_generator.h"

void draw_main_screen() {
    tft.fillScreen(TFT_WHITE);
}

void update_totp_display() {
    String totp = generate_totp();
    String qr_url = generate_qr_url();
    
    Serial.println("=== TOTP Update ===");
    Serial.println("Current time: " + String(current_time));
    Serial.println("Time step: " + String(current_time / TOTP_INTERVAL));
    Serial.println("Generated TOTP: " + totp);
    Serial.println("QR URL: " + qr_url);
    Serial.println("==================");
    
    // Clear QR area using new constants
    tft.fillRect(0, QR_Y_START, SCREEN_WIDTH, QR_AREA_HEIGHT, TFT_WHITE);
    
    // Draw QR code
    draw_qr_code(qr_url);
    
    // Clear text area
    tft.fillRect(0, TEXT_Y_START, SCREEN_WIDTH, SCREEN_HEIGHT - TEXT_Y_START, TFT_WHITE);
    
    // Draw TOTP text
    tft.setTextColor(TFT_BLACK, TFT_WHITE);
    tft.setTextFont(8);
    tft.setTextSize(1);
    tft.drawCentreString(totp, SCREEN_WIDTH/2, TEXT_Y_START, 8);
}

void draw_qr_code(const String& data) {
    Serial.println("=== QR Code Generation (QRcode_eSPI) ===");
    Serial.println("Input data: " + data);
    Serial.println("Data length: " + String(data.length()));
    
    Serial.println("QR available area: 240x" + String(QR_AREA_HEIGHT) + " pixels");
    Serial.println("QR position: X=0, Y=" + String(QR_Y_START));
    
    // Create QR code using QRcode_eSPI - uses available space
    qrcode.create(data);
    
    Serial.println("QR Code created and displayed");
    Serial.println("========================================");
}

void draw_button(Button btn, bool pressed) {
    uint16_t bg_color = pressed ? TFT_LIGHTGREY : TFT_WHITE;
    uint16_t border_color = TFT_BLACK;
    
    tft.drawRect(btn.x, btn.y, btn.w, btn.h, border_color);
    tft.fillRect(btn.x + 1, btn.y + 1, btn.w - 2, btn.h - 2, bg_color);
    
    tft.setTextColor(TFT_BLACK);
    tft.setTextFont(1);
    tft.drawCentreString(btn.label, btn.x + btn.w/2, btn.y + btn.h/2 - 4, 1);
}

void draw_keypad() {
    for (int i = 0; i < 12; i++) {
        draw_button(keypad_buttons[i]);
    }
}
