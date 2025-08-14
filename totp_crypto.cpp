#include "totp_generator.h"

String generate_totp() {
    // Convert secret from Base32
    uint8_t secret_bytes[64]; // Increased buffer size
    uint32_t secret_len = base32_decode(secret_key.c_str(), secret_bytes, sizeof(secret_bytes));
    
    Serial.println("=== TOTP Generation Debug ===");
    Serial.println("Secret key: " + secret_key);
    Serial.println("Secret length after decode: " + String(secret_len));
    
    if (secret_len == 0) {
        Serial.println("ERROR: Base32 decode failed!");
        return "ERR1";
    }
    
    // Print first few bytes of decoded secret for debugging
    Serial.print("Secret bytes: ");
    for (int i = 0; i < (secret_len < 8 ? secret_len : 8); i++) {
        Serial.print(secret_bytes[i], HEX);
        Serial.print(" ");
    }
    Serial.println();
    
    // Calculate time step
    uint64_t time_step = current_time / TOTP_INTERVAL;
    Serial.println("Time step: " + String((unsigned long)time_step));
    
    // Convert to big-endian bytes (RFC 4226 compliant)
    // RFC 4226 Section 5.2: "hashed high-order byte first"
    uint8_t time_bytes[8];
    for (int i = 0; i < 8; i++) {
        // Shift to get the byte at position (7-i) from the left
        // For big-endian: most significant byte goes first (index 0)
        time_bytes[i] = (time_step >> ((7 - i) * 8)) & 0xFF;
    }
    
    // Print time bytes for debugging
    Serial.print("Time bytes: ");
    for (int i = 0; i < 8; i++) {
        Serial.print(time_bytes[i], HEX);
        Serial.print(" ");
    }
    Serial.println();
    
    // Calculate HMAC-SHA1
    uint8_t hash[20];
    hmac_sha1(secret_bytes, secret_len, time_bytes, 8, hash);
    
    // Print hash for debugging
    Serial.print("HMAC hash: ");
    for (int i = 0; i < 20; i++) {
        Serial.print(hash[i], HEX);
        Serial.print(" ");
    }
    Serial.println();
    
    // Dynamic truncation
    uint8_t offset = hash[19] & 0x0F;
    uint32_t code = ((hash[offset] & 0x7F) << 24) |
                    ((hash[offset + 1] & 0xFF) << 16) |
                    ((hash[offset + 2] & 0xFF) << 8) |
                    (hash[offset + 3] & 0xFF);
    
    Serial.println("Offset: " + String(offset));
    Serial.println("Raw code: " + String(code));
    
    // Generate 4-digit code
    code = code % 10000;
    
    char totp_str[5];
    sprintf(totp_str, "%04d", code);
    Serial.println("Final TOTP: " + String(totp_str));
    Serial.println("=============================");
    
    return String(totp_str);
}

String generate_qr_url() {
    String totp = generate_totp();
    return base_url + "?location_id=" + location_id + "&code=" + totp;
}

// Base32 decode function
uint32_t base32_decode(const char* encoded, uint8_t* result, uint32_t bufSize) {
    int buffer = 0;
    int bitsLeft = 0;
    int count = 0;
    
    for (const char* ptr = encoded; count < bufSize && *ptr; ++ptr) {
        char ch = toupper(*ptr);
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '-') {
            continue;
        }
        buffer <<= 5;
        
        if (ch == '=') {
            break;
        } else if (ch >= 'A' && ch <= 'Z') {
            ch = (ch - 'A');
        } else if (ch >= '2' && ch <= '7') {
            ch = (ch - '2' + 26);
        } else {
            return 0;
        }
        
        buffer |= ch;
        bitsLeft += 5;
        if (bitsLeft >= 8) {
            result[count++] = buffer >> (bitsLeft - 8);
            bitsLeft -= 8;
        }
    }
    
    if (count < bufSize) {
        result[count] = 0;
    }
    return count;
}

// HMAC-SHA1 implementation
void hmac_sha1(const uint8_t* key, size_t keyLen, const uint8_t* data, size_t dataLen, uint8_t* result) {
    mbedtls_md_context_t ctx;
    const mbedtls_md_info_t* info = mbedtls_md_info_from_type(MBEDTLS_MD_SHA1);
    
    mbedtls_md_init(&ctx);
    mbedtls_md_setup(&ctx, info, 1);
    mbedtls_md_hmac_starts(&ctx, key, keyLen);
    mbedtls_md_hmac_update(&ctx, data, dataLen);
    mbedtls_md_hmac_finish(&ctx, result);
    mbedtls_md_free(&ctx);
}
