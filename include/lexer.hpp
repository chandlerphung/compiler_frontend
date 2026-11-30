#ifndef LEXER_HPP
#define LEXER_HPP

#include <string_view>
#include <vector>

#include "token.hpp"

class Lexer {
    
    // member variables
    private:
        std::string_view m_src;
        std::size_t m_pos = 0;
        unsigned m_line = 1;
        unsigned m_column = 1;

    // member functions
    public:
        explicit Lexer(std::string_view src);
        std::vector<Token> tokenize();

    // member functions
    private:
        bool isAtEnd() const;
        char peek() const;
        char advance();
};

#endif