#include "arithmetic.h"
#include <cctype>
#include <cmath>
#include <cstdlib>

TPostfix::TPostfix(const string& expr)
{
    infix = expr;
    postfix = "";
}

void TPostfix::SetInfix(const string& expr)
{
    infix = expr;
    postfix = "";
}

int TPostfix::GetPriority(char op) const
{
    if (op == '(')
        return 0;
    if (op == '+' || op == '-')
        return 1;
    if (op == '*' || op == '/')
        return 2;
    return -1;
}

bool TPostfix::IsOperation(char c) const
{
    return c == '+' || c == '-' || c == '*' || c == '/';
}

bool TPostfix::IsOperand(char c) const
{
    return isdigit(c) || isalpha(c) || c == '.';
}

void TPostfix::ToPostfix()
{
    TStack<char> st(100);
    postfix = "";

    for (int i = 0; i < infix.length(); i++)
    {
        char c = infix[i];

        if (c == ' ')
            continue;

        if (IsOperand(c))
        {
            postfix += c;

            while (i + 1 < infix.length() && IsOperand(infix[i + 1]))
            {
                i++;
                postfix += infix[i];
            }
            postfix += ' ';
        }
        else if (c == '(')
        {
            st.Push(c);
        }
        else if (c == ')')
        {
            while (!st.IsEmpty() && st.Top() != '(')
            {
                postfix += st.Pop();
                postfix += ' ';
            }

            if (st.IsEmpty())
                throw "Mismatched parentheses";

            st.Pop();
        }
        else if (IsOperation(c))
        {
            while (!st.IsEmpty() && GetPriority(st.Top()) >= GetPriority(c))
            {
                postfix += st.Pop();
                postfix += ' ';
            }
            st.Push(c);
        }
        else
        {
            throw "Invalid character";
        }
    }

    while (!st.IsEmpty())
    {
        char op = st.Pop();
        if (op == '(')
            throw "Mismatched parentheses";
        postfix += op;
        postfix += ' ';
    }
}

double TPostfix::Calculate()
{
    if (postfix.empty())
        ToPostfix();

    TStack<double> st(100);
    string operand = "";

    for (int i = 0; i < postfix.length(); i++)
    {
        char c = postfix[i];

        if (c == ' ')
        {
            if (!operand.empty())
            {
                double val = atof(operand.c_str());
                st.Push(val);
                operand = "";
            }
        }
        else if (IsOperand(c))
        {
            operand += c;
        }
        else if (IsOperation(c))
        {
            if (st.IsEmpty())
                throw "Invalid expression";

            double b = st.Pop();

            if (st.IsEmpty())
                throw "Invalid expression";

            double a = st.Pop();
            double result = 0;

            if (c == '+')
                result = a + b;
            else if (c == '-')
                result = a - b;
            else if (c == '*')
                result = a * b;
            else if (c == '/')
            {
                if (b == 0)
                    throw "Division by zero";
                result = a / b;
            }

            st.Push(result);
        }
    }

    if (st.IsEmpty())
        throw "Invalid expression";

    double result = st.Pop();

    if (!st.IsEmpty())
        throw "Invalid expression";

    return result;
}