// ���������� ������� � ������� ��� ���������� �������������� ���������

#include "arithmetic.h"
#include <cmath>
#include <stdexcept>
#include "stack.h"
#include <iostream>

using namespace std;

void TPostfix::tokenize() {
    lexemes.clear();
    int i = 0;

    while (i < expression.length()) {
        if (expression[i] == ' ') {
            i++;
            continue;
        }
        
        if (expression[i] >= '0' && expression[i] <= '9') {
            int start = i;
            double value = 0;
            bool isZero = (expression[i] == '0');

            if (isZero) {
                i++;
                if (i < expression.length() && expression[i] >= '0' && expression[i] <= '9') {
                    throw invalid_argument("Unexpected digit after leading zero at position " + to_string(i + 1));
                }
            }
            else {
                while (i < expression.length() && expression[i] >= '0' && expression[i] <= '9') {
                    value = value * 10 + (expression[i] - '0');
                    i++;
                }
            }

            bool isPoint = (i < expression.length() && expression[i] == '.');

            if (isPoint) {
                i++;
                double k = 0.1;

                while (i < expression.length() && expression[i] >= '0' && expression[i] <= '9') {
                    value += (expression[i] - '0') * k;
                    k /= 10;
                    i++;
                }
            }

            int exponent = 0;
            bool negativeExponent = false;
            if ((!isZero || isPoint) && i < expression.length() && expression[i] == 'e') {
                i++;

                if (i < expression.length() && (expression[i] == '+' || expression[i] == '-')) {
                    negativeExponent = (expression[i] == '-');
                    i++;
                }

                if (i >= expression.length() || expression[i] < '0' || expression[i] > '9') {
                    throw invalid_argument("Expected an exponent digit at position " + to_string(i + 1));
                }

                while (i < expression.length() && expression[i] >= '0' && expression[i] <= '9') {
                    exponent = exponent * 10 + (expression[i] - '0');
                    i++;
                }
            }
            if (value != 0) {
                for (int j = 0; j < exponent; j++)
                {
                    if (negativeExponent)
                        value /= 10;
                    else 
                        value *= 10;
                }
            }
            Lexeme lexeme;
            lexeme.value = value;
            lexeme.isNumber = true;
            lexeme.symbol = 0;
            lexeme.index = start;

            lexemes.push_back(lexeme);
            continue;
        }

        if (expression[i] == 'x' || expression[i] == 'y' || expression[i] == 'z' || 
            expression[i] == '+' || expression[i] == '-' || expression[i] == '*' || 
            expression[i] == '/' || expression[i] == '(' || expression[i] == ')') {
            Lexeme lexeme;
            lexeme.isNumber = false;
            lexeme.value = 0;
            lexeme.symbol = expression[i];
            lexeme.index = i;

            lexemes.push_back(lexeme);
            i++;
            continue;
        }
        throw invalid_argument("Unknown symbol at position " + to_string(i + 1));
    }
}


void TPostfix::validate() {
    if (lexemes.empty())
        throw invalid_argument("Empty expression");

    bool expectOperand = true;
    TStack<int> openBrackets;
    for (int i = 0; i < lexemes.size(); i++) {
        if (lexemes[i].isNumber || lexemes[i].symbol == 'x' || lexemes[i].symbol == 'y' || lexemes[i].symbol == 'z') {
            if (expectOperand)
                expectOperand = false;
            else
                throw invalid_argument("Missing operator at position " + to_string(lexemes[i].index + 1));
        } else if (lexemes[i].symbol == '+' || lexemes[i].symbol == '*' || lexemes[i].symbol == '/') {
            if (expectOperand)
                throw invalid_argument("Missing an operand at position " + to_string(lexemes[i].index + 1));
            else
                expectOperand = true;
        } else if (lexemes[i].symbol == '-') {
            expectOperand = true;
        } else if (lexemes[i].symbol == '(') {
            if (expectOperand)
                openBrackets.push(lexemes[i].index);
            else
                throw invalid_argument("Missing operator before '(' at position " + to_string(lexemes[i].index + 1));
        } else if (lexemes[i].symbol == ')') {
            if (openBrackets.isEmpty()) {
                throw invalid_argument("Unexpected closing bracket at position " + to_string(lexemes[i].index + 1));
            }
            if (expectOperand) {
                throw invalid_argument("Expected an operand before ')' at position " + to_string(lexemes[i].index + 1));
            }
            openBrackets.pop();
        }
    }
    if (expectOperand)
        throw invalid_argument("Missing an operand at position " + to_string(expression.length() + 1));
    if (!openBrackets.isEmpty())
        throw invalid_argument("Unclosed bracket at position " + to_string(openBrackets.top() + 1));
}

