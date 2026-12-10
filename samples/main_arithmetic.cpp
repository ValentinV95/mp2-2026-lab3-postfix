// реализация пользовательского приложения
#include "arithmetic.h"
#include <iostream>
#include <string>
#include <stdexcept>

using std::cin;
using std::cout;
using std::endl;
using std::string;
using std::exception;

int main()
{
  string input;
  cout << "Введите арифметическое выражение:";
  std::getline(cin,input);

  try{
    TPostfix expression(input);
    double x = 0.0, y = 0.0, z = 0.0;
    if(input.find('x') != string::npos){
      cout << "Введите x: ";
      cin >> x;
    }

    if(input.find('y') != string::npos){
      cout << "Введите y: ";
      cin >> y;
    }

    if(input.find('z') != string::npos){
      cout << "Введите z: ";
      cin >> z;
    }

    cout << "Обратная польская запись: ";
    expression.printPostfix();
    cout << "Результат: " << expression.calculate(x, y, z) << endl;
  }
  catch(const exception& error){
    cout << "Ошибка" << error.what() << endl;
  }
  return 0;
}
