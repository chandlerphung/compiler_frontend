#include <gtest/gtest.h>
#include "../include/lexer.hpp"
#include "../include/token.hpp"

TEST(TokenizationCheck, ValidInput) {
    Lexer lexer("int x = 42;");
    const auto tokens = lexer.tokenize();

    ASSERT_EQ(tokens.size(), 6u);
    EXPECT_EQ(tokens[0].type, TokenType::Int);
    EXPECT_EQ(tokens[1].type, TokenType::Identifier);
    EXPECT_EQ(tokens[2].type, TokenType::Assign);
    EXPECT_EQ(tokens[3].type, TokenType::IntegerLiteral);
    EXPECT_EQ(tokens[4].type, TokenType::Semicolon);
    EXPECT_EQ(tokens[5].type, TokenType::EndOfFile);
}

TEST(TokenizationCheck, ErrorInput) {
    Lexer lexer("@");
    const auto tokens = lexer.tokenize();

    ASSERT_EQ(tokens.size(), 2u);
    EXPECT_EQ(tokens[0].type, TokenType::Error);
}

TEST(TokenizationCheck, EmptyInput) {
    Lexer lexer("");
    const auto tokens = lexer.tokenize();

    ASSERT_EQ(tokens.size(), 1u);
    EXPECT_EQ(tokens[0].type, TokenType::EndOfFile);
}

TEST(TokenizationCheck, LineCheck) {

    Lexer lexer("int x = 42;\nint y = 8;");
    const auto tokens = lexer.tokenize();

    ASSERT_EQ(tokens.size(), 11u);
    EXPECT_EQ(tokens[0].line, 1u);
    EXPECT_EQ(tokens[7].line, 2u);
}

TEST(TokenizationCheck, ColumnCheck) {

    Lexer lexer("int x = 42;\nint y = 8;");
    const auto tokens = lexer.tokenize();

    ASSERT_EQ(tokens.size(), 11u);
    EXPECT_EQ(tokens[0].column, 1u);
    EXPECT_EQ(tokens[1].column, 5u);
    EXPECT_EQ(tokens[2].column, 7u);
}

TEST(TokenizationCheck, LexemeCheck) {

    Lexer lexer("int x = 42;\nint y = 8;");
    const auto tokens = lexer.tokenize();

    ASSERT_EQ(tokens.size(), 11u);
    EXPECT_EQ(tokens[0].lexeme, "int");
    EXPECT_EQ(tokens[6].lexeme, "y");
}

TEST(TokenizationCheck, NoWhitespaceCheck) {

    Lexer lexer("int x=1+2");
    const auto tokens = lexer.tokenize();

    ASSERT_EQ(tokens.size(), 7u);
}

TEST(TokenizationCheck, WhitespaceCheck) {
    Lexer lexer("\t\r x + 1");
    const auto tokens = lexer.tokenize();

    ASSERT_EQ(tokens.size(), 4u);
}

TEST(TokenizationCheck, EqualEqualCheck) {

    Lexer lexer("a == b");
    const auto tokens = lexer.tokenize();

    ASSERT_EQ(tokens.size(), 4u);
    EXPECT_EQ(tokens[1].type, TokenType::EqualEqual);
}

TEST(TokenizationCheck, PrefixKeywordCheck) {

    Lexer lexer("int2 = 0");
    const auto tokens = lexer.tokenize();

    ASSERT_EQ(tokens.size(), 4u);
    EXPECT_EQ(tokens[0].type, TokenType::Identifier);
}

TEST(TokenizationCheck, ContinueAfterErrors) {

    Lexer lexer("@ x $");
    const auto tokens = lexer.tokenize();

    ASSERT_EQ(tokens.size(), 4u);
    EXPECT_EQ(tokens[0].type, TokenType::Error);
    EXPECT_EQ(tokens[1].type, TokenType::Identifier);
    EXPECT_EQ(tokens[2].type, TokenType::Error);
    EXPECT_EQ(tokens[3].type, TokenType::EndOfFile);
}

TEST(TokenizationCheck, CommentCheck) {
    Lexer lexer("//this is a comment\nint a = 42;");
    const auto tokens = lexer.tokenize();

    ASSERT_EQ(tokens.size(), 6u);
}

TEST(TokenizationCheck, CommentCheckNoNewline) {
    Lexer lexer("//this is a comment int a = 42;");
    const auto tokens = lexer.tokenize();

    ASSERT_EQ(tokens.size(), 1u);
}

TEST(TokenizationCheck, DivideCheckNotComment) {
    Lexer lexer("a / b");
    const auto tokens = lexer.tokenize();

    ASSERT_EQ(tokens.size(), 4u);
    EXPECT_EQ(tokens[1].type, TokenType::Divide);
}