// реализация пользовательского приложения

#include <iostream>
#include <string>
#include "arithmetic.h"

int main() {
    std::string input;

    std::cout << "infix to postfix calculator\n";
    std::cout << "type 'exit' or to quit.\n\n";

    while (true) {
        std::cout << "> ";
        std::getline(std::cin, input);

        if (input == "exit" || input == "quit") {
            break;
        }

        if (input.empty()) {
            continue;
        }

        try {
            TPostfix calc(input);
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

    std::cout << "dosvidaniya\n";
    return 0;
}