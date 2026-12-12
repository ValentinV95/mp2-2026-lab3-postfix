#include "arithmetic.h"

//парсер чисел
void TArithmetic::ParseNumbers(size_t& i)
{
	size_t start_number = i;
	size_t state_parser = 0;     //состояние парсера(кружки у конечного автомата)
	while (i < infix.size())
	{
		if (state_parser == 0)     //0 - начало разбора числа
		{
			if (infix[i] == '0')     //если начинается с 0
			{
				state_parser = 1;
				i++;

				if ((i < infix.size()) && (std::isdigit(static_cast<unsigned char>(infix[i]))))
				{
					std::string mes = "There should not be any numbers after the number 0, you have: " + infix.substr(start_number, i - start_number);
					throw std::invalid_argument(mes);
				}

				else if ((i < infix.size()) && (infix[i] == 'e' || infix[i] == 'E'))
				{
					throw std::invalid_argument("The number is misspelled, 0e doesn't exist.");
				}

				else if ((i < infix.size()) && (infix[i] == '.'))      //число вида 0.
				{
					state_parser = 2;
					i++;
				}

				else      //число просто 0
				{
					break;
				}
			}

			else if (infix[i] == '.')     //число вида .(число)  , эквивалент 0.
			{
				i++;

				if ((i < infix.size()) && (std::isdigit(static_cast<unsigned char>(infix[i]))))
				{
					state_parser = 2;
					i++;
				}

				else if ((i < infix.size()) && (infix[i] == 'e' || infix[i] == 'E'))
				{
					throw std::invalid_argument("The number is misspelled, '.e' doesn't exist.");
				}

				else
				{
					std::string mes = "The number '" + infix.substr(start_number, i - start_number) + "' is written incorrectly";
					throw std::invalid_argument(mes);
				}
			}

			else if (std::isdigit(static_cast<unsigned char>(infix[i])))    //число имеет не ноль в целой части
			{
				state_parser = 1;
				i++;
			}
		}

		else if (state_parser == 1)         //1 - число имеет ненулевую целую часть
		{
			while ((i < infix.size()) && (std::isdigit(static_cast<unsigned char>(infix[i]))))
			{
				i++;
			}



			if ((i < infix.size()) && (infix[i] == '.'))
			{
				i++;
				state_parser = 2;   //у числа с целой ненулевой частью есть дробная часть
			}

			else if ((i < (infix.size())) && (infix[i] == 'e' || infix[i] == 'E'))
			{
				state_parser = 3;     //число имеет в себе e
				i++;
			}

			else      //конец числа
			{
				break;
			}
		}

		else if (state_parser == 2)     //2 - у числа с ненулевой или нулевой целой частью есть дробная часть
		{
			while ((i < infix.size()) && (std::isdigit(static_cast<unsigned char>(infix[i]))))
			{
				i++;
			}

			if ((i < infix.size()) && (infix[i] == 'e' || infix[i] == 'E'))
			{
				state_parser = 3;
				i++;
			}

			else if ((i < infix.size()) && ((infix[i] == '.') || (infix[i] == ',')))
			{
				std::string mes = "The fractional part cannot contain 2 dots, you have: " + infix.substr(start_number, i - start_number);
				throw std::invalid_argument(mes);
			}

			else
			{
				break;
			}
		}

		else if (state_parser == 3)      //3 - число имеет в себе e
		{
			if ((i < infix.size()) && ((infix[i] == '+') || (infix[i] == '-')))
			{
				state_parser = 4;
				i++;
			}

			else if ((i < infix.size()) && (std::isdigit(static_cast<unsigned char>(infix[i]))))
			{
				state_parser = 5;
				i++;
			}

			else
			{
				std::string mes = "The number is written incorrectly and cannot be read: " + infix.substr(start_number, i - start_number);
				throw std::invalid_argument(mes);
			}
		}

		else if (state_parser == 4)      //число после e- или после e+ / e
		{
			if ((i < infix.size()) && (std::isdigit(static_cast<unsigned char>(infix[i]))))
			{
				state_parser = 5;
				i++;
			}

			else
			{
				std::string mes = "The number is written incorrectly and cannot be read: " + infix.substr(start_number, i - start_number);
				throw std::invalid_argument(mes);
			}
		}

		else if (state_parser == 5)      //число после e имеет числа
		{
			while ((i < infix.size()) && (std::isdigit(static_cast<unsigned char>(infix[i]))))
			{
				i++;
			}

			if ((i < infix.size()) && (infix[i] == 'e' || infix[i] == 'E' || (infix[i] == '.')))
			{
				std::string mes = "The fractional part cannot contain 2 dots or 2 e, you have: " + infix.substr(start_number, i - start_number);
				throw std::invalid_argument(mes);
			}

			else
			{
				break;
			}
		}
	}

	if ((state_parser == 1) || (state_parser == 2) || (state_parser == 5))
	{
		lexems.emplace_back(Type::Number, infix.substr(start_number, i - start_number), start_number);
		return;
	}

	else
	{
		std::string mes = "The number is written incorrectly and cannot be read: " + infix.substr(start_number, i - start_number);
		throw std::invalid_argument(mes);
	}
}

