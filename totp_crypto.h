#ifndef TOTP_CRYPTO_H
#define TOTP_CRYPTO_H

String generate_totp();
String generate_qr_url();
uint32_t base32_decode(const char* encoded, uint8_t* result, uint32_t bufSize);
void hmac_sha1(const uint8_t* key, size_t keyLen, const uint8_t* data, size_t dataLen, uint8_t* result);

#endif
