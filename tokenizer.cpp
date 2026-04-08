// Преобразует входную строку в последовательность токенов
// Поддерживает: числа, переменные, операторы, функции, скобки

#pragma once
#include <unordered_set>
#include <string>
#include <vector>
#include <cctype>
#include <algorithm>
#include <cctype>
#include <stdexcept>
#include "expression.cpp"

// Типы токенов
enum class TokenType {
    NUMBER,         // Числовой литерал
    VARIABLE,       // Имя переменной
    OPERATOR,       // Бинарный оператор: +, -, *, /, ^
    UNARY_OP,       // Унарный оператор: +, -
    LPAREN,         // Левая скобка: (
    RPAREN,         // Правая скобка: )
    FUNCTION,       // Имя функции: sin, log, sqrt
    END             // Конец выражения
};

// Структура токена
struct Token {
    TokenType type;
    std::string value;  // Строковое представление (для чисел, имён)
    char op;            // Символ оператора (если применимо)
    
    Token(TokenType t) : type(t), op('\0') {}
    Token(TokenType t, std::string v) : type(t), value(std::move(v)), op('\0') {}
    Token(TokenType t, char o) : type(t), op(o) {}
};

// Класс токенизатора
class Tokenizer {
private:
    std::string input_;
    size_t pos_;
    
    // Пропускает пробельные символы
    void skipWhitespace() {
        while (pos_ < input_.size() && std::isspace(input_[pos_])) {
            ++pos_;
        }
    }
    
    // Проверяет, является ли символ частью имени (буква, цифра, подчёркивание)
    bool isNameChar(char c) {
        return std::isalnum(static_cast<unsigned char>(c)) || c == '_';
    }
    
    // Парсит число
    Token parseNumber() {
        size_t start = pos_;
    
        // Проверяем первый символ
        if (pos_ < input_.size() && input_[pos_] == '0') {
            // Если начинается с 0, то:
            // - либо это просто 0
            // - либо сразу после 0 должна идти точка (0.5)
            // - НЕ должно быть других цифр (00, 01, 002 и т.д.)
            ++pos_;
        
            // Если после 0 идёт ещё одна цифра — это ошибка
            if (pos_ < input_.size() && std::isdigit(input_[pos_])) {
                throw ParseError("Leading zeros are not allowed: " + 
                            input_.substr(start, std::min(size_t(20), pos_ - start + 1)));
            }
        
            // Если после 0 идёт точка — читаем дробную часть
            if (pos_ < input_.size() && input_[pos_] == '.') {
                ++pos_;
                while (pos_ < input_.size() && std::isdigit(input_[pos_])) {
                    ++pos_;
                }
            }
        
            // Читаем экспоненту если есть
            if (pos_ < input_.size() && (input_[pos_] == 'e' || input_[pos_] == 'E')) {
                ++pos_;
                if (pos_ < input_.size() && (input_[pos_] == '+' || input_[pos_] == '-')) {
                    ++pos_;
                }
                while (pos_ < input_.size() && std::isdigit(input_[pos_])) {
                    ++pos_;
                }
            }
        
            std::string numStr = input_.substr(start, pos_ - start);
            return Token(TokenType::NUMBER, numStr);
        }
    
        // Если число НЕ начинается с 0, читаем как обычно
        while (pos_ < input_.size() && std::isdigit(input_[pos_])) {
            ++pos_;
        }
    
        // Дробная часть
        if (pos_ < input_.size() && input_[pos_] == '.') {
            ++pos_;
            while (pos_ < input_.size() && std::isdigit(input_[pos_])) {
                ++pos_;
            }
        }
    
        // Экспонента
        if (pos_ < input_.size() && (input_[pos_] == 'e' || input_[pos_] == 'E')) {
            ++pos_;
            if (pos_ < input_.size() && (input_[pos_] == '+' || input_[pos_] == '-')) {
                ++pos_;
            }
            while (pos_ < input_.size() && std::isdigit(input_[pos_])) {
                ++pos_;
            }
        }
    
        std::string numStr = input_.substr(start, pos_ - start);
        return Token(TokenType::NUMBER, numStr);
    }
    
    // Парсит имя (переменная или функция)
    Token parseName() {
        size_t start = pos_;
        while (pos_ < input_.size() && isNameChar(input_[pos_])) {
            ++pos_;
        }
        std::string name = input_.substr(start, pos_ - start);
        
        // Приводим имя к нижнему регистру
        std::transform(name.begin(), name.end(), name.begin(),
                       [](unsigned char c) { return std::tolower(c); });
    
        // Список встроенных функций для различения
        static const std::unordered_set<std::string> functions = {
            "sin", "cos", "tan", "asin", "acos", "atan", "exp", "log", "sqrt"
        };
        
        if (functions.count(name)) {
            return Token(TokenType::FUNCTION, name);
        }
        return Token(TokenType::VARIABLE, name);
    }
    
public:
    explicit Tokenizer(std::string input) : input_(std::move(input)), pos_(0) {}
    
    // Получает следующий токен
    Token nextToken() {
        skipWhitespace();
        
        if (pos_ >= input_.size()) {
            return Token(TokenType::END);
        }
        
        char c = input_[pos_];
        
        // Операторы и скобки
        if (c == '+' || c == '-' || c == '*' || c == '/' || c == '^') {
            ++pos_;
            return Token(TokenType::OPERATOR, c);
        }
        if (c == '(') { ++pos_; return Token(TokenType::LPAREN); }
        if (c == ')') { ++pos_; return Token(TokenType::RPAREN); }
        
        // Числа (начинаются с цифры или точки с цифрой после)
        if (std::isdigit(c) || (c == '.' && pos_ + 1 < input_.size() && 
                                std::isdigit(input_[pos_ + 1]))) {
            return parseNumber();
        }
        
        // Имена (переменные/функции)
        if (std::isalpha(c) || c == '_') {
            return parseName();
        }
        
        // Неизвестный символ
        throw ParseError("Unexpected character: " + std::string(1, c));
    }
    
    // Получает все токены выражения
    std::vector<Token> tokenize() {
        std::vector<Token> tokens;
        while (true) {
            Token tok = nextToken();
            tokens.push_back(tok);
            if (tok.type == TokenType::END) break;
        }
        return tokens;
    }
    
    // Вспомогательный метод: определяет, ожидается ли унарный оператор
    // (в начале выражения, после оператора, после открывающей скобки)
    static bool expectUnary(const std::vector<Token>& tokens, size_t idx) {
        if (idx == 0) return true;
        const Token& prev = tokens[idx - 1];
        return prev.type == TokenType::OPERATOR || 
               prev.type == TokenType::LPAREN ||
               prev.type == TokenType::UNARY_OP;
    }
};