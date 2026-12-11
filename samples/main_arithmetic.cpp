// реализация пользовательского приложения
#include <iostream>
#include <string>
#include <sstream>
#include "arithmetic.h"

int main() {
    std::string input;
    TPostfix calc;

    std::cout << "infix to postfix calculator\n";
    std::cout << "type 'let a = 5' to define a variable.\n";
    std::cout << "type 'exit' or 'quit' to quit.\n\n";

    while (std::getline(std::cin, input)) {
        if (input == "exit" || input == "quit") break;
        if (input.empty()) continue;
        if (input.find("let ") == 0) {
            std::stringstream ss(input);
            std::string kw, name, eq;
            double val;
            ss >> kw >> name >> eq >> val;
            if (ss) {
                calc.setvariable(name, val);
                std::cout << "variable '" << name << "' set to " << val << "\n";
            }
            else {
                std::cout << "invalid syntax. use: let a = 5\n";
            }
            continue;
        }

        try {
            calc.setinfix(input);
            std::cout << "postfix:   " << calc.getpostfix() << "\n";
            std::cout << "result:    " << calc.calculate() << "\n";
        }
        catch (const TExprError& e) {
            std::cout << "expression error at position " << e.position() << ": " << e.what() << "\n";
        }
        catch (const std::exception& e) {
            std::cout << "error: " << e.what() << "\n";
        }
    }
    return 0;
}