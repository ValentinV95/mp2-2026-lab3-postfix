// реализация пользовательского приложения
#include <iostream>
#include "arithmetic.h"

using namespace std;

int main() {

    string input_line;

    cout << "Calculator" << endl;
    cout << "Operations: +, -, *, /" << endl;
    cout << "Use dot for decimals (e.g., 3.14)" << endl;
    cout << "Variables: single letters only (e.g., x, y, z)" << endl;
    cout << "Use spaces if you want" << endl;
    cout << "Unary minus must be in brackets (e.g., 2 * (-3))" << endl;
    cout << "Type 'exit' to stop" << endl;

    while (true) {

        cout << "\nEnter expression: ";

        if (!getline(cin, input_line)) {
            break;
        }

        if (input_line == "exit") {
            break;
        }
        
        if (input_line.empty()) {
            continue;
        }

        try {
            TPostfix my_calc(input_line);

            cout << "Postfix: " << my_calc.GetPost() << endl;
            cout << "Result: " << my_calc.calculate() << endl;
        }
        catch (const exception& e) {
            cout << "Error: " << e.what() << endl;
        }
    }

    return 0;
}