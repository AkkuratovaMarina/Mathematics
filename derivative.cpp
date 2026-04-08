// Обёртки для операций с производными

#pragma once
#include <string>
#include <memory>
#include "expression.cpp"

// Получает строковое представление производной
std::string getDerivativeString(const std::unique_ptr<Expression>& expr, 
                               const std::string& variable) {
    try {
        auto deriv = expr->derivative(variable);
        return deriv->toString();
    } catch (const std::exception& e) {
        return "ERROR " + std::string(e.what());
    }
}

// Вычисляет значение производной в точке
std::string evaluateDerivative(const std::unique_ptr<Expression>& expr,
                              const std::string& variable,
                              const std::unordered_map<std::string, double>& variables) {
    try {
        auto deriv = expr->derivative(variable);
        double result = deriv->evaluate(variables);
        
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(6) << result;
        std::string str = oss.str();
        if (str.find('.') != std::string::npos) {
            str.erase(str.find_last_not_of('0') + 1, std::string::npos);
            if (str.back() == '.') str.pop_back();
        }
        return str;
    } catch (const EvaluationError& e) {
        return "ERROR " + std::string(e.what());
    } catch (const std::exception& e) {
        return "ERROR " + std::string(e.what());
    }
}