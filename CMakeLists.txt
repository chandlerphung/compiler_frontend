# main application

cmake_minimum_required(VERSION 3.28)

project(app)

set(CMAKE_CXX_STANDARD 17)

# sanitizer build

option(ENABLE_SANITIZERS "Build with ASan and UBSan" OFF)

if (ENABLE_SANITIZERS)
    add_compile_options(-fsanitize=address,undefined -g)
    add_link_options(-fsanitize=address,undefined)
endif()

add_library(utils src/utils.cpp)
add_library(lexer src/lexer.cpp)
add_library(token src/token.cpp)
add_library(ast src/ast.cpp)
add_library(parser src/parser.cpp)

add_executable(app 
    src/main.cpp 
)

target_link_libraries(app 
    utils
    lexer
    token
    ast
    parser
)

# test cases

enable_testing()

find_package(GTest REQUIRED)

add_executable(test_cases
    tests/utils_test.cpp
    tests/lexer_test.cpp
    tests/ast_test.cpp
    tests/parser_test.cpp
)

target_link_libraries(test_cases
    utils
    lexer
    token
    ast
    parser
    GTest::gtest_main
)

