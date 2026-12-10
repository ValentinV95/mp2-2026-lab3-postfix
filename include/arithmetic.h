// ���������� ������� � ������� ��� ���������� �������������� ���������

#ifndef __Arifmetic_H__
#define __Arifmetic_H__

#include <string>
#include <vector>
using std::string;
using std::vector;

struct Lexeme
{
    bool isNumber;
    double value;
    char symbol;
    int index;
};


class TPostfix {
private:
    string expression;
    vector<Lexeme> lexemes; 
    vector<Lexeme> postfix;
    
    void tokenize();
    void validate();
    void buildPostfix();
public:
    TPostfix(string text) {
        expression = text;
    }

    double calculate(double x, double y, double z);
    void printPostfix();
};

#endif