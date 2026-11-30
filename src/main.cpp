#include <iostream>
#include <string_view>

#include "../include/utils.hpp"
#include "../include/lexer.hpp"

int main(int argc, char* argv[]) {

    if (argc != 2) {
        std::cerr << "argv[1] must be input file" << '\n';
        return 1;
    }

    try {
        std::string src = readFile(std::string_view(argv[1]));
        Lexer lexer(src);
        const auto tokens = lexer.tokenize();

        for (auto token : tokens) {
            std::cout << token << '\n';
        }
        
    } catch (const std::exception& e) {
        std::cerr << "error: " << e.what() << '\n';
        return 1; 
    }

    return 0;
}