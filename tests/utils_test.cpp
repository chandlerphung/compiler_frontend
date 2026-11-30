#include <gtest/gtest.h>
#include <fstream>
#include <filesystem>
#include <string_view>

#include "../include/utils.hpp"

std::filesystem::path createTempText(std::string_view fileName, std::string_view fileContent) {
    
    const std::filesystem::path path(std::filesystem::temp_directory_path() / fileName);
    std::ofstream outputFile(path, std::ios::binary);
    outputFile << fileContent;
    return path;
}

TEST(FileReading, GoodFile) {
    const auto path = createTempText("goodFile", "int x = 42;");
    EXPECT_EQ(readFile(std::string_view(path.string())), "int x = 42;");
    std::filesystem::remove(path);
}

TEST(FileReading, EmptyFileReturnsEmptyString) {
    const auto path = createTempText("emptyFile", "");
    EXPECT_EQ(readFile(std::string_view(path.string())), "");
    std::filesystem::remove(path);
}

TEST(FileReading, MissingFileThrows) {
    EXPECT_THROW(readFile("non_existant_file.txt"), std::runtime_error);
}

TEST(CharacterHelpers, CharacterChecks) {
    EXPECT_TRUE(isAlphabetical('a'));
    EXPECT_TRUE(isAlphabetical('Z'));
    EXPECT_FALSE(isAlphabetical('4'));
    EXPECT_TRUE(isDigit('7'));
    EXPECT_FALSE(isDigit('x'));
    EXPECT_TRUE(isAlphabeticalNumerical('4'));
    EXPECT_TRUE(isWhiteSpace('\t'));
}