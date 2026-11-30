#ifndef UTILS_H
#define UTILS_H

#include <string>
#include <string_view>

std::string readFile(std::string_view sv);
bool isWhiteSpace(char letter);
bool isAlphabetical(char letter);
bool isAlphabeticalNumerical(char letter);
bool isDigit(char letter);

#endif