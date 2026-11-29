#include "../include/utils.hpp"

#include <string>
#include <string_view>
#include <fstream>
#include <filesystem>
#include <sstream>
#include <stdexcept>

std::string readFile(std::string_view sv) {

    const std::filesystem::path path = std::filesystem::path(sv);
    
    std::ifstream file(std::filesystem::path(sv), std::ios::in | std::ios::binary);
    if (!file) throw std::runtime_error("could not open file: " + path.string());

    std::ostringstream ss;
    ss << file.rdbuf();
    return ss.str();
}