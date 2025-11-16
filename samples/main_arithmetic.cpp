#include <iostream>
#include <string>
#include "arithmetic.h"

using namespace std;

int main()
{
    setlocale(LC_ALL, "Russian");

    cout << "Калькулятор арифметических выражений" << endl;
    cout << "Поддерживаемые операции: +, -, *, /" << endl;
    cout << "Поддерживаются скобки ( )" << endl;
    cout << endl;

    string expression;

    while (true)
    {
        cout << "Введите выражение (или 'exit' для выхода): ";
        getline(cin, expression);

        if (expression == "exit" || expression == "quit")
            break;

        if (expression.empty())
            continue;

        try
        {
            TPostfix postfix(expression);

            postfix.ToPostfix();
            cout << "Постфиксная форма: " << postfix.GetPostfix() << endl;

            double result = postfix.Calculate();
            cout << "Результат: " << result << endl;
        }
        catch (const char* error)
        {
            cout << "Ошибка: " << error << endl;
        }
        catch (...)
        {
            cout << "Произошла неизвестная ошибка" << endl;
        }

        cout << endl;
    }
    return 0;
}