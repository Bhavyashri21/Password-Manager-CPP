#include "../include/PasswordGenerator.h"
#include <iostream>
#include <random>
#include <string>

std::string PasswordGenerator::generate() {
    const std::string lower = "abcdefghijklmnopqrstuvwxyz";
    const std::string upper = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    const std::string digits = "0123456789";
    const std::string symbols = "!@#$%^&*";

    int length;
    char choice;
    bool useUpper = false, useDigits = false, useSymbols = false;

    std::cout << "Password length (8-32): ";
    std::cin >> length;
    if (length < 8) length = 8;
    if (length > 32) length = 32;

    std::cout << "Include uppercase? (y/n): ";
    std::cin >> choice;
    if (choice == 'y') useUpper = true;

    std::cout << "Include digits? (y/n): ";
    std::cin >> choice;
    if (choice == 'y') useDigits = true;

    std::cout << "Include symbols? (y/n): ";
    std::cin >> choice;
    if (choice == 'y') useSymbols = true;

    std::string pool = lower;
    if (useUpper)    pool += upper;
    if (useDigits)   pool += digits;
    if (useSymbols)  pool += symbols;

    std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> dist(0, pool.size() - 1);

    std::string password;
    for (int i = 0; i < length; i++)
        password += pool[dist(rng)];

    return password;
}
