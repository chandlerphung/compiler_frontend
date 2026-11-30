#include "../include/lexer.hpp"
#include "../include/token.hpp"
#include "../include/utils.hpp"

#include <vector>
#include <string_view>
#include <iostream>
#include <unordered_map>

namespace {
    const std::unordered_map<std::string_view, TokenType> keywordMap = {
        {"int",      TokenType::Int},
        {"double",   TokenType::Double},
        {"char",     TokenType::Char},
        {"bool",     TokenType::Bool},
        {"if",       TokenType::If},
        {"else",     TokenType::Else},
        {"switch",   TokenType::Switch},
        {"case",     TokenType::Case},
        {"for",      TokenType::For},
        {"while",    TokenType::While},
        {"break",    TokenType::Break},
        {"continue", TokenType::Continue},
        {"return",   TokenType::Return},
        {"true",     TokenType::BooleanLiteral},
        {"false",    TokenType::BooleanLiteral},
    };
}

Lexer::Lexer(std::string_view src) : m_src{src} {}

bool Lexer::isAtEnd() const {
    return m_pos >= m_src.size();
}

char Lexer::peek() const {
    return isAtEnd() ? '\0' : m_src[m_pos];
}

char Lexer::advance() {
    char letter = m_src[m_pos++];
    if (letter == '\n') { m_line++; m_column = 1;} 
    else { m_column++; }
    return letter;
}

std::vector<Token> Lexer::tokenize() {

    std::vector<Token> tokens;

    while (!isAtEnd()) {

        // peek at char
        char letter = peek();

        // if whitespace then move to next index
        if (isWhiteSpace(letter)) {
            advance();

        // identifiers and keywords ONLY START with letter or _
        // identifer_name |  _identifer_name | char8_t | double
        // if identifer or keyword
        } else if (isAlphabetical(letter) || letter == '_') {

            std::size_t start = m_pos;
            unsigned startCol = m_column;
            unsigned startLine = m_line;

            // while peeked char is still alphanum advance index
            // identifers/keywords can have numbers like examples
            while (isAlphabeticalNumerical(peek()) || peek() == '_') {
                advance();
            }

            // when peeked char is not alphanum the identifer/keyword is done
            // grab the lexeme and check if belongs in mapping of lexeme->token type
            std::string_view lexeme = m_src.substr(start, m_pos-start);
            auto it = keywordMap.find(lexeme);

            // if a token type is mappable else it is identifier
            TokenType type = (it != keywordMap.end()) ? it->second : TokenType::Identifier;
            tokens.push_back(Token{type, lexeme, startLine, startCol});
        
        // if char starts with digit then integer literal
        } else if (isDigit(letter)) {
            std::size_t start = m_pos;
            unsigned startCol = m_column;
            unsigned startLine = m_line;

            // if has more than single digit
            while (isDigit(peek())) {
                advance();
            }

            std::string_view lexeme = m_src.substr(start, m_pos-start);
            tokens.push_back(Token{TokenType::IntegerLiteral, lexeme, startLine, startCol});
        } else {
            std::size_t start = m_pos;
            unsigned startCol = m_column;
            unsigned startLine = m_line;

            advance();

            TokenType type = TokenType::Error;
            switch (letter) {
                case '+': type = TokenType::Plus; break;
                case '-': type = TokenType::Minus; break;
                case '*': type = TokenType::Multiply; break;
                case '%': type = TokenType::Mod; break;
                case '{': type = TokenType::OpenCurlyBracket; break;
                case '}': type = TokenType::CloseCurlyBracket; break;
                case '(': type = TokenType::OpenParenthesis; break;
                case ')': type = TokenType::CloseParenthesis; break;
                case '[': type = TokenType::OpenBracket; break;
                case ']': type = TokenType::CloseBracket; break;
                case ';': type = TokenType::Semicolon; break;
                case ',': type = TokenType::Comma; break;
                case '=': {
                    if (peek() == '=') {
                        advance();
                        type = TokenType::EqualEqual;
                    } else {
                        type = TokenType::Assign;
                    }
                    break;
                }
                case '<': {
                    if (peek() == '=') {
                        advance();
                        type = TokenType::LessThanEqual;
                    } else {
                        type = TokenType::LessThan;
                    }
                    break;
                }
                case '>': {
                    if (peek() == '=') {
                        advance();
                        type = TokenType::GreaterThanEqual;
                    } else {
                        type = TokenType::GreaterThan;
                    }
                    break;
                }
                case '!': {
                    if (peek() == '=') {
                        advance();
                        type = TokenType::NotEqual;
                    } else {
                        type = TokenType::Bang;
                    }
                    break;
                }
                case '/': {
                    if (peek() == '/') {
                        advance();
                        while (!(isAtEnd()) && (peek() != '\n')) advance();
                        continue;
                    }
                    type = TokenType::Divide;
                    break;
                }
                default: {
                    type = TokenType::Error;
                    break;
                }
            }
            std::string_view lexeme = m_src.substr(start, m_pos - start);
            tokens.push_back(Token{type, lexeme, startLine, startCol});
        }
    }
    // if done iterating end of file
    tokens.push_back(Token{TokenType::EndOfFile, {}, m_line, m_column});
    return tokens;
}