#ifndef TOKEN_HPP
#define TOKEN_HPP

#include <string_view>
#include <ostream>

enum class TokenType {
    // keywords
    Int,
    Double,
    Char,
    Bool,
    If,
    Else,
    Switch,
    Case,
    For,
    While,
    Break,
    Continue,
    Return,

    // literals
    IntegerLiteral,
    FloatingLiteral,
    CharacterLiteral,
    StringLiteral,
    BooleanLiteral,
    
    // operators
    Plus,
    Minus,
    Divide,
    Multiply,
    Mod,
    Assign,
    EqualEqual,
    LessThan,
    GreaterThan,
    LessThanEqual,
    GreaterThanEqual,
    Bang,
    NotEqual,

    // punctuation
    OpenCurlyBracket,
    CloseCurlyBracket,
    OpenBracket,
    CloseBracket,
    OpenParenthesis,
    CloseParenthesis,
    Semicolon,
    Comma,

    // identifier
    Identifier,

    // special cases
    EndOfFile,
    Error
};

std::ostream& operator<<(std::ostream& os, const TokenType& type);

struct Token {
    TokenType type = TokenType::Error;
    std::string_view lexeme{};
    unsigned line = 1;
    unsigned column = 1;
};

std::ostream& operator<<(std::ostream& os, const Token& token);

#endif