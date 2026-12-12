#include <iostream>
#include <string>
#include "arithmetic.h"

int main()
{
	std::cout << "Arithmetic expression calculator" << std::endl;
	std::cout << "Operations supported: +, -, *, /, unary -, ( ) \n";
	std::cout << "double numbers and variables"<< std::endl;
	std::cout << "To exit, enter: exit\n" << std::endl;

	while (true)
	{
		std::string expression;
		std::cout << "Enter an expression: ";
		std::getline(std::cin, expression);

		if (expression == "exit" || expression == "EXIT")
			break;

		try
		{
			TArithmetic expr(expression);
			std::cout << "Postfix form: " << expr.GetPostfix() << std::endl;

			std::vector<std::string> operands = expr.GetOperands();

			if (operands.empty())
			{
				std::cout << "Result expression: " << expr.Calculate() << std::endl << std::endl;
			}

			else
			{
				std::map<std::string, double> values;

				for (size_t i = 0; i < operands.size(); i++)
				{
					std::string val_str;
					std::cout << operands[i] << " = ";
					std::getline(std::cin, val_str);
					values[operands[i]] = std::stod(val_str);
				}

				try
				{
					std::cout << "Result expression: " << expr.Calculate(values) << "\n";
				}

				catch (const std::exception& error)
				{
					std::cout << "Error: " << error.what() << "\n";
				}
			}
		}

		catch (const std::exception& e)
		{
			std::cout << "Error: " << e.what() << "\n\n";
		}
	}

	return 0;
}
