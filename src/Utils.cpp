#include "../include/Utils.h"
#include <iostream>
#include <string>

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void printLine(char ch, int len) {
    for (int i = 0; i < len; i++) std::cout << ch;
    std::cout << "\n";
}

bool isWeakPassword(const std::string& password) {
    if (password.length() < 6) return true;
    bool hasUpper = false, hasDigit = false;
    for (char c : password) {
        if (isupper(c)) hasUpper = true;
        if (isdigit(c)) hasDigit = true;
    }
    return !(hasUpper && hasDigit);
}
