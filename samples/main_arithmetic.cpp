// реализация пользовательского приложения
#include"arithmetic.h"
#include <clocale>

int main() {
    
    setlocale(LC_ALL, "");
    setlocale(LC_NUMERIC, "C");

    string expression;

    cout << "Калькулятор арифметических выражений" << endl;
    cout << "Поддерживаемые операции: +, -, *, /" << endl;
    cout << "Десятичный разделитель: запятая" << endl;
    cout << "Вводите выражения без пробелов" << endl;
    cout << "Для выхода введите exit" << endl;

    while (true) {
        cout << "\nВведите выражение: ";

        if (!(cin >> expression)) {
            break;
        }

        if (expression == "exit") {
            break;
        }

        try {
            TPostfix<double> postfix(expression);

            cout << "Исходное выражение: "
                << postfix.GetOriginalStr() << endl;

            cout << "Постфиксная форма: "
                << postfix.GetRPNStr() << endl;

            cout << "Результат: "
                << postfix.GetResult() << endl;
        }
        catch (const exception& e) {
            cout << "Ошибка: " << e.what() << endl;
        }
    }

    cout << "Программа завершена." << endl;

    return 0;
}
