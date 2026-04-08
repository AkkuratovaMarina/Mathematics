// Обёртка для удобного вычисления значения выражения

#pragma once
#include <unordered_map>
#include <string>
#include <memory>
#include <iomanip>
#include <sstream>
#include "expression.cpp"

// Вычисляет выражение и форматирует результат с нужной точностью
std::string evaluateExpression(const std::unique_ptr<Expression>& expr,
                              const std::unordered_map<std::string, double>& variables) {
    try {
        double result = expr->evaluate(variables);
        
        // Форматируем вывод: убираем лишние нули, но сохраняем точность
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(6) << result;
        std::string str = oss.str();
        
        // Убираем трейлинговые нули после запятой
        if (str.find('.') != std::string::npos) {
            str.erase(str.find_last_not_of('0') + 1, std::string::npos);
            if (str.back() == '.') str.pop_back();
        }
        return str;
    } catch (const EvaluationError& e) {
        return "ERROR " + std::string(e.what());
    }
}