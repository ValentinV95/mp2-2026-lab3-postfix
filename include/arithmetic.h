// объ€вление функций и классов дл€ вычислени€ арифметических выражений

#ifndef __ARITHMETIC_H__
#define __ARITHMETIC_H__

#include <string>
#include <vector>
#include "stack.h"

using namespace std;

enum LexemType {
	NUMBER,//число
	VARIABLE,//переменна€
	BINARY,//бинарна€ операци€
	UNARY,//унарный минус
	OPEN,// (
	CLOSE// )
};

struct Lexem {
	string name;
	LexemType type;

	Lexem(string _name = "", LexemType _type = NUMBER) {
		name = _name;
		type = _type;
	}
};



class TPostfix {
	string infix;
	vector<Lexem> postfix;
	vector<Lexem> lexems;
	void Parse();
	void ToPostfix();
	int ReadNumber(int pos);
	void Error(int pos, string message);
	int GetPriority(string op);

public:
	TPostfix(string _infix);

	string GetInfix() const;
	string GetPostfix() const;
	vector<string> GetOperands() const;
	double Calculate(double x, double y, double z);

};
#endif