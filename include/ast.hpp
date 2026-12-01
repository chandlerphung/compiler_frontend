#ifndef AST_HPP
#define AST_HPP

#include <string_view>

#include "token.hpp"

class BaseNode {
    public:
        virtual ~BaseNode() = default;
};

struct NumberNode : BaseNode {
    std::string_view lexeme{};
    unsigned line;
    unsigned column;

    NumberNode(std::string_view lex, unsigned ln, unsigned col);
};

struct IdentifierNode : BaseNode {
    std::string_view lexeme{};
    unsigned line;
    unsigned column;

    IdentifierNode(std::string_view lex, unsigned ln, unsigned col);
};

class BinaryNode : public BaseNode {
    private:
    public:
        BaseNode* left;
        TokenType op;
        BaseNode* right;
        BinaryNode(BaseNode* l, TokenType oper, BaseNode* r);
        ~BinaryNode() override;
};

#endif