// реализация пользовательского приложения
#include <iostream>
#include <string>
#include <vector>
#include "arithmetic.h"

using namespace std;

int main()
{
	string str;
	cout << "Enter an expression (variables: Latin letters x, y, z; no spaces): ";
	cin >> str;

    try
    {
        TPostfix expr(str);
        cout << "Infix: " << expr.GetInfix() << endl;
        cout << "Postfix: " << expr.GetPostfix() << endl;

        double x, y, z;

        cout << "Enter x: ";
        cin >> x;

        cout << "Enter y: ";
        cin >> y;

        cout << "Enter z: ";
        cin >> z;

        cout << "Result: " << expr.Calculate(x, y, z) << endl;
    }
    catch (exception& e){
        cout << e.what() << endl;
    }


  return 0;
}
