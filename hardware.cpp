#include "totp_generator.h"

// Global hardware objects
TFT_eSPI tft = TFT_eSPI();
SPIClass touchSPI = SPIClass(VSPI);
XPT2046_Touchscreen touch(XPT2046_CS, XPT2046_IRQ);
Preferences preferences;
QRcode_eSPI qrcode(&tft);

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
