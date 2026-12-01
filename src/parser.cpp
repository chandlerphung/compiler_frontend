#include "../include/parser.hpp"
#include "../include/token.hpp"

#include <vector>
#include <stdexcept>

Parser::Parser(const std::vector<Token>& tokens) : m_tokens(tokens) {}

bool Parser::isAtEnd() const {
    return m_tokens[m_pos].type == TokenType::EndOfFile;
}

const Token& Parser::peek() const{
    return m_tokens[m_pos];
}

const Token& Parser::advance() {
    const Token& token = m_tokens[m_pos];
    if (!isAtEnd()) {
        m_pos++;
    }
    return token;
}

BaseNode* Parser::parsePrimary() {
    const Token& token = peek();

    switch (token.type) {
        case TokenType::IntegerLiteral : {
            advance();
            return new NumberNode(token.lexeme, token.line, token.column);
        }
        case TokenType::Identifier : {
            advance();
            return new IdentifierNode(token.lexeme, token.line, token.column);
        }
        default:
            throw std::runtime_error("unexpected expression");
    }
}

BaseNode* Parser::parseExpression() {
    return parsePrimary();
}