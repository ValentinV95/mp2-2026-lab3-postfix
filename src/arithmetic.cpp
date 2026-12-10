// ���������� ������� � ������� ��� ���������� �������������� ���������
#include "arithmetic.h"
#include "stack.h"
#include <cstdlib>
#include <cctype>
#include <cmath>
#include <iostream>
#include <sstream>
#include <stdexcept>

using std::cout;
using std::endl;
using std::invalid_argument;
using std::runtime_error;
using std::string;
using std::stringstream;

TPostfix::TPostfix(const string& expr){
    expression = expr;
    if(expression.empty())
        ThrowError("Пустое выражение", 0);
    ConvertToPostfix();
}

void TPostfix::ThrowError(const string& message, int position) const{
    stringstream text;
    text << message << ". Позиция: " << position + 1;
    throw invalid_argument(text.str());
}

bool TPostfix::IsFunction(const string& value) const{
    return value == "sin" || value == "cos" || value == "sqrt" || value == "abs" || value == "log";
}

bool TPostfix::IsOperator(const string& value) const{
    return value == "+" || value == "-" || value == "*" || value == "/" || value == "u+" || value == "u-";
}

int TPostfix::Priority(const string& operation) const{
    if(operation == "u+" || operation == "u-") return 3;
    if(operation == "*" || operation == "/") return 2;
    if(operation == "+" || operation == "-") return 1;
    return 0;
}

void TPostfix::AddToken(const string& value, int position){
    postfix.push_back(Token(value, position));
}

void TPostfix::ConvertToPostfix(){
    TStack<Token> operations(expression.size() + 1);
    bool needOperand = true;
    size_t i = 0;
    while(i < expression.size()){
        unsigned char ch = static_cast<unsigned char>(expression[i]);

        if(std::isspace(ch)){
            ++i;
            continue;
        }
        if(std::isdigit(ch) || expression[i] == '.')
        {
            if (!needOperand)
                ThrowError("Пропущен знак операции", static_cast<int>(i));

            const char* begin = expression.c_str() + i;
            char* end = 0;
            std::strtod(begin, &end);
            if (end == begin)
                ThrowError("Некорректное число", static_cast<int>(i));

            string number(begin, end - begin);
            AddToken(number, static_cast<int>(i));
            i += number.size();
            needOperand = false;
            continue;
        }

        if(std::isalpha(ch)){
            if(!needOperand)
                ThrowError("Пропущен знак операции", static_cast<int>(i));

            size_t start = i;
            while(i < expression.size() && std::isalpha(static_cast<unsigned char>(expression[i])))
                ++i;
            string name = expression.substr(start, i - start);
            if (name == "x" || name == "y" || name == "z"){
                AddToken(name, static_cast<int>(start));
                needOperand = false;
            }
            else if (IsFunction(name)){
                size_t next = i;
                while(next < expression.size() && std::isspace(static_cast<unsigned char>(expression[next])))
                    ++next;
                if(next >= expression.size() || expression[next] != '(')
                    ThrowError("После функции должна идти скобка", static_cast<int>(start));
                operations.Push(Token(name, static_cast<int>(start)));
            }
            else
                ThrowError("Неизвестное имя", static_cast<int>(start));
            continue;
        }

        if(expression[i] == '('){
            if(!needOperand)
                ThrowError("Пропущен знак операции", static_cast<int>(i));
            operations.Push(Token("(", static_cast<int>(i)));
            ++i;
            needOperand = true;
            continue;
        }

        if(expression[i] == ')'){
            if(needOperand)
                ThrowError("Перед закрывающей скобкой отсутствует операнд", static_cast<int>(i));
            bool foundOpen = false;
            while(!operations.IsEmpty()){
                Token top = operations.Pop();
                if(top.value == "("){
                    foundOpen = true;
                    break;
                }
                AddToken(top.value,top.position);
            }
            if(!foundOpen)
                ThrowError("Лишняя закрывающая скобка", static_cast<int>(i));

            if(!operations.IsEmpty() && IsFunction(operations.Top().value)){
                Token function = operations.Pop();
                AddToken(function.value, function.position);
            }
            ++i;
            needOperand = false;
            continue;
        }

        string operation(1, expression[i]);
        if(operation == "+" || operation == "-"){
            if(needOperand)
                operation = (operation == "+") ? "u+" : "u-";
        }
        else if(operation == "*" || operation == "/")
        {
            if(needOperand)
                ThrowError("Ожидался операнд", static_cast<int>(i));
        }
        else
            ThrowError("Недопустимый символ", static_cast<int>(i));
        if(operation == "u+" || operation == "u-")
        {
            operations.Push(Token(operation, static_cast<int>(i)));
            needOperand = true;
        }
        else
        {
            while(!operations.IsEmpty() && IsOperator(operations.Top().value) && Priority(operations.Top().value) >= Priority(operation))
            {
                Token top = operations.Pop();
                AddToken(top.value, top.position);
            }
            operations.Push(Token(operation, static_cast<int>(i)));
            needOperand = true;
        }
        ++i;
    }

    if(needOperand)
        ThrowError("Выражение не завршено", static_cast<int>(expression.size() - 1));

    while(!operations.IsEmpty()){
        Token top = operations.Pop();
        if(top.value == "(")
            ThrowError("Не закрыта скобка", top.position);
        if(IsFunction(top.value) || IsOperator(top.value))
            AddToken(top.value, top.position);
    }
}

