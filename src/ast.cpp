#include "../include/ast.hpp"

NumberNode::NumberNode(std::string_view lex, unsigned ln, unsigned col) : lexeme(lex), line(ln), column(col) {}

IdentifierNode::IdentifierNode(std::string_view lex, unsigned ln, unsigned col) : lexeme(lex), line(ln), column(col) {}

BinaryNode::BinaryNode(BaseNode* l, TokenType oper, BaseNode* r) : left(l), op(oper), right(r) {}

BinaryNode::~BinaryNode() {
    delete left;
    delete right;
}