int priority(char c) {
    if (c == '+' || c == '-')
        return 1;
    else if (c == '*' || c == '/')
        return 2;
    else if (c == '!')
        return 3;
    return 0;
}


void TPostfix::buildPostfix() {
    postfix.clear();

    TStack<Lexeme> operations;
    bool expectOperand = true;
    for (int i = 0; i < lexemes.size(); i++) {
        if (lexemes[i].isNumber || lexemes[i].symbol == 'x' || lexemes[i].symbol == 'y' || lexemes[i].symbol == 'z') {
            postfix.push_back(lexemes[i]);
            expectOperand = false;
        } else if (lexemes[i].symbol == '-' && expectOperand) {
            Lexeme lexeme = lexemes[i];
            lexeme.symbol = '!';
            operations.push(lexeme);

        } else if (lexemes[i].symbol == '+' || lexemes[i].symbol == '-' || lexemes[i].symbol == '*' || lexemes[i].symbol == '/') {
            while (!operations.isEmpty() && operations.top().symbol != '(' && priority(operations.top().symbol) >= priority(lexemes[i].symbol))
                postfix.push_back(operations.pop());
            operations.push(lexemes[i]);
            expectOperand = true;
        } else if (lexemes[i].symbol == '(') {
            operations.push(lexemes[i]);
            expectOperand = true;
        } else if (lexemes[i].symbol == ')') {
            while (!operations.isEmpty() && operations.top().symbol != '(') {
                postfix.push_back(operations.pop());
            }
            operations.pop();
            expectOperand = false;
        }
    }
    while (!operations.isEmpty()) {
        postfix.push_back(operations.pop());
    }
}

double TPostfix::calculate(double x, double y, double z) {
    tokenize();
    validate();
    buildPostfix();

    TStack<double> values;
    for (int i = 0; i < postfix.size(); i++) {
        if (postfix[i].isNumber)
            values.push(postfix[i].value);
        else if (postfix[i].symbol == 'x')
            values.push(x);
        else if (postfix[i].symbol == 'y')
            values.push(y);
        else if (postfix[i].symbol == 'z')
            values.push(z);
        else if (postfix[i].symbol == '!')
            values.push(-values.pop());
        else if (postfix[i].symbol == '+') {
            double b = values.pop();
            double a = values.pop();
            values.push(a + b);
        } else if (postfix[i].symbol == '-') {
            double b = values.pop();
            double a = values.pop();
            values.push(a - b);
        } else if (postfix[i].symbol == '*') {
            double b = values.pop();
            double a = values.pop();
            values.push(a * b);
        } else if (postfix[i].symbol == '/') {
            double b = values.pop();
            double a = values.pop();
            if (b == 0.0) {
                throw invalid_argument("Division by zero at position " + to_string(postfix[i].index + 1));
            }
            values.push(a / b);
        } 
    }
    if (values.getSize() != 1)
        throw invalid_argument("Stack is not empty");
    return values.top();
}

void TPostfix::printPostfix() {
    cout << "OPZ: ";

    for (int i = 0; i < postfix.size(); i++) {
        if (i > 0)
            cout << ' ';
        if (postfix[i].isNumber)
            cout << postfix[i].value;
        else
            cout << postfix[i].symbol;
    }
    cout << '\n';
}