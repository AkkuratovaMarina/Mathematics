// Базовые классы для представления математических выражений в виде дерева
// Каждая операция/функция/переменная/константа — отдельный класс-наследник

#pragma once
#include <string>
#include <memory>
#include <cmath>
#include <unordered_map>
#include <stdexcept>

// Исключение для ошибок вычисления (деление на 0, корень из отрицательного и т.д.)
class EvaluationError : public std::runtime_error {
public:
    explicit EvaluationError(const std::string& msg) : std::runtime_error(msg) {}
};

// Исключение для ошибок парсинга
class ParseError : public std::runtime_error {
public:
    explicit ParseError(const std::string& msg) : std::runtime_error(msg) {}
};

// Абстрактный базовый класс для всех узлов выражения
class Expression {
public:
    virtual ~Expression() = default;
    
    // Вычисление значения выражения при заданных значениях переменных
    virtual double evaluate(const std::unordered_map<std::string, double>& variables) const = 0;
    
    // Символьное дифференцирование по заданной переменной
    virtual std::unique_ptr<Expression> derivative(const std::string& variable) const = 0;
    
    // Преобразование выражения в строку (для вывода производной)
    virtual std::string toString() const = 0;
    
    // Клонирует выражение (для копирования поддеревьев при дифференцировании)
    virtual std::unique_ptr<Expression> clone() const = 0;
};

// Константа (числовой литерал)
class Constant : public Expression {
private:
    double value_;
    
public:
    explicit Constant(double val) : value_(val) {}
    
    double evaluate(const std::unordered_map<std::string, double>&) const override {
        return value_;
    }
    
    // Производная константы = 0
    std::unique_ptr<Expression> derivative(const std::string&) const override {
        return std::make_unique<Constant>(0.0);
    }
    
    std::string toString() const override {
        // Форматируем число: убираем лишние нули после запятой
        std::string str = std::to_string(value_);
        // Удаляем трейлинговые нули
        if (str.find('.') != std::string::npos) {
            str.erase(str.find_last_not_of('0') + 1, std::string::npos);
            if (str.back() == '.') str.pop_back();
        }
        return str;
    }
    
    std::unique_ptr<Expression> clone() const override {
        return std::make_unique<Constant>(value_);
    }
    
    double getValue() const { return value_; }
};

// Переменная (например, "x", "y", "alpha_1")
class Variable : public Expression {
private:
    std::string name_;
    
public:
    explicit Variable(std::string name) : name_(std::move(name)) {}
    
    double evaluate(const std::unordered_map<std::string, double>& variables) const override {
        auto it = variables.find(name_);
        if (it == variables.end()) {
            throw EvaluationError("Unknown variable: " + name_);
        }
        return it->second;
    }
    
    // Производная переменной: 1 если дифференцируем по ней, иначе 0
    std::unique_ptr<Expression> derivative(const std::string& variable) const override {
        return std::make_unique<Constant>(name_ == variable ? 1.0 : 0.0);
    }
    
    std::string toString() const override {
        return name_;
    }
    
    std::unique_ptr<Expression> clone() const override {
        return std::make_unique<Variable>(name_);
    }
    
    const std::string& getName() const { return name_; }
};

// Унарный оператор: +expr или -expr
class UnaryOp : public Expression {
private:
    char op_;  // '+' или '-'
    std::unique_ptr<Expression> operand_;
    
public:
    UnaryOp(char op, std::unique_ptr<Expression> operand) 
        : op_(op), operand_(std::move(operand)) {}
    
    double evaluate(const std::unordered_map<std::string, double>& vars) const override {
        double val = operand_->evaluate(vars);
        return (op_ == '-') ? -val : val;
    }
    
    // Производная: (-f)' = -f', (+f)' = +f'
    std::unique_ptr<Expression> derivative(const std::string& variable) const override {
        auto deriv = operand_->derivative(variable);
        if (op_ == '-') {
            return std::make_unique<UnaryOp>('-', std::move(deriv));
        }
        return deriv;  // унарный плюс можно опустить
    }
    
    std::string toString() const override {
        return std::string(1, op_) + "(" + operand_->toString() + ")";
    }
    
