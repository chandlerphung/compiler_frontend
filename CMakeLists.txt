# main application

cmake_minimum_required(VERSION 3.28)

project(app)

set(CMAKE_CXX_STANDARD 17)

add_library(utils src/utils.cpp)
add_library(lexer src/lexer.cpp)
add_library(token src/token.cpp)

add_executable(app 
    src/main.cpp 
)

target_link_libraries(app 
    utils
    lexer
    token
)

# test cases

enable_testing()

find_package(GTest REQUIRED)

add_executable(test_cases
    tests/utils_test.cpp
    tests/lexer_test.cpp
)

target_link_libraries(test_cases
    utils
    lexer
    token
    GTest::gtest_main
)