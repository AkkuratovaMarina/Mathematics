// Главная функция: чтение ввода, парсинг команд, вызов соответствующих операций

#include <iostream>
#include <string>
#include <sstream>
#include <unordered_map>
#include <memory>
#include <vector>
#include <algorithm>
#include <cctype>
#include "tokenizer.cpp"
#include "parser.cpp"
#include "expression.cpp"
#include "evaluator.cpp"
#include "derivative.cpp"

std::string trim(const std::string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, last - first + 1);
}

std::string toLower(std::string str) {
    std::transform(str.begin(), str.end(), str.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    return str;
}

// Читает токены из строки или нескольких строк пока не получит нужное количество
std::vector<std::string> readTokens(int count) {
    std::vector<std::string> tokens;
    while (static_cast<int>(tokens.size()) < count) {
        std::string line;
        if (!std::getline(std::cin, line)) {
            break;
        }
        line = trim(line);
        if (line.empty()) continue;
        
        std::istringstream iss(line);
        std::string token;
        while (iss >> token && static_cast<int>(tokens.size()) < count) {
            tokens.push_back(token);
        }
    }
    return tokens;
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);
    
    try {
        // Читаем команду
        std::string command;
        if (!std::getline(std::cin, command)) {
            std::cout << "ERROR No command" << std::endl;
            return 1;
        }
        command = trim(command);
        
        // Читаем количество переменных n
        std::string nStr;
        if (!std::getline(std::cin, nStr)) {
            std::cout << "ERROR No variable count" << std::endl;
            return 1;
        }
        nStr = trim(nStr);
        int n = std::stoi(nStr);
        
        // Читаем имена переменных (n штук)
        std::vector<std::string> varNames = readTokens(n);
        if (static_cast<int>(varNames.size()) < n) {
            std::cout << "ERROR Not enough variable names" << std::endl;
            return 1;
        }

        for (auto& name : varNames) {
            name = toLower(name);
        }
        
        // Читаем значения переменных только для evaluate и evaluate_derivative
        std::unordered_map<std::string, double> varValues;
        if (command == "evaluate" || command == "evaluate_derivative") {
            std::vector<std::string> varValuesStr = readTokens(n);
            if (static_cast<int>(varValuesStr.size()) < n) {
                std::cout << "ERROR Not enough variable values" << std::endl;
                return 1;
            }
            
            // Преобразуем значения в double
            for (int i = 0; i < n; ++i) {
                try {
                    varValues[varNames[i]] = std::stod(varValuesStr[i]);
                } catch (...) {
                    std::cout << "ERROR Invalid value: " << varValuesStr[i] << std::endl;
                    return 1;
                }
            }
        }
        
        // Читаем выражение
        std::string expression;
        if (!std::getline(std::cin, expression)) {
            std::cout << "ERROR No expression" << std::endl;
            return 1;
        }
        expression = trim(expression);
        
        // Токенизация
        Tokenizer tokenizer(expression);
        std::vector<Token> tokens = tokenizer.tokenize();

        // // Отладочный вывод
        // std::cout << "DEBUG: Tokens:" << std::endl;
        // for (size_t i = 0; i < tokens.size(); ++i) {
        //     const auto& tok = tokens[i];
        //     std::cout << "  [" << i << "] Type=" << static_cast<int>(tok.type);
        //     if (tok.type == TokenType::NUMBER) {
        //         std::cout << " NUMBER=" << tok.value;
        //     } else if (tok.type == TokenType::VARIABLE) {
        //         std::cout << " VAR=" << tok.value;
        //     } else if (tok.type == TokenType::OPERATOR) {
        //         std::cout << " OP=" << tok.op;
        //     }
        //     std::cout << std::endl;
        // }
        
        // Парсинг
        Parser parser(tokens);
        auto expr = parser.parse();
        
        // Выполнение команды
        if (command == "evaluate") {
            std::cout << evaluateExpression(expr, varValues) << std::endl;
        } else if (command == "derivative") {
            // Для derivative нужна переменная - берем первую из списка
            std::cout << getDerivativeString(expr, varNames[0]) << std::endl;
        } else if (command == "evaluate_derivative") {
            // Для evaluate_derivative нужна переменная - берем первую из списка
            std::cout << evaluateDerivative(expr, varNames[0], varValues) << std::endl;
        } else {
            std::cout << "ERROR Unknown command: " << command << std::endl;
            return 1;
        }
        
    } catch (const ParseError& e) {
        std::cout << "ERROR " << e.what() << std::endl;
        return 1;
    } catch (const EvaluationError& e) {
        std::cout << "ERROR " << e.what() << std::endl;
        return 1;
    } catch (const std::exception& e) {
        std::cout << "ERROR " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}