#include <gtest/gtest.h>

#include "../include/parser.hpp"
#include "../include/lexer.hpp"
#include "../include/ast.hpp"

TEST(ParserTest, NumberNodeCheck) {

    Lexer lexer("5");
    const auto tokens = lexer.tokenize();

    Parser parser(tokens);
    BaseNode* root = parser.parseExpression();
    
    EXPECT_NE(dynamic_cast<NumberNode*>(root), nullptr);
    delete root;
}

TEST(ParserTest, IdentifierNodeCheck) {
    Lexer lexer("a");
    const auto tokens = lexer.tokenize();

    Parser parser(tokens);
    BaseNode* root = parser.parseExpression();
    EXPECT_NE(dynamic_cast<IdentifierNode*>(root), nullptr);
    delete root;

}