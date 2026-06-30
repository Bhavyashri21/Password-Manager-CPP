#pragma once
#include <string>

void clearScreen();
void printLine(char ch = '-', int len = 40);
bool isWeakPassword(const std::string& password);
