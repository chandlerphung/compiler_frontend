#include "../include/utils.hpp"

#include <string>
#include <string_view>
#include <fstream>
#include <filesystem>
#include <sstream>
#include <stdexcept>
#include <cctype>

std::string readFile(std::string_view sv) {

    const std::filesystem::path path = std::filesystem::path(sv);
    
    std::ifstream file(path, std::ios::in | std::ios::binary);
    if (!file) throw std::runtime_error("could not open file: " + path.string());

    std::ostringstream ss;
    ss << file.rdbuf();
    return ss.str();
}

bool isWhiteSpace(char letter) {
    return std::isspace(static_cast<unsigned char>(letter)) != 0;
}

bool isAlphabetical(char letter) {
    return std::isalpha(static_cast<unsigned char>(letter)) != 0;
}

bool isAlphabeticalNumerical(char letter) {
    return std::isalnum(static_cast<unsigned char>(letter)) != 0;
}

bool isDigit(char letter) {
    return std::isdigit(static_cast<unsigned>(letter)) != 0;
}