//парсер переменных
void TArithmetic::ParseVariable(size_t& i)
{
	size_t start_number = i;
	while ((i < infix.size()) && (std::isalnum(static_cast<unsigned char>(infix[i]))))
	{
		i++;
	}

	operands.emplace(infix.substr(start_number, (i - start_number)), -1);
	lexems.emplace_back(Type::Variable, infix.substr(start_number, (i - start_number)), start_number);
	return;
}

//валидация данных
void TArithmetic::Validate()
{
	if (lexems.empty())
		throw std::invalid_argument("Expression is empty");

	if (lexems[0].type_lexem == Type::Binary_op || lexems[0].type_lexem == Type::Close_bracket)
	{
		std::string mes = "Expression can not start with operator or ')' at position " + std::to_string(lexems[0].position);
		throw std::invalid_argument(mes);
	}

	if (lexems[lexems.size() - 1].type_lexem == Type::Binary_op || lexems[lexems.size() - 1].type_lexem == Type::Unary_op || lexems[lexems.size() - 1].type_lexem == Type::Open_bracket)
	{
		std::string mes = "Expression can not end with operator or '(' at position " + std::to_string(lexems[lexems.size() - 1].position);
		throw std::invalid_argument(mes);
	}

	for (size_t i = 0; i < (lexems.size() - 1); i++)
	{
		Type curr_lex = lexems[i].type_lexem;
		Type next_lex = lexems[i + 1].type_lexem;

		if ((curr_lex == Type::Binary_op) || (curr_lex == Type::Unary_op))
		{
			if ((next_lex == Type::Binary_op) || (next_lex == Type::Close_bracket))
			{
				std::string mes = "Missing operand after operator at position " + std::to_string(lexems[i + 1].position);
				throw std::invalid_argument(mes);
			}
		}

		else if ((curr_lex == Type::Number) || (curr_lex == Type::Variable) || (curr_lex == Type::Close_bracket))
		{
			if ((next_lex == Type::Number) || (next_lex == Type::Variable) || (next_lex == Type::Open_bracket))
			{
				std::string mes = "Missing operator at position " + std::to_string(lexems[i + 1].position);
				throw std::invalid_argument(mes);
			}
		}

		else if (curr_lex == Type::Open_bracket)
		{
			if ((next_lex == Type::Binary_op) || (next_lex == Type::Close_bracket))
			{
				std::string mes = "Invalid lexem after '(' at position " + std::to_string(lexems[i + 1].position);
				throw std::invalid_argument(mes);
			}
		}
	}
}

