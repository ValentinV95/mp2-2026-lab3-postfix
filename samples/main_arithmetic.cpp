// реализация пользовательского приложения

#include <iostream>
#include <string>
#include "arithmetic.h"

using namespace std;

int main()
{
    string text;
    cout << "Enter an expression: ";
    getline(std::cin, text);

    bool isX = false;
    bool isY = false;
    bool isZ = false;
    double x = 0;
    double y = 0;
    double z = 0;

    for (int i = 0; i < text.length(); i++) {
        if (text[i] == 'x')
            isX = true;
        if (text[i] == 'y')
            isY = true;
        if (text[i] == 'z')
            isZ = true;
    }

    if (isX) {
        cout << "Enter x: ";
        cin >> x;
    }
    if (isY) {
        cout << "Enter y: ";
        cin >> y;
    }
    if (isZ) {
        cout << "Enter z: ";
        cin >> z;
    }

    try {
        TPostfix expression(text);
        double result = expression.calculate(x, y, z);
        expression.printPostfix();
        cout << "Result: " << result << '\n';
    }
    catch (const exception& error) {
        cout << "Error: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
