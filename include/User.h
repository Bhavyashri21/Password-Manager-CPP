#pragma once
#include <string>

class User {
public:
    static bool registerUser();
    static std::string login();  // returns username on success, "" on failure
};
