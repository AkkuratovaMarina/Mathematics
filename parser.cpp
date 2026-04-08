// Рекурсивный спуск для парсинга выражений с учётом приоритета операторов:
// 1. ^ (наивысший)
// 2. унарные +, -
// 3. *, /
// 4. +, - (наинизший)

#pragma once
#include <vector>
#include <memory>
#include <stdexcept>
#include <algorithm>
#include <cctype>
#include "expression.cpp"
#include "tokenizer.cpp"

class Parser {
private:
    std::vector<Token> tokens_;
    size_t pos_;
    
    // Текущий токен
    const Token& current() const {
        return tokens_[pos_];
    }
    
    // Переход к следующему токену
    void advance() {
        if (pos_ < tokens_.size() - 1) ++pos_;
    }
    
    // Ожидает токен определённого типа
    void expect(TokenType type, const std::string& errorMsg = "Unexpected token") {
        if (current().type != type) {
            throw ParseError(errorMsg);
        }
        advance();
    }
    
    // ========================================================================
    // Грамматика (упрощённо):
    // expression := term (('+' | '-') term)*
    // term       := unary (('*' | '/') unary)*
    // unary      := ('+' | '-') unary | power
    // power      := primary ('^' power)?
    // primary    := NUMBER | VARIABLE | FUNCTION '(' expression ')' | '(' expression ')'
    // ========================================================================
    
    // Парсит выражение низшего приоритета: + и -
    std::unique_ptr<Expression> parseExpression() {
        auto left = parseTerm();
        
        while (current().type == TokenType::OPERATOR && 
               (current().op == '+' || current().op == '-')) {
            char op = current().op;
            advance();
            auto right = parseTerm();
            left = std::make_unique<BinaryOp>(op, std::move(left), std::move(right));
        }
        
        return left;
    }
    
    // Парсит терм: * и /
    std::unique_ptr<Expression> parseTerm() {
        auto left = parseUnary();
        
        while (current().type == TokenType::OPERATOR && 
               (current().op == '*' || current().op == '/')) {
            char op = current().op;
            advance();
            auto right = parseUnary();
            left = std::make_unique<BinaryOp>(op, std::move(left), std::move(right));
        }
        
        return left;
    }

    // Парсит унарные операторы
    std::unique_ptr<Expression> parseUnary() {
        if (current().type == TokenType::OPERATOR && 
            (current().op == '+' || current().op == '-')) {
            char op = current().op;
            advance();
            auto operand = parseUnary();  // рекурсия для цепочки унарных: --x
            if (op == '+') {
                return operand;  // унарный плюс можно опустить
            }
            return std::make_unique<UnaryOp>('-', std::move(operand));
        }
        return parsePower();
    }
    
    // Парсит степень: ^ (правоассоциативный!)
    std::unique_ptr<Expression> parsePower() {
        auto base = parsePrimary();
        
        if (current().type == TokenType::OPERATOR && current().op == '^') {
            advance();
            // Правоассоциативность: a^b^c = a^(b^c)
            auto exp = parseUnary();  // рекурсивный вызов
            return std::make_unique<BinaryOp>('^', std::move(base), std::move(exp));
        }
        
        return base;
    }
    

    std::string toLower(std::string str) {
        std::transform(str.begin(), str.end(), str.begin(),
                        [](unsigned char c) { return std::tolower(c); });
        return str;
    }
    
    // Парсит первичные выражения: числа, переменные, функции, скобки
    std::unique_ptr<Expression> parsePrimary() {
        const Token& tok = current();
        
        // Число
        if (tok.type == TokenType::NUMBER) {
            advance();
            double value = std::stod(tok.value);
            return std::make_unique<Constant>(value);
        }
        
        // Переменная
        if (tok.type == TokenType::VARIABLE) {
            advance();
            // Приводим имя переменной к нижнему регистру
            std::string varName = toLower(tok.value);
            return std::make_unique<Variable>(varName);
        }
        
        // Функция: имя ( аргумент )
        if (tok.type == TokenType::FUNCTION) {
            std::string funcName = tok.value;
            advance();
            expect(TokenType::LPAREN, "Expected '(' after function name");
            auto arg = parseExpression();
            expect(TokenType::RPAREN, "Expected ')' after function argument");
            return std::make_unique<Function>(funcName, std::move(arg));
        }
        
        // Скобки: ( выражение )
        if (tok.type == TokenType::LPAREN) {
            advance();
            auto expr = parseExpression();
            expect(TokenType::RPAREN, "Expected ')' to close parentheses");
            return expr;
        }
        
        throw ParseError("Unexpected token in expression");
    }
    
public:
    explicit Parser(std::vector<Token> tokens) 
        : tokens_(std::move(tokens)), pos_(0) {}
    
    // Парсит всё выражение
    std::unique_ptr<Expression> parse() {
        auto expr = parseExpression();
        if (current().type != TokenType::END) {
            throw ParseError("Unexpected tokens after expression");
        }
        return expr;
    }
};