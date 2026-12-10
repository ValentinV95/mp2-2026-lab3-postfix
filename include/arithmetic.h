// объ€вление функций и классов дл€ вычислени€ арифметических выражений
#ifndef __ARITHMETIC_H__
#define __ARITHMETIC_H__

#include <string>
#include <vector>
#include <map>
#include "stack.h"

using namespace std;

enum Lextype { NUMBER, VARIABLE, OPERATION, UNARYMINUS, OPENBR, CLOSEBR};

class TLexem {
public:
	string name;
	Lextype type;
	int pos;
	double value;

	TLexem() {
		name = "";
		type = NUMBER;
		pos = 0;
		value = 0;
	}

	TLexem(string n, Lextype t, int p, double v) {
		name = n;
		type = t;
		pos = p;
		value = v;
	}
};

class TExpError {
public:
	string msg;
	int pos;
	string lexem;

	TExpError(string m, int p, string l) {
		msg = m;
		pos = p; 
		lexem = l;
	}
};

class TPostfix {
private:
	string infix;
	vector<TLexem> lexems;
	vector<TLexem> postfix;
	map<string, int> priority;

	void Parse();
	void Check();
	void ToPostfix();

public:
	TPostfix(string infx);

	string GetInfix() const;
	string GetPostfix() const;
	vector<string> GetOperands() const;
	double Calculate(const map<string, double>& values);
};

double StringToNumber(const string& s);

#endif 