    std::unique_ptr<Expression> clone() const override {
        return std::make_unique<UnaryOp>(op_, operand_->clone());
    }
};

// Forward declaration
class Function;

// Бинарный оператор: +, -, *, /, ^
class BinaryOp : public Expression {
private:
    char op_;  // '+', '-', '*', '/', '^'
    std::unique_ptr<Expression> left_;
    std::unique_ptr<Expression> right_;
    
    // Вспомогательная функция для добавления скобок при необходимости
    static bool needsParens(const std::string& expr, char parentOp, bool isLeft) {
        if (expr.empty() || expr.front() != '(') return false;
        // Упрощённая логика: если выражение уже в скобках — не добавляем
        return false;
    }
    
public:
    BinaryOp(char op, std::unique_ptr<Expression> left, std::unique_ptr<Expression> right)
        : op_(op), left_(std::move(left)), right_(std::move(right)) {}
    
    double evaluate(const std::unordered_map<std::string, double>& vars) const override {
        double l = left_->evaluate(vars);
        double r = right_->evaluate(vars);
        
        switch (op_) {
            case '+': return l + r;
            case '-': return l - r;
            case '*': return l * r;
            case '/': 
                if (r == 0.0) throw EvaluationError("Division by zero");
                return l / r;
            case '^': 
                if (l < 0 && std::floor(r) != r) {
                    throw EvaluationError("Domain error: negative base with non-integer exponent");
                }
                return std::pow(l, r);
            default: throw EvaluationError("Unknown binary operator");
        }
    }
    
    // Правила дифференцирования:
    // (f+g)' = f' + g'
    // (f-g)' = f' - g'
    // (f*g)' = f'*g + f*g'
    // (f/g)' = (f'*g - f*g') / g^2
    // (f^g)' — упрощённо: если g — константа, то (f^c)' = c*f^(c-1)*f'
    std::unique_ptr<Expression> derivative(const std::string& variable) const override {
        auto dl = left_->derivative(variable);
        auto dr = right_->derivative(variable);
        
        switch (op_) {
            case '+':
                return std::make_unique<BinaryOp>('+', std::move(dl), std::move(dr));
            case '-':
                return std::make_unique<BinaryOp>('-', std::move(dl), std::move(dr));
            case '*': {
                // Правило произведения: (fg)' = f'g + fg'
                auto term1 = std::make_unique<BinaryOp>('*', dl->clone(), right_->clone());
                auto term2 = std::make_unique<BinaryOp>('*', left_->clone(), dr->clone());
                return std::make_unique<BinaryOp>('+', std::move(term1), std::move(term2));
            }
            case '/': {
                // Правило частного: (f/g)' = (f'g - fg') / g^2
                auto num1 = std::make_unique<BinaryOp>('*', dl->clone(), right_->clone());
                auto num2 = std::make_unique<BinaryOp>('*', left_->clone(), dr->clone());
                auto numerator = std::make_unique<BinaryOp>('-', std::move(num1), std::move(num2));
                auto denominator = std::make_unique<BinaryOp>('^', right_->clone(), 
                                                             std::make_unique<Constant>(2.0));
                return std::make_unique<BinaryOp>('/', std::move(numerator), std::move(denominator));
            }
            case '^': {
                // Упрощённое правило: если правая часть — константа
                if (auto constRight = dynamic_cast<Constant*>(right_.get())) {
                    double c = constRight->getValue();
                    // (f^c)' = c * f^(c-1) * f'
                    auto newExp = std::make_unique<BinaryOp>('^', left_->clone(), 
                                                            std::make_unique<Constant>(c - 1));
                    auto term1 = std::make_unique<BinaryOp>('*', std::make_unique<Constant>(c), 
                                                           std::move(newExp));
                    return std::make_unique<BinaryOp>('*', std::move(term1), std::move(dl));
                }
                // Для общего случая (f^g)' — требуется логарифмическое дифференцирование
                // Общее правило (f^g)' = f^g * (g'*ln(f) + g*f'/f)
                // f^g
                auto fg = std::make_unique<BinaryOp>('^', left_->clone(), right_->clone());
                
                // g' * ln(f)
                auto ln_f = std::make_unique<Function>("log", left_->clone());
                auto term1 = std::make_unique<BinaryOp>('*', dr->clone(), std::move(ln_f));
                
                // g * f' / f
                auto f_over_f = std::make_unique<BinaryOp>('/', dl->clone(), left_->clone());
                auto term2 = std::make_unique<BinaryOp>('*', right_->clone(), std::move(f_over_f));
                
                // g'*ln(f) + g*f'/f
                auto sum = std::make_unique<BinaryOp>('+', std::move(term1), std::move(term2));
                
                // f^g * (g'*ln(f) + g*f'/f)
                return std::make_unique<BinaryOp>('*', std::move(fg), std::move(sum));
            }
            default:
                throw EvaluationError("Unknown operator in derivative");
        }
    }
    
    std::string toString() const override {
        std::string leftStr = left_->toString();
        std::string rightStr = right_->toString();
        
        // Добавляем скобки вокруг левого операнда если нужно
        if (auto* bin = dynamic_cast<BinaryOp*>(left_.get())) {
            // Если приоритет текущего оператора выше или равен, нужны скобки
            if ((op_ == '*' || op_ == '/' || op_ == '^') && 
                (bin->getOp() == '+' || bin->getOp() == '-')) {
                leftStr = "(" + leftStr + ")";
            }
            // Для правого операнда в случае - и / всегда нужны скобки
            if ((op_ == '-' || op_ == '/') && 
                (bin->getOp() == '+' || bin->getOp() == '-')) {
                leftStr = "(" + leftStr + ")";
            }
        }
        
        // Добавляем скобки вокруг правого операнда если нужно
        if (auto* bin = dynamic_cast<BinaryOp*>(right_.get())) {
            if ((op_ == '*' || op_ == '/' || op_ == '^') && 
                (bin->getOp() == '+' || bin->getOp() == '-')) {
                rightStr = "(" + rightStr + ")";
            }
            // Для ^ всегда нужны скобки справа
            if (op_ == '^') {
                rightStr = "(" + rightStr + ")";
            }
            // Для - и / если справа + или -, нужны скобки
            if ((op_ == '-' || op_ == '/') && 
                (bin->getOp() == '+' || bin->getOp() == '-')) {
                rightStr = "(" + rightStr + ")";
            }
        }
        
        return leftStr + " " + op_ + " " + rightStr;
    }
    
    std::unique_ptr<Expression> clone() const override {
        return std::make_unique<BinaryOp>(op_, left_->clone(), right_->clone());
    }
    
    char getOp() const { return op_; }
};

// Функция одного аргумента: sin, cos, log, sqrt и т.д.
class Function : public Expression {
private:
    std::string name_;
    std::unique_ptr<Expression> argument_;
    
    // Типы поддерживаемых функций
    enum class FuncType {
        SIN, COS, TAN, ASIN, ACOS, ATAN,
        EXP, LOG, SQRT
    };
    
    FuncType getType() const {
        static const std::unordered_map<std::string, FuncType> map = {
            {"sin", FuncType::SIN}, {"cos", FuncType::COS}, {"tan", FuncType::TAN},
            {"asin", FuncType::ASIN}, {"acos", FuncType::ACOS}, {"atan", FuncType::ATAN},
            {"exp", FuncType::EXP}, {"log", FuncType::LOG}, {"sqrt", FuncType::SQRT}
        };
        auto it = map.find(name_);
        if (it == map.end()) throw ParseError("Unknown function: " + name_);
        return it->second;
    }
    
public:
    Function(std::string name, std::unique_ptr<Expression> arg)
        : name_(std::move(name)), argument_(std::move(arg)) {}
    
    double evaluate(const std::unordered_map<std::string, double>& vars) const override {
        double arg = argument_->evaluate(vars);
        FuncType type = getType();
        
        switch (type) {
            case FuncType::SIN: return std::sin(arg);
            case FuncType::COS: return std::cos(arg);
            case FuncType::TAN: return std::tan(arg);
            case FuncType::ASIN: 
                if (arg < -1 || arg > 1) throw EvaluationError("Domain error: asin(" + std::to_string(arg) + ")");
                return std::asin(arg);
            case FuncType::ACOS:
                if (arg < -1 || arg > 1) throw EvaluationError("Domain error: acos(" + std::to_string(arg) + ")");
                return std::acos(arg);
            case FuncType::ATAN: return std::atan(arg);
            case FuncType::EXP: return std::exp(arg);
            case FuncType::LOG:
                if (arg <= 0) throw EvaluationError("Domain error: log(" + std::to_string(arg) + ")");
                return std::log(arg);
            case FuncType::SQRT:
                if (arg < 0) throw EvaluationError("Domain error: sqrt(" + std::to_string(arg) + ")");
                return std::sqrt(arg);
        }
        throw EvaluationError("Function evaluation error");
    }
    
    // Производные элементарных функций (цепное правило):
    // (sin f)' = cos(f) * f'
    // (cos f)' = -sin(f) * f'
    // (log f)' = f' / f
    // (sqrt f)' = f' / (2*sqrt(f))
    // и т.д.
    std::unique_ptr<Expression> derivative(const std::string& variable) const override {
        auto argDeriv = argument_->derivative(variable);
        FuncType type = getType();
        
        std::unique_ptr<Expression> outerDeriv;
        
        switch (type) {
            case FuncType::SIN:
                outerDeriv = std::make_unique<Function>("cos", argument_->clone());
                break;
            case FuncType::COS:
                outerDeriv = std::make_unique<UnaryOp>('-', 
                    std::make_unique<Function>("sin", argument_->clone()));
                break;
            case FuncType::TAN:
                // (tan f)' = (1/cos^2(f)) * f'
                outerDeriv = std::make_unique<BinaryOp>('/', 
                    std::make_unique<Constant>(1.0),
                    std::make_unique<BinaryOp>('^',
                        std::make_unique<Function>("cos", argument_->clone()),
                        std::make_unique<Constant>(2.0)));
                break;
            case FuncType::EXP:
                outerDeriv = std::make_unique<Function>("exp", argument_->clone());
                break;
            case FuncType::LOG:
                outerDeriv = std::make_unique<BinaryOp>('/',
                    std::make_unique<Constant>(1.0),
                    argument_->clone());
                break;
            case FuncType::SQRT:
                // (sqrt f)' = 1/(2*sqrt(f))
                outerDeriv = std::make_unique<BinaryOp>('/',
                    std::make_unique<Constant>(1.0),
                    std::make_unique<BinaryOp>('*',
                        std::make_unique<Constant>(2.0),
                        std::make_unique<Function>("sqrt", argument_->clone())));
                break;
            // Для обратных тригонометрических — аналогично
            case FuncType::ASIN:
                outerDeriv = std::make_unique<BinaryOp>('/',
                    std::make_unique<Constant>(1.0),
                    std::make_unique<Function>("sqrt",
                        std::make_unique<BinaryOp>('-',
                            std::make_unique<Constant>(1.0),
                            std::make_unique<BinaryOp>('^', argument_->clone(), 
                                                     std::make_unique<Constant>(2.0)))));
                break;
            case FuncType::ACOS:
                outerDeriv = std::make_unique<UnaryOp>('-',
                    std::make_unique<BinaryOp>('/',
                        std::make_unique<Constant>(1.0),
                        std::make_unique<Function>("sqrt",
                            std::make_unique<BinaryOp>('-',
                                std::make_unique<Constant>(1.0),
                                std::make_unique<BinaryOp>('^', argument_->clone(),
                                                         std::make_unique<Constant>(2.0))))));
                break;
            case FuncType::ATAN:
                outerDeriv = std::make_unique<BinaryOp>('/',
                    std::make_unique<Constant>(1.0),
                    std::make_unique<BinaryOp>('+',
                        std::make_unique<Constant>(1.0),
                        std::make_unique<BinaryOp>('^', argument_->clone(),
                                                 std::make_unique<Constant>(2.0))));
                break;
        }
        
        // Применяем цепное правило: (f(g(x)))' = f'(g(x)) * g'(x)
        return std::make_unique<BinaryOp>('*', std::move(outerDeriv), std::move(argDeriv));
    }
    
    std::string toString() const override {
        return name_ + "(" + argument_->toString() + ")";
    }
    
    std::unique_ptr<Expression> clone() const override {
        return std::make_unique<Function>(name_, argument_->clone());
    }
};