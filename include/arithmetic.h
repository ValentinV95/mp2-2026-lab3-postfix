#ifndef __ARITHMETIC_H__
#define __ARITHMETIC_H__

#include <iostream>
#include <stdexcept>
#include <vector>
#include <algorithm>
#include <string>
#include <map>
#include <cctype>
#include "stack.h"

enum struct Type{   //тип лексемы
	Number = 0,
	Variable,
	Unary_op,
	Binary_op,
	Open_bracket,
	Close_bracket
};

//класс лексем
struct Lexem_type {
	Type type_lexem;
	std::string name_lexem;           //сама лексема
	int position;                     //позиция в инфиксной форме начала лексемы

	Lexem_type() = default;
	Lexem_type(Type t, const std::string& name, size_t pos): type_lexem(t), name_lexem(name), position(pos) { }
};

class TArithmetic {
	std::string infix;                              //инфиксная форма
	std::vector<Lexem_type> postfix;                     //постфиксная форма
	std::vector<Lexem_type> lexems;                      //вектор лексем
	std::map<std::string, double> operands;         //операнды(переменные) с именем и значением
	std::map<std::string, int> priority_op          //приоритет опреаций при вычислении в постфиксе
	{
		{"+", 1}, {"-", 1}, {"*", 2}, {"/", 2}, {"~", 3}, {"(", 0}, {")", 123} 
	};

	void ParseNumbers(size_t& i);

	void ParseVariable(size_t& i);

	void Validate();

	void Parse();

	void toPostfix();

public:
	TArithmetic(const std::string& expression) : infix(expression)
	{
		Parse();
		toPostfix();
	}

	std::string GetInfix() const { return infix; }

	std::string GetPostfix() const
	{
		std::string res;
		for (size_t i = 0; i < postfix.size(); i++)
		{
			if (i > 0) 
				res += ' ';

			res += postfix[i].name_lexem;
		}

		return res;
	}

	std::vector<std::string> GetOperands() const
	{
		std::vector<std::string> names;
		
		for (const auto& pair : operands)
		{
			names.push_back(pair.first);
		}
		
		return names;
	}

	double Calculate(const std::map<std::string, double>& values = {});
};


#endif