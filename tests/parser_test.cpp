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

TEST(ParserTest, MultiplyCheck) {
    Lexer lexer("1 * 2");
    const auto tokens = lexer.tokenize();

    Parser parser(tokens);
    BaseNode* root = parser.parseExpression();
    auto* node = dynamic_cast<BinaryNode*>(root);
    
    ASSERT_NE(node, nullptr);
    EXPECT_EQ(node->op, TokenType::Multiply);
    EXPECT_NE(dynamic_cast<NumberNode*>(node->left), nullptr);
    EXPECT_NE(dynamic_cast<NumberNode*>(node->right), nullptr);
    delete root;
}

TEST(ParserTest, LeftAssociative) {
    Lexer lexer("1 * 2 * 3");
    const auto tokens = lexer.tokenize();

    Parser parser(tokens);
    BaseNode* root = parser.parseExpression();
    auto* bin = dynamic_cast<BinaryNode*>(root);

    ASSERT_NE(root, nullptr);
    EXPECT_EQ(bin->op, TokenType::Multiply);
    EXPECT_NE(dynamic_cast<BinaryNode*>(bin->left), nullptr);
    EXPECT_NE(dynamic_cast<NumberNode*>(bin->right), nullptr);
    delete root;
}

TEST(ParserTest, FullExpression) {
    Lexer lexer("1 * 2 + 3 - 4");
    const auto tokens = lexer.tokenize();

    Parser parser(tokens);
    BaseNode* root = parser.parseExpression();
    auto* bin = dynamic_cast<BinaryNode*>(root);

    ASSERT_NE(bin, nullptr);
    EXPECT_EQ(bin->op, TokenType::Plus);
    EXPECT_NE(dynamic_cast<BinaryNode*>(bin->left), nullptr);

    auto* bin_left = dynamic_cast<BinaryNode*>(bin->left);
    EXPECT_EQ(bin_left->op, TokenType::Multiply);
    delete root;
}