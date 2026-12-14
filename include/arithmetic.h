// объ€вление функций и классов дл€ вычислени€ арифметических выражений

#ifndef ARITHMETIC_H
#define ARITHMETIC_H

#include <map>
#include <string>
#include <vector>

class TPostfix
{
private:
    std::string infix;
    std::string postfix;

    void ToPostfix();

public:
    explicit TPostfix(const std::string& expression);
    static int FindError(const std::string& expression);

    std::string GetInfix() const { return infix; }
    std::string GetPostfix() const { return postfix; }
    std::vector<std::string> GetVariables() const;
    double Calculate(const std::map<std::string, double>& values =
        std::map<std::string, double>()) const;
};

#endif