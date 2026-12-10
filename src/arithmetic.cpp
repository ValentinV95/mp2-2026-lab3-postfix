// реализация функций и классов для вычисления арифметических выражений

#include "arithmetic.h"
#include <stdexcept>


TPostfix::TPostfix(string _infix) {
	infix = _infix;
	Parse();
	ToPostfix();
}

int TPostfix::GetPriority(string op) {
	if (op == "~")
		return 3;
	if (op == "*" || op == "/")
		return 2;
	if (op == "+" || op == "-")
		return 1;
	return 0;//для (
}

string TPostfix::GetInfix() const {
	return infix;
}

string TPostfix::GetPostfix() const {
	string res;
	int p = postfix.size();
	for (int i = 0; i < p; i++){
		if (i > 0)
			res += " ";
		res += postfix[i].name;
	}

	return res;
}

vector<string> TPostfix::GetOperands() const
{
	vector<string> res;
	for (int i = 0; i < lexems.size(); i++) {
		if (lexems[i].type == VARIABLE) {
			bool f = false;
			for (int j = 0; j < res.size(); j++) {
				if (res[j] == lexems[i].name)
					f = true;
			}
			if (!f)
				res.push_back(lexems[i].name);
		}
	}
	return res;
}


string IntInString(int num) {
	if (num == 0)
		return "0";
	bool isNegative = false;
	if (num < 0) {
		isNegative = true;
		num = -num;
	}

	string dig = "0123456789";
	string res = "";

	while (num > 0) {
		int lastDigit = num % 10;
		char c = dig[lastDigit];
		res = c + res;
		num = num / 10;
	}

	if (isNegative)
		res = "-" + res;
	return res;
}



void TPostfix::Error(int pos, string message) {
	string t = IntInString(pos + 1);
	string text = "error at position " + t;

	int in = infix.size();
	if (pos >= 0 && pos < in) {
		text += ", symbol ";
		text += infix[pos];
	}
	text += ": " + message;
	throw invalid_argument(text);
}

int TPostfix::ReadNumber(int pos) {
	int n = infix.size();
	int status = 0;
	int i = pos;

	while (i < n) {
		char c = infix[i];
		bool digit = false;
		if (c >= '0' && c <= '9') {
			digit = true;
		}
		int next = -1;//следующее состояние

		if (status == 0) {
			if (c == '0')
				next = 2; //0
			else if (digit)
				next = 1; //целая часть
		}

		else if (status == 1) {
			if (digit)
				next = 1;
			else if (c == '.')
				next = 3;//после точки
			else if (c == 'e')
				next = 5;//после е
		}

		else if (status == 2) {
			if (c == '.')
				next = 3;
			else if (c == 'e')
				next = 5;
		}

		else if (status == 3) {
			if (digit)
				next = 4;//дробная часть
		}

		else if (status == 4) {
			if (digit)
				next = 4;
			else if (c == 'e')
				next = 5;
		}

		else if (status == 5) {
			if (digit)
				next = 7;//порядок
			else if (c == '+' || c == '-')
				next = 6;//знак порядка
		}

		else if (status == 6) {
			if (digit)
				next = 7;
		}

		else if (status == 7) {
			if (digit)
				next = 7;
		}

		if (next == -1)
			break;

		status = next;
		i++;
	}

	if (status != 1 && status != 2 && status != 4 && status != 7) {
		Error(i, "wrong number");
	}
	return i;


}



void TPostfix::Parse() {
	int n = infix.size();
	bool leftOp = false;//есть ли слева число, переменная или )
	int count = 0;//счетчик скобок
	int lastPos = 0;
	int i = 0;

	while (i < n)
	{
		char c = infix[i];
		lastPos = i;
		string name = "";
		name += c;

		if ((c >= '0' && c <= '9') || c == '.') {
			if (leftOp)
				Error(i, "operation is missing");

			int end = ReadNumber(i); //где число закончилось
			string str = "";
			for (int j = i; j < end; j++)
				str += infix[j];
			lexems.push_back(Lexem(str, NUMBER));
			i = end;
			leftOp = true;
		}

		else if (c == 'x' || c == 'y' || c == 'z') {
			if (leftOp)
				Error(i, "operation is missing");
			lexems.push_back(Lexem(name, VARIABLE));
			leftOp = true;
			i++;
		}

		else if (c == '(') {
			if (leftOp)
				Error(i, "operation is missing");

			lexems.push_back(Lexem("(", OPEN));
			count++;
			leftOp = false;
			i++;
		}

		else if (c == ')') {
			if (!leftOp)
				Error(i, "operand is missing");
			count--;
			if (count < 0)
				Error(i, "extra closing bracket");

			lexems.push_back(Lexem(")", CLOSE));
			leftOp = true;
			i++;
		}

		else if (c == '-') {
			if (leftOp)
				lexems.push_back(Lexem("-", BINARY));
			else
				lexems.push_back(Lexem("~", UNARY));
			leftOp = false;
			i++;
		}

		else if (c == '+' || c == '*' || c == '/') {
			if (!leftOp)
				Error(i, "operand is missing");
			lexems.push_back(Lexem(name, BINARY));
			leftOp = false;
			i++;

		}

		else
			Error(i, "unknown symbol");
	}
	if (lexems.size() == 0)
		throw invalid_argument("expression is empty");
	if (count > 0)
		Error(lastPos, "not all brackets are closed");
	if (!leftOp)
		Error(lastPos, "operand is missing at the end");

}


void TPostfix::ToPostfix() {
	TStack<Lexem> st;

	for (int i = 0; i < lexems.size(); i++) {
		Lexem l = lexems[i];

		if(l.type == NUMBER || l.type == VARIABLE)
			postfix.push_back(l);

		else if (l.type == OPEN || l.type == UNARY)
			st.Push(l);

		else if (l.type == CLOSE) {
			while (st.Top().type != OPEN)
				postfix.push_back(st.Pop());
			st.Pop();//убираем открывающуюся скобку
		}
		else//binary
		{
			while (!st.IsEmpty()) {
				Lexem topL = st.Top();
				if (GetPriority(topL.name) < GetPriority(l.name))
					break;
				postfix.push_back(st.Pop());
			}
				
			st.Push(l);
		}
	}
	while (!st.IsEmpty())
		postfix.push_back(st.Pop());
}


double TPostfix::Calculate(double x, double y, double z) {
	TStack<double> st;
	for (int i = 0; i < postfix.size(); i++) {
		Lexem l = postfix[i];

		if (l.type == NUMBER) {
			double num = stod(l.name);
			st.Push(num);
		}

		else if (l.type == VARIABLE) {
			if (l.name == "x")
				st.Push(x);
			else if (l.name == "y")
				st.Push(y);
			else if (l.name == "z")
				st.Push(z);
		}

		else if (l.type == UNARY)
		{
			double a = st.Pop();
			st.Push(-a);
		}

		else {//binary
			double y = st.Pop();
			double x = st.Pop();

			if (l.name == "+")
				st.Push(x + y);
			else if (l.name == "-")
				st.Push(x - y);
			else if (l.name == "*")
				st.Push(x * y);
			else {
				if (y == 0)
					throw runtime_error("division by 0");
				st.Push(x / y);
			}


		}
		
	}
	return st.Pop();
}
