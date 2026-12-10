// ���������� ������� � ������� ��� ���������� �������������� ���������

#ifndef ARITHMETIC_H
#define ARITHMETIC_H
#include <string>
#include <vector>

using std::string;
using std::vector;

class TPostfix{
private:

struct Token{
    string value;
    int position;
    Token() : value(""), position(0) {}
    Token(const string& v, int p) : value(v),position(p) {}
    };

    string expression;
    vector<Token> postfix;

    void ConvertToPostfix();
    void AddToken(const string& value, int position);
    void ThrowError(const string& message, int position) const;
    int Priority(const string& operation) const;
    bool IsFunction(const string& value) const;
    bool IsOperator(const string& value) const;

public:
explicit TPostfix(const string& expr);

    double calculate(double x, double y, double z) const;
    void printPostfix() const;
    string getPostfix() const;
};
#endif