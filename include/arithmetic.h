#ifndef __POSTFIX_H__
#define __POSTFIX_H__

#include <string>
#include "stack.h"

using namespace std;

class TPostfix
{
    string infix;
    string postfix;

    int GetPriority(char op) const;
    bool IsOperation(char c) const;
    bool IsOperand(char c) const;

public:
    TPostfix(const string& expr = "");

    string GetInfix() const { return infix; }
    string GetPostfix() const { return postfix; }

    void SetInfix(const string& expr);
    void ToPostfix();

    double Calculate();
};

#endif