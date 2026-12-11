#include <iostream>
#include "../include/arithmetic.h"
using namespace std;

int main() {
  try {
    TPostfix<double> postfix;
    string infix;

    cout << "Введите арифметическое выражение: ";
    getline(cin, infix);

    vector<string> leks = postfix.toleks(infix);
    cout << "Постфиксная запись: "  << postfix.toPostfix(leks) << endl;
    double result = postfix.calculate();
    cout << "Результат: " << result << endl;
  }
  catch (const exception& e) {
    cerr << "Ошибка: " << e.what() << endl;
  }
  return 0;
}