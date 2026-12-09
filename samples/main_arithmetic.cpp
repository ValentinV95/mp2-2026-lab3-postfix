// реализация пользовательского приложения
#include"arithmetic.h"
#include <iostream>
int main()
{
    std::string str;
    std::cout << "Calculation of arithmetic expressions\n" <<
        "You can use *, -, /, +, sin, cos, ln, sqrt.\n" <<
        "A Dot is used to separate decimals.\n" <<
        "Enter an expression or 0 to exit.\n";
    while (true) {
        std::cout << "\nEnter the expression: ";
        std::cin >> str;
        if ((str) != "" || str == "0") {
            break;
        }

        try {
            TPostfix<double> postfix(str);

            std::cout << "Original expression: "
                << postfix.GetMainStr() << std::endl;

            std::cout << "Postfix form: "
                << postfix.GetPFStr() << std::endl;

            std::cout << "Result: "
                << postfix.GetRes() << std::endl;
        }
        catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << std::endl;
        }
    }

    std::cout << "The program has been completed." << std::endl;

    return 0;
  return 0;
}