//парсер лексем
void TArithmetic::Parse() {
	int count_bracket = 0;
	size_t last_pos_bracket = 0;
	size_t i = 0;

	while (i < infix.size())   //цикл по всем элементам строки
	{
		if (infix[i] == ' ')
		{
			i++;
			continue;
		}

		if ((infix[i] == '-') && (lexems.empty() || (lexems.back().type_lexem == Type::Open_bracket) || (lexems.back().type_lexem == Type::Binary_op)))    //проверка на унарный минус
		{
			lexems.emplace_back(Type::Unary_op, "~", i);
			i++;
		}

		else if ((infix[i] == '+') || (infix[i] == '*') || (infix[i] == '/') || (infix[i] == '-'))   //проверка на операцию
		{
			lexems.emplace_back(Type::Binary_op, std::string(infix, i, 1), i);
			i++;
		}

		else if (infix[i] == '(')   //проверка на открывающуюся скобку
		{
			lexems.emplace_back(Type::Open_bracket, "(", i);
			count_bracket++;
			last_pos_bracket = i;
			i++;
		}

		else if (infix[i] == ')')   //проверка на закрывающуюся скобку
		{
			count_bracket--;
			last_pos_bracket = i;

			if (count_bracket < 0)
			{
				std::string mes = "One extra closing bracket in place of " + std::to_string(last_pos_bracket);
				throw std::invalid_argument(mes);
			}

			lexems.emplace_back(Type::Close_bracket, ")", i);
			i++;
		}

		else if (std::isalpha(static_cast<unsigned char>(infix[i])))   //проверка на переменную
		{
			ParseVariable(i);
		}

		else if ((std::isdigit(static_cast<unsigned char>(infix[i]))) || infix[i] == '.')   //проверка на число
		{
			ParseNumbers(i);
		}

		else
		{
			std::string mes = "Unknown symbol in arithmetic expression at " + std::to_string(i) + " place";
			throw std::invalid_argument(mes);
		};
	};

	if (count_bracket != 0)
	{
		std::string mes = "Incorrect number of brackets, there are unclosed brackets starting from " + std::to_string(last_pos_bracket);
		throw std::invalid_argument(mes);
	}

	Validate();
};

//перевод в постфиксную
void TArithmetic::toPostfix() {
	TStack<Lexem_type> stack_postfix(lexems.size());
	postfix.clear();

	for (size_t i = 0; i < lexems.size(); i++)      //перевод в постфиксную
	{
		if ((lexems[i].type_lexem == Type::Number) || (lexems[i].type_lexem == Type::Variable))
		{
			postfix.push_back(lexems[i]);
		}

		else if (lexems[i].type_lexem == Type::Open_bracket)
		{
			stack_postfix.Push(lexems[i]);
		}

		else if ((lexems[i].type_lexem == Type::Binary_op) || (lexems[i].type_lexem == Type::Unary_op))
		{
			while ((!stack_postfix.IsEmpty()) && (priority_op[stack_postfix.Top().name_lexem] >= priority_op[lexems[i].name_lexem]))
			{
				postfix.push_back(stack_postfix.Top());
				stack_postfix.Pop();
			}

			stack_postfix.Push(lexems[i]);
		}

		else if (lexems[i].type_lexem == Type::Close_bracket)
		{
			while ((!stack_postfix.IsEmpty()) && (stack_postfix.Top().type_lexem != Type::Open_bracket))
			{
				postfix.push_back(stack_postfix.Top());
				stack_postfix.Pop();
			}

			stack_postfix.Pop();
		}
	}

	while (!stack_postfix.IsEmpty())    //выгружаем оставшиеся операции в постфиксную
	{
		postfix.push_back(stack_postfix.Top());
		stack_postfix.Pop();
	}
};

//вычисление результата
double TArithmetic::Calculate(const std::map<std::string, double>& values)
{
	TStack<double> stack_calc(postfix.size());

	for (size_t i = 0; i < postfix.size(); i++)     //проход по всем лексемам
	{
		Lexem_type curr_el = postfix[i];

		if (curr_el.type_lexem == Type::Number)
		{
			stack_calc.Push(std::stod(curr_el.name_lexem));
		}

		else if (curr_el.type_lexem == Type::Variable)
		{
			auto el_var = values.find(curr_el.name_lexem);
			if (el_var == values.end())
			{
				std::string mes = "Value for variable '" + curr_el.name_lexem + "' is not provided";
				throw std::invalid_argument(mes);
			}

			stack_calc.Push(el_var->second);
		}

		else if (curr_el.type_lexem == Type::Unary_op)
		{
			double last_el = stack_calc.Top();
			stack_calc.Pop();
			stack_calc.Push(-last_el);
		}

		else if (curr_el.type_lexem == Type::Binary_op)
		{
			double right = stack_calc.Top();
			stack_calc.Pop();
			double left = stack_calc.Top();
			stack_calc.Pop();

			if (curr_el.name_lexem == "+") {
				stack_calc.Push(left + right);
			}

			else if (curr_el.name_lexem == "-") {
				stack_calc.Push(left - right);
			}

			else if (curr_el.name_lexem == "*") {
				stack_calc.Push(left * right);
			}

			else if (curr_el.name_lexem == "/") {
				if (right == 0.0)
					throw std::invalid_argument("Division by zero is prohibited");

				stack_calc.Push(left / right);
			}
		}
	}

	return stack_calc.Top();
};