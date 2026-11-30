#include "../include/token.hpp"

#include <ostream>

std::ostream& operator<<(std::ostream& os, const TokenType& type) {
    switch (type) {
        case TokenType::Int: return os << "Int";
        case TokenType::Double: return os << "Double";
        case TokenType::Char: return os << "Char";
        case TokenType::Bool: return os << "Bool";
        case TokenType::If: return os << "If";
        case TokenType::Else: return os << "Else";
        case TokenType::Switch: return os << "Switch";
        case TokenType::Case: return os << "Case";
        case TokenType::For: return os << "For";
        case TokenType::While: return os << "While";
        case TokenType::Break: return os << "Break";
        case TokenType::Continue: return os << "Continue";
        case TokenType::Return: return os << "Return";
        case TokenType::IntegerLiteral: return os << "IntegerLiteral";
        case TokenType::FloatingLiteral: return os << "FloatingLiteral";
        case TokenType::CharacterLiteral: return os << "CharacterLiteral";
        case TokenType::StringLiteral: return os << "StringLiteral";
        case TokenType::BooleanLiteral: return os << "BooleanLiteral";
        case TokenType::Plus: return os << "Plus";
        case TokenType::Minus: return os << "Minus";
        case TokenType::Divide: return os << "Divide";
        case TokenType::Multiply: return os << "Multiply";
        case TokenType::Mod: return os << "Mod";
        case TokenType::Assign: return os << "Assign";
        case TokenType::EqualEqual: return os << "EqualEqual";
        case TokenType::LessThan: return os << "LessThan";
        case TokenType::GreaterThan: return os << "GreaterThan";
        case TokenType::LessThanEqual: return os << "LessThanEqual";
        case TokenType::GreaterThanEqual: return os << "GreaterThanEqual";
        case TokenType::Bang: return os << "Bang";
        case TokenType::NotEqual: return os << "NotEqual";
        case TokenType::OpenCurlyBracket: return os << "OpenCurlyBracket";
        case TokenType::CloseCurlyBracket: return os << "CloseCurlyBracket";
        case TokenType::OpenBracket: return os << "OpenBracket";
        case TokenType::CloseBracket: return os << "CloseBracket";
        case TokenType::OpenParenthesis: return os << "OpenParenthesis";
        case TokenType::CloseParenthesis: return os << "CloseParenthesis";
        case TokenType::Semicolon: return os << "Semicolon";
        case TokenType::Comma: return os << "Comma";
        case TokenType::Identifier: return os << "Identifier";
        case TokenType::EndOfFile: return os << "EndOfFile";
        case TokenType::Error: return os << "Error";
    }
    return os << "Unknown";
}

std::ostream& operator<<(std::ostream& os, const Token& token) {
    return os << token.line << ':' << token.column << "  "
              << token.type << "  '" << token.lexeme << "'";
}