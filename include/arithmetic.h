// объ€вление функций и классов дл€ вычислени€ арифметических выражений
#ifndef ARITHMETIC_H
#define ARITHMETIC_H

#include <string>
#include <vector>
#include <stdexcept>

class TExprError : public std::runtime_error {
public:
    TExprError(const std::string& msg, size_t pos);
    size_t position() const;
private:
    size_t pos;
};

class TPostfix {
public:
    struct ExprPart {
        std::string text;
        size_t pos;
    };

    TPostfix();
    explicit TPostfix(const std::string& infix);

    void setinfix(const std::string& infix);
    std::string getinfix() const;
    std::string getpostfix() const;
    double calculate() const;
    std::vector<ExprPart> split() const;                       // разбор
    void setvariable(const std::string& name, double value);
private:
    struct Variable {
        std::string name;
        double value;
    };
    std::vector<Variable> variables;
    std::string infix;
    std::vector<ExprPart> infixtopostfix(const std::vector<ExprPart>&) const; //перевод
    double evalpostfix(const std::vector<ExprPart>& postfix_parts) const; //вычисление
};

#endif