#include "../include/PasswordManager.h"
#include "../include/Encryption.h"
#include "../include/Utils.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>

PasswordManager::PasswordManager(const std::string& user) : currentUser(user) {
    dataFile = "data/" + currentUser + "_passwords.txt";
    loadFromFile();
}

void PasswordManager::loadFromFile() {
    entries.clear();
    std::ifstream fin(dataFile);
    std::string line;
    while (std::getline(fin, line)) {
        std::stringstream ss(line);
        PasswordEntry entry;
        std::string encPass;
        std::getline(ss, entry.website, '|');
        std::getline(ss, entry.username, '|');
        std::getline(ss, encPass);
        entry.password = Encryption::decrypt(encPass);
        entries.push_back(entry);
    }
}

void PasswordManager::saveToFile() {
    std::ofstream fout(dataFile);
    for (const auto& e : entries)
        fout << e.website << "|" << e.username << "|" << Encryption::encrypt(e.password) << "\n";
}

void PasswordManager::addPassword() {
    PasswordEntry entry;

    std::cout << "Website: ";
    std::cin >> entry.website;

    // Check for duplicate
    for (const auto& e : entries) {
        if (e.website == entry.website) {
            std::cout << "Entry for this website already exists.\n";
            return;
        }
    }

    std::cout << "Username/Email: ";
    std::cin >> entry.username;
    std::cout << "Password: ";
    std::cin >> entry.password;

    if (entry.password.empty() || entry.username.empty()) {
        std::cout << "Fields cannot be empty.\n";
        return;
    }

    if (isWeakPassword(entry.password))
        std::cout << "Warning: Password looks weak.\n";

    entries.push_back(entry);
    saveToFile();
    std::cout << "Password saved.\n";
}

void PasswordManager::viewPasswords() {
    if (entries.empty()) {
        std::cout << "No passwords saved yet.\n";
        return;
    }

    printLine();
    for (const auto& e : entries) {
        std::cout << "Website  : " << e.website << "\n";
        std::cout << "Username : " << e.username << "\n";
        std::cout << "Password : " << e.password << "\n";
        printLine();
    }
}

void PasswordManager::searchPassword() {
    std::string keyword;
    std::cout << "Enter website to search: ";
    std::cin >> keyword;

    bool found = false;
    for (const auto& e : entries) {
        if (e.website.find(keyword) != std::string::npos) {
            printLine();
            std::cout << "Website  : " << e.website << "\n";
            std::cout << "Username : " << e.username << "\n";
            std::cout << "Password : " << e.password << "\n";
            found = true;
        }
    }

    if (!found)
        std::cout << "No entry found for \"" << keyword << "\".\n";
}

void PasswordManager::updatePassword() {
    std::string website;
    std::cout << "Enter website to update: ";
    std::cin >> website;

    for (auto& e : entries) {
        if (e.website == website) {
            std::string newPass;
            std::cout << "New password: ";
            std::cin >> newPass;

            if (newPass.empty()) {
                std::cout << "Password cannot be empty.\n";
                return;
            }

            if (isWeakPassword(newPass))
                std::cout << "Warning: Password looks weak.\n";

            e.password = newPass;
            saveToFile();
            std::cout << "Password updated.\n";
            return;
        }
    }

    std::cout << "No entry found for \"" << website << "\".\n";
}

void PasswordManager::deletePassword() {
    std::string website;
    std::cout << "Enter website to delete: ";
    std::cin >> website;

    auto it = std::remove_if(entries.begin(), entries.end(),
        [&](const PasswordEntry& e) { return e.website == website; });

    if (it == entries.end()) {
        std::cout << "No entry found for \"" << website << "\".\n";
        return;
    }

    entries.erase(it, entries.end());
    saveToFile();
    std::cout << "Entry deleted.\n";
}
