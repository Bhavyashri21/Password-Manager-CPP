#include "../include/Encryption.h"

static const char KEY = 'K';

// XOR cipher - same function encrypts and decrypts
std::string Encryption::encrypt(const std::string& text) {
    std::string result = text;
    for (char& c : result)
        c ^= KEY;
    return result;
}

std::string Encryption::decrypt(const std::string& text) {
    return encrypt(text);  // XOR is its own inverse
}
