#include "../include/User.h"
#include "../include/Encryption.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

static const std::string USERS_FILE = "data/users.txt";

bool User::registerUser() {
    std::string username, password;

    std::cout << "Enter username: ";
    std::cin >> username;

    if (username.empty()) {
        std::cout << "Username cannot be empty.\n";
        return false;
    }

    // Check if username already exists
    std::ifstream fin(USERS_FILE);
    std::string line;
    while (std::getline(fin, line)) {
        std::stringstream ss(line);
        std::string existingUser;
        std::getline(ss, existingUser, '|');
        if (existingUser == username) {
            std::cout << "Username already exists.\n";
            return false;
        }
    }
    fin.close();

    std::cout << "Enter master password: ";
    std::cin >> password;

    if (password.empty()) {
        std::cout << "Password cannot be empty.\n";
        return false;
    }

    std::ofstream fout(USERS_FILE, std::ios::app);
    fout << username << "|" << Encryption::encrypt(password) << "\n";
    fout.close();

    std::cout << "Registration successful!\n";
    return true;
}

std::string User::login() {
    std::string username, password;

    std::cout << "Enter username: ";
    std::cin >> username;
    std::cout << "Enter master password: ";
    std::cin >> password;

    std::ifstream fin(USERS_FILE);
    std::string line;
    while (std::getline(fin, line)) {
        std::stringstream ss(line);
        std::string storedUser, storedPass;
        std::getline(ss, storedUser, '|');
        std::getline(ss, storedPass);

        if (storedUser == username && Encryption::decrypt(storedPass) == password) {
            std::cout << "Welcome, " << username << "!\n";
            return username;
        }
    }

    std::cout << "Invalid username or password.\n";
    return "";
}
