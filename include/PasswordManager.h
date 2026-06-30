#pragma once
#include <string>
#include <vector>

struct PasswordEntry {
    std::string website;
    std::string username;
    std::string password;
};

class PasswordManager {
private:
    std::vector<PasswordEntry> entries;
    std::string currentUser;
    std::string dataFile;

    void saveToFile();
    void loadFromFile();

public:
    PasswordManager(const std::string& user);

    void addPassword();
    void viewPasswords();
    void searchPassword();
    void updatePassword();
    void deletePassword();
};
