# ESP32 CYD TOTP Generator with QR Display

A **RFC 4226/6238 compliant** Time-based One-Time Password (TOTP) generator for ESP32 CYD (Cheap Yellow Display) devices with QR code display functionality.

## Features

- ✅ **RFC 4226/6238 Compliant** - Properly implements big-endian byte order
- 🖥️ **TFT Display Support** - Works with ESP32 CYD 2.8" TFT displays
- 📱 **Touch Interface** - PIN entry and settings via touchscreen
- 🔐 **Secure TOTP Generation** - 4-digit TOTP codes with 30-second intervals
- 📊 **QR Code Display** - Shows TOTP codes as QR codes for easy scanning
- 💾 **Persistent Storage** - Saves configuration using ESP32 Preferences
- ⚙️ **Configuration Interface** - Set time, location, and secret keys via touch UI

## Hardware Requirements

- ESP32 CYD (Cheap Yellow Display) board
- 2.8" TFT display with XPT2046 touch controller
- ESP32-WROOM-32 or compatible

## Pin Configuration

```cpp
#define XPT2046_IRQ 36
#define XPT2046_MOSI 32
#define XPT2046_MISO 39
#define XPT2046_CLK 25
#define XPT2046_CS 33
```

## Compilation & Upload

### Prerequisites
- Arduino CLI installed
- ESP32 board package installed

### Commands
```bash
# Compile
arduino-cli compile -b esp32:esp32:esp32 qr-screen-tft.ino

# Upload (adjust port as needed)
arduino-cli upload -b esp32:esp32:esp32 -p /dev/ttyUSB0 qr-screen-tft.ino
```

## Usage

1. **First Boot**: Device will auto-generate a new secret key
2. **PIN Setup**: Set a 4-digit PIN for security
3. **Configuration**: Set location ID and current time
4. **TOTP Generation**: Device displays 4-digit TOTP codes that refresh every 30 seconds
5. **QR Display**: Codes are shown as QR codes for easy scanning

## Key Features

### RFC Compliance Fix
This implementation includes a critical fix for RFC 4226 compliance:

- **Problem**: Many TOTP implementations incorrectly handle byte order conversion
- **Solution**: Proper big-endian byte order as required by RFC 4226 Section 5.2
- **Result**: Compatible with other RFC-compliant TOTP validators

### Security Features
- PIN-protected access
- Secure random secret generation
- HMAC-SHA1 implementation using mbedTLS
- No hardcoded secrets

### User Interface
- Touch-based PIN entry
- Settings configuration screens
- Real-time TOTP code display
- QR code generation for mobile scanning

## Code Structure

- `qr-screen-tft.ino` - Main Arduino sketch
- `totp_crypto.cpp/h` - **RFC-compliant** TOTP generation logic
- `display.cpp/h` - TFT display management
- `touch_handler.cpp/h` - Touch input processing
- `ui_screens.cpp/h` - User interface screens
- `storage.cpp/h` - Persistent configuration storage
- `hardware.cpp/h` - Hardware initialization

## Dependencies

- TFT_eSPI - TFT display library
- XPT2046_Touchscreen - Touch controller library
- Preferences - ESP32 configuration storage
- mbedTLS - Cryptographic functions
- qrcode_espi - QR code generation

## Configuration

Default settings can be modified in `totp_generator.h`:

```cpp
#define TOTP_INTERVAL 30    // 30-second intervals
#define TOTP_DIGITS 4       // 4-digit codes
#define SCREEN_WIDTH 240
#define SCREEN_HEIGHT 320
```

## Important Note

This implementation is **RFC 4226/6238 compliant** and will generate different codes than non-compliant implementations. Ensure your TOTP validator also follows RFC standards for compatibility.

## License

MIT License - See individual source files for specific license information.

## Contributing

This project demonstrates proper RFC compliance for TOTP implementations. Feel free to use as a reference for building compatible TOTP systems.