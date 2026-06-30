# Password Manager (C++)

A console-based password manager built in C++ demonstrating OOP, file handling, STL, and basic cryptography.

## Features

- User registration and login with encrypted credentials
- Add, view, search, update, and delete password entries
- XOR-based encryption for stored passwords
- Random password generator with customizable options
- Input validation (duplicate detection, weak password warning)
- Per-user password storage

## Project Structure

```
Password-Manager-Cpp/
├── include/          # Header files
├── src/              # Source files
├── data/             # Runtime data (auto-created, not committed)
├── CMakeLists.txt
└── README.md
```

## How to Build

### Using CMake
```bash
mkdir build && cd build
cmake ..
cmake --build .
./password_manager
```

### Using g++ directly
```bash
g++ -std=c++17 src/*.cpp -Iinclude -o password_manager
./password_manager
```

## Skills Demonstrated

- C++ (OOP, classes, structs)
- STL (`vector`, `string`, `fstream`, `algorithm`, `random`)
- File I/O (reading and writing user/password data)
- XOR encryption
- CRUD operations
- Input validation
- Modular code structure

## Future Improvements

- Stronger encryption (AES)
- Password strength meter
- Clipboard copy for passwords
- Master password hashing (bcrypt/SHA)
