// реализация функций и классов для вычисления арифметических выражений

#include "arithmetic.h"
#include "stack.h"

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <sstream>
#include <stdexcept>

static bool IsDigit(char c) { return std::isdigit(static_cast<unsigned char>(c)) != 0; }
static bool IsLetter(char c) { return std::isalpha(static_cast<unsigned char>(c)) != 0; }
static bool IsSpace(char c) { return std::isspace(static_cast<unsigned char>(c)) != 0; }

static bool IsOperation(char c)
{
    return c == '+' || c == '-' || c == '*' || c == '/';
}

static int Priority(char op)
{
    int priority = 0;

    if (op == '~')
        priority = 3;
    else if (op == '*' || op == '/')
        priority = 2;
    else if (op == '+' || op == '-')
        priority = 1;

    return priority;
}

static std::size_t OperandEnd(const std::string& str, std::size_t start)
{
    std::size_t i = start;

    if (IsDigit(str[i]))
    {
        while (i < str.size() && IsDigit(str[i]))
            i++;
        if (i + 1 < str.size() && str[i] == '.' && IsDigit(str[i + 1]))
        {
            i++;
            while (i < str.size() && IsDigit(str[i]))
                i++;
        }
    }
    else
    {
        while (i < str.size() && (IsLetter(str[i]) || IsDigit(str[i])))
            i++;
    }

    return i;
}

static void AddToken(std::string& result, const std::string& token)
{
    if (!result.empty())
        result += ' ';
    result += token;
}

static void MoveTop(TStack<char>& ops, std::string& result)
{
    AddToken(result, std::string(1, ops.Top()));
    ops.Pop();
}

int TPostfix::FindError(const std::string& expression)
{
    TStack<std::size_t> brackets;
    bool needOperand = true;
    int error = -1;
    std::size_t i = 0;

    while (i < expression.size() && error == -1)
    {
        char c = expression[i];
        std::size_t next = i + 1;

        if (IsDigit(c) || IsLetter(c))
        {
            if (!needOperand)
                error = static_cast<int>(i);
            next = OperandEnd(expression, i);
            needOperand = false;
        }
        else if (c == '(')
        {
            if (!needOperand)
                error = static_cast<int>(i);
            brackets.Push(i);
        }
        else if (c == ')')
        {
            if (needOperand || brackets.IsEmpty())
                error = static_cast<int>(i);
            else
                brackets.Pop();
        }
        else if (IsOperation(c))
        {
            if (needOperand && c != '-')
                error = static_cast<int>(i);
            needOperand = true;
        }
        else if (!IsSpace(c))
            error = static_cast<int>(i);

        i = next;
    }

    if (error == -1 && needOperand)
        error = static_cast<int>(expression.size());
    else if (error == -1 && !brackets.IsEmpty())
        error = static_cast<int>(brackets.Top());

    return error;
}

TPostfix::TPostfix(const std::string& expression) : infix(expression)
{
    if (FindError(infix) != -1)
        throw std::invalid_argument("wrong expression");
    ToPostfix();
}

void TPostfix::ToPostfix()
{
    TStack<char> ops;
    bool afterOperand = false;
    std::size_t i = 0;

    while (i < infix.size())
    {
        char c = infix[i];
        std::size_t next = i + 1;

        if (IsDigit(c) || IsLetter(c))
        {
            next = OperandEnd(infix, i);
            AddToken(postfix, infix.substr(i, next - i));
            afterOperand = true;
        }
        else if (c == '(')
        {
            ops.Push(c);
            afterOperand = false;
        }
        else if (c == ')')
        {
            while (ops.Top() != '(')
                MoveTop(ops, postfix);
            ops.Pop();
            afterOperand = true;
        }
        else if (IsOperation(c))
        {
            char op = (c == '-' && !afterOperand) ? '~' : c;
            while (op != '~' && !ops.IsEmpty() && Priority(ops.Top()) >= Priority(op))
                MoveTop(ops, postfix);
            ops.Push(op);
            afterOperand = false;
        }

        i = next;
    }

    while (!ops.IsEmpty())
        MoveTop(ops, postfix);
}

std::vector<std::string> TPostfix::GetVariables() const
{
    std::vector<std::string> names;
    std::istringstream tokens(postfix);
    std::string token;

    while (tokens >> token)
    {
        if (IsLetter(token[0]) && std::find(names.begin(), names.end(), token) == names.end())
            names.push_back(token);
    }

    return names;
}

static double TakeTop(TStack<double>& operands)
{
    double value = operands.Top();
    operands.Pop();
    return value;
}

static double OperandValue(const std::string& token,
    const std::map<std::string, double>& values)
{
    double result = 0.0;

    if (IsDigit(token[0]))
        result = std::atof(token.c_str());
    else
    {
        std::map<std::string, double>::const_iterator it = values.find(token);
        if (it == values.end())
            throw std::runtime_error("no value for variable " + token);
        result = it->second;
    }

    return result;
}

static void Apply(char op, TStack<double>& operands)
{
    double right = TakeTop(operands);
    double result = 0.0;

    if (op == '~')
        result = -right;
    else
    {
        double left = TakeTop(operands);

        if (op == '+')
            result = left + right;
        else if (op == '-')
            result = left - right;
        else if (op == '*')
            result = left * right;
        else if (right != 0.0)
            result = left / right;
        else
            throw std::runtime_error("division by zero");
    }

    operands.Push(result);
}

double TPostfix::Calculate(const std::map<std::string, double>& values) const
{
    TStack<double> operands;
    std::istringstream tokens(postfix);
    std::string token;

    while (tokens >> token)
    {
        if (IsDigit(token[0]) || IsLetter(token[0]))
            operands.Push(OperandValue(token, values));
        else
            Apply(token[0], operands);
    }

    return operands.Top();
}