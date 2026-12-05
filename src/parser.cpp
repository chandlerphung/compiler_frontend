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

BaseNode* Parser::parseValue() {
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

BaseNode* Parser::parseMulDiv() {
    BaseNode* left = parseValue();

    while ((peek().type == TokenType::Multiply) || 
           (peek().type == TokenType::Divide) || 
           (peek().type == TokenType::Mod)) {
        TokenType op = advance().type;
        BaseNode* right = parseValue();
        left = new BinaryNode(left, op, right);
    }
    return left;
}

BaseNode* Parser::parseAddSub() {
    BaseNode* left = parseMulDiv();

    while ((peek().type == TokenType::Plus) || 
           (peek().type == TokenType::Minus)) {
        TokenType op = advance().type;
        BaseNode* right = parseMulDiv();
        left = new BinaryNode(left, op, right);
    }
    return left;
}

BaseNode* Parser::parseExpression() {
    return parseAddSub();
}