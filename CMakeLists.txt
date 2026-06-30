cmake_minimum_required(VERSION 3.10)
project(PasswordManager)

set(CMAKE_CXX_STANDARD 17)

include_directories(include)

add_executable(password_manager
    src/main.cpp
    src/User.cpp
    src/PasswordManager.cpp
    src/Encryption.cpp
    src/PasswordGenerator.cpp
    src/Utils.cpp
)
