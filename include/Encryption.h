#pragma once
#include <string>

class Encryption {
public:
    static std::string encrypt(const std::string& text);
    static std::string decrypt(const std::string& text);
};