double TPostfix::calculate(double x, double y, double z) const
{
    TStack<double> numbers(postfix.size() + 1);
    for(size_t i = 0;i < postfix.size();i++){
        string value = postfix[i].value;
        if(value == "x")
            numbers.Push(x);
        else if(value == "y")
            numbers.Push(y);
        else if(value == "z")
            numbers.Push(z);
        else if(IsOperator(value))
        {
            if(value == "u+" || value == "u-"){
                if(numbers.GetSize() < 1)
                    ThrowError("Недостаточно операндов", postfix[i].position);
                double a = numbers.Pop();
                numbers.Push(value == "u-" ? -a :a);
            }
            else{
                if(numbers.GetSize() < 2)
                    ThrowError("Недостаточно операндов", postfix[i].position);
                double b = numbers.Pop();
                double a = numbers.Pop();
                if(value == "+") numbers.Push(a + b);
                else if(value == "-") numbers.Push(a - b);
                else if(value == "*") numbers.Push(a * b);
                else{
                    if(b == 0.0)
                        ThrowError("Деление на ноль", postfix[i].position);
                    numbers.Push(a/b);
                }
            }
        }
        else if(IsFunction(value))
        {
            if(numbers.GetSize() < 1)
                ThrowError("Недостаточно аргументов функции", postfix[i].position);
            double a = numbers.Pop();
            if(value == "sin") numbers.Push(std::sin(a));
            else if(value == "cos") numbers.Push(std::cos(a));
            else if(value == "abs") numbers.Push(std::fabs(a));
            else if(value == "sqrt"){
                if(a < 0.0) ThrowError("Корень из отрицательного числа", postfix[i].position);
                numbers.Push(std::sqrt(a));
            }
            else{
                if(a <= 0.0) ThrowError("Логарифм определен только для положительных чисел", postfix[i].position);
                numbers.Push(std::log(a));
            }
        }
        else{
            char* end = 0;
            double number = std::strtod(value.c_str(), &end);
            if(end == value.c_str() || *end != '\0')
                ThrowError("Не удалось прочитать число", postfix[i].position);
            numbers.Push(number);
        }
    }
    if(numbers.GetSize() != 1)
        ThrowError("Некорректное выражение", static_cast<int>(expression.size() - 1));
    return numbers.Pop();
}

void TPostfix::printPostfix() const{
    for(size_t i = 0; i < postfix.size();i++){
        if(i != 0) cout << ' ';
        if(postfix[i].value == "u-") cout << "neg";
        else if(postfix[i].value == "u+") cout << "pos";
        else cout << postfix[i].value;
    }
    cout << endl;
}

string TPostfix::getPostfix() const{
    string result;
    for(size_t i = 0; i < postfix.size(); i++){
        if(i != 0) result += " ";
        if(postfix[i].value == "u-") result += "neg";
        else if(postfix[i].value == "u+") result += "pos";
        else result += postfix[i].value;
    }
    return result;
}