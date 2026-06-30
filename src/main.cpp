#include <iostream>
#include <string>
#include "../include/User.h"
#include "../include/PasswordManager.h"
#include "../include/PasswordGenerator.h"
#include "../include/Utils.h"

void showMainMenu(const std::string& username) {
    PasswordManager pm(username);
    int choice;

    while (true) {
        clearScreen();
        printLine('=');
        std::cout << "  PASSWORD MANAGER - " << username << "\n";
        printLine('=');
        std::cout << "1. Add Password\n";
        std::cout << "2. View Passwords\n";
        std::cout << "3. Search Password\n";
        std::cout << "4. Update Password\n";
        std::cout << "5. Delete Password\n";
        std::cout << "6. Generate Password\n";
        std::cout << "7. Logout\n";
        printLine();
        std::cout << "Choice: ";
        std::cin >> choice;

        clearScreen();
        switch (choice) {
            case 1: pm.addPassword();    break;
            case 2: pm.viewPasswords();  break;
            case 3: pm.searchPassword(); break;
            case 4: pm.updatePassword(); break;
            case 5: pm.deletePassword(); break;
            case 6: {
                std::string pwd = PasswordGenerator::generate();
                std::cout << "Generated: " << pwd << "\n";
                break;
            }
            case 7:
                std::cout << "Logged out.\n";
                return;
            default:
                std::cout << "Invalid choice.\n";
        }

        std::cout << "\nPress Enter to continue...";
        std::cin.ignore();
        std::cin.get();
    }
}

int main() {
    int choice;

    while (true) {
        clearScreen();
        printLine('=');
        std::cout << "     PASSWORD MANAGER\n";
        printLine('=');
        std::cout << "1. Register\n";
        std::cout << "2. Login\n";
        std::cout << "3. Exit\n";
        printLine();
        std::cout << "Choice: ";
        std::cin >> choice;

        clearScreen();
        if (choice == 1) {
            User::registerUser();
        } else if (choice == 2) {
            std::string username = User::login();
            if (!username.empty())
                showMainMenu(username);
        } else if (choice == 3) {
            std::cout << "Goodbye!\n";
            break;
        } else {
            std::cout << "Invalid choice.\n";
        }

        std::cout << "\nPress Enter to continue...";
        std::cin.ignore();
        std::cin.get();
    }

    return 0;
}
