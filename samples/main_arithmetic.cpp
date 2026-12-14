// реализация пользовательского приложения

#include <iostream>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
#include "arithmetic.h"

static bool ReadExpression(std::string& line)
{
    std::cout << "Expression (empty line to exit): ";
    std::getline(std::cin, line);
    return !line.empty();
}

static double ReadValue(const std::string& name)
{
    std::string line;
    std::cout << name << " = ";
    std::getline(std::cin, line);

    std::istringstream input(line);
    double value = 0.0;
    if (!(input >> value))
        throw std::runtime_error("not a number");

    return value;
}

static std::map<std::string, double> ReadValues(const std::vector<std::string>& names)
{
    std::map<std::string, double> values;

    for (std::size_t i = 0; i < names.size(); i++)
        values[names[i]] = ReadValue(names[i]);

    return values;
}

static void ProcessExpression(const std::string& line)
{
    int error = TPostfix::FindError(line);

    if (error != -1)
        std::cout << "Error at position " << error + 1 << std::endl;
    else
    {
        TPostfix expression(line);
        std::cout << "Postfix form: " << expression.GetPostfix() << std::endl;

        std::map<std::string, double> values = ReadValues(expression.GetVariables());
        double result = expression.Calculate(values);
        std::cout << "Result: " << result << std::endl;
    }
}


int main() {
    std::string line;
    while(ReadExpression(line))
    {
        try
        {
            ProcessExpression(line);
        }
        catch (const std::exception& e)
        {
            std::cout << "Error: " << e.what() << std::endl;
        }
	}

    return 0;
}
