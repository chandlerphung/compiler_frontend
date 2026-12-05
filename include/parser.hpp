#ifndef PARSER_HPP
#define PARSER_HPP

#include <vector>

#include "token.hpp"
#include "ast.hpp"

class Parser {
    private:
        std::vector<Token> m_tokens;
        unsigned m_pos{};

    private:
        bool isAtEnd() const;
        const Token& peek() const;
        const Token& advance();
        BaseNode* parseValue();
        BaseNode* parseMulDiv();
        BaseNode* parseAddSub();

    public:
        explicit Parser(const std::vector<Token>& tokens);
        BaseNode* parseExpression();
};

#endif