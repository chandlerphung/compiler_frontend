#include "gtest/gtest.h"
#include "../include/ast.hpp"

TEST(AstCheck, BuildAndDelete) {
    BaseNode* root = new BinaryNode(
        new NumberNode("1", 1, 1),
        TokenType::Plus,
        new NumberNode("2", 1, 5));
    delete root;
}

TEST(AstCheck, BuildAndDelete2) {
    BaseNode* root = new BinaryNode(
        new IdentifierNode("a", 1, 1),
        TokenType::Plus,
        new IdentifierNode("b", 1, 5));
    delete root;
}

TEST(AstCheck, BuildAndDelete3) {
    BaseNode* root = new BinaryNode(
        new IdentifierNode("a", 1, 1),
        TokenType::Assign,
        new NumberNode("8", 1, 5));
    delete root;
}