// реализация пользовательского приложения
#include"arithmetic.h"
#include <iostream>
#include <vector>

static std::string substituteVariables(const std::string& expr, std::vector<std::pair<std::string, double>>& vars) {
    std::string result;
    size_t i = 0;
    while (i < expr.size()) {
        unsigned char c = static_cast<unsigned char>(expr[i]);

        if (std::isspace(c)) { ++i; continue; }

        if (std::isdigit(c) || c == '.') {
            result += TPostfix<double>::ParseNumber(expr, i);
            result += ' ';
            continue;
        }
        if (std::isalpha(c)) {
            std::string name = TPostfix<double>::ParseIdentifier(expr, i);

            if (TPostfix<double>::isFunction(name)) {
                result += name + ' ';
                continue;
            }
            double val = 0.0;
            bool found = false;
            for (const auto& p : vars)
                if (p.first == name) { 
                    val = p.second;
                    found = true;
                    break;
                }

            if (!found) {
                std::cout << "Enter value for '" << name << "': ";
                while (!(std::cin >> val)) {
                    if (std::cin.eof())
                        throw std::runtime_error("input cancelled");
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Invalid number. Enter value for '" << name << "': ";
                }
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                vars.push_back({ name, val });
            }

            std::ostringstream oss;
            oss.precision(15);
            oss << val;
            result += "(" + oss.str() + ") ";
            continue;
        }
        result += expr[i++];
        result += ' ';
    }
    return result;
}
int main() {
    std::string str;
    std::vector<std::pair<std::string, double>> vars;
    bool hasExpression = false;
    size_t choice = 0;
    std::cout << "Calculation of arithmetic expressions\n" <<
        "You can use *, -, /, +, sin, cos, ln, sqrt.\n" <<
        "A Dot is used to separate decimals.\n";

    while (true) {
        switch (choice) {
        case 0:
            std::cout << "Enter the expression: ";
            if (!std::getline(std::cin, str)) {
                std::cout << "The program has been completed." << std::endl;
                return 0;
            }
            if (str.empty()) {
                std::cout << "The string is empty. Please enter an expression.\n";
                break;
            }
            vars.clear();
            hasExpression = true;
            break;

        case 1:
            if (!hasExpression) {
                std::cout << "No expression entered yet.\n";
                break;
            }
            try {
                std::string substituted = substituteVariables(str, vars);
                TPostfix<double> postfix(substituted);

                std::cout << "Original expression: " << postfix.GetMainStr() << std::endl;
                if (substituted != str)
                    std::cout << "After substitution:   " << substituted << std::endl;
                std::cout << "Postfix form: " << postfix.GetPFStr() << std::endl;
                std::cout << "Result: " << postfix.GetRes() << std::endl;
            }
            catch (const std::exception& e) {
                std::cout << "Error: " << e.what() << std::endl;
            }
            vars.clear();
            break;

        case 2:
            std::cout << "The program has been completed." << std::endl;
            return 0;

        default:
            std::cout << "Invalid choice, please try again.\n";
            break;
        }
        std::cout << "\n0. Enter another expression\n";
        std::cout << "1. Enter variable values and calculate\n";
        std::cout << "2. Exit\n";
        std::cout << "Choice: ";
        if(!(std::cin >> choice)) {
            std::cin.clear();
            std::cout << "Invalid input.\n";
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    std::cout << "The program has been completed." << std::endl;
    return 0;
}
