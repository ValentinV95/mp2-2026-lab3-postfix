// реализация функций и классов для вычисления арифметических выражений
#include "arithmetic.h"

bool digit(char c) {
	return c >='0' && c <= '9';
}
bool letter(char c) {
	return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

int State(int state, char c) {
	bool dig = digit(c);
	if (state == 0) {
		if (c == '0') return 1;
		if (dig) return 2;
	}
	else if (state == 1) {
		if (c == '.') return 3;
		if (c == 'e') return 5;
	}
	else if (state == 2) {
		if (dig) return 2;
		if (c == '.') return 3;
		if (c == 'e') return 5;
	}
	else if (state == 3) {
		if (dig) return 4;
	}
	else if (state == 4) {
		if (dig) return 4;
		if (c == 'e') return 5;
	}
	else if (state == 5) {
		if (dig) return 7;
		if (c == '-' || c == '+') return 6;
	}
	else if (state == 6) {
		if (dig) return 7;
	}
	else if (state == 7) {
		if (dig) return 7;
	}
	return -1;
}

string ReadNumber(const string& infix, int& i) {
	int start = i;
	int state = 0;

	while (i < (int)infix.size()) {
		int next = State(state, infix[i]);
		if (next == -1) {
			break;
		}
		state = next;
		i++;
	}

	string num = "";
	for (int k = start; k < i; k++) {
		num += infix[k];
	}

	bool ok = state == 1 || state == 2 || state == 4 || state == 7;

	if (!ok) {
		if (num == "") {
			num = string(1, infix[start]);
		}
		throw TExpError("Wrong number", start, num);
	}

	if (i < (int)infix.size() && (digit(infix[i]) || infix[i] == '.')) {
		throw TExpError("Wrong number", start, num + infix[i]);
	}
	return num;
}

double ConvertNumber(const string& num, int pos) {
	try {
		return stod(num);
	}
	catch (...) {
		throw TExpError("Number is out of range", pos, num);
	}
}

double StringToNumber(const string& s) {
	int i = 0;
	bool minus = false;
	if (i < (int)s.size() && s[i] == '-') {
		minus = true;
		i++;
	}
	if (i >= (int)s.size()) {
		throw TExpError("Wrong value", 0, s);
	}
	int start = i;
	string num = ReadNumber(s, i);
	if (i != (int)s.size()) {
		throw TExpError("Wrong value", i, string(1, s[i]));
	}
	double val = ConvertNumber(num, start);
	if (minus) {
		return -val;
	}
	return val;
}

TPostfix::TPostfix(string infx) {
	infix = infx;

	priority["+"] = 1;
	priority["-"] = 1;
	priority["*"] = 2;
	priority["/"] = 2;
	priority["~"] = 3;
	priority["("] = 0;

	Parse();
	Check();
	ToPostfix();
}

void TPostfix::Parse() {
	lexems.clear();
	int n = infix.size();
	int i = 0;

	while (i < n) {
		char c = infix[i];
		if (c == ' ') {
			i++;
		}
		else if (digit(c) || c == '.') {
			int start = i;
			string num = ReadNumber(infix, i);
			lexems.push_back(TLexem(num, NUMBER, start, ConvertNumber(num, start)));
		}
		else if (letter(c)) {
			lexems.push_back(TLexem(string(1, c), VARIABLE, i, 0));
			i++;
		}
		else if (c == '+' || c == '*' || c == '/') {
			lexems.push_back(TLexem(string(1, c), OPERATION, i, 0));
			i++;
		}
		else if (c == '-') {
			bool unary = lexems.empty() || lexems.back().type == OPENBR || lexems.back().type == UNARYMINUS || lexems.back().type == OPERATION;
			if (unary) {
				lexems.push_back(TLexem("~", UNARYMINUS, i, 0));
			}
			else {
				lexems.push_back(TLexem("-", OPERATION, i, 0));
			}
			i++;
		}
		else if (c == '(') {
			lexems.push_back(TLexem("(", OPENBR, i, 0));
			i++;
		}
		else if (c == ')') {
			lexems.push_back(TLexem(")", CLOSEBR, i, 0));
			i++;
		}
		else {
			throw TExpError("Unknown symbol", i, string(1, c));
		}
	}
}

void TPostfix::Check() {
	if (lexems.empty()) {
		throw TExpError("Empty expression", 0, "");
	}

	TStack<int> openbr;
	for (int i = 0; i < (int)lexems.size(); i++) {
		TLexem tmp = lexems[i];

		if (i == 0) {
			if (tmp.type == CLOSEBR) {
				throw TExpError("Unexpected closing bracket", tmp.pos, tmp.name);
			}
			if (tmp.type == OPERATION) {
				throw TExpError("Operand expected", tmp.pos, tmp.name);
			}
		}
		else {
			TLexem prev = lexems[i - 1];

			bool after_operand = prev.type == NUMBER || prev.type == VARIABLE || prev.type == CLOSEBR;

			if (after_operand) {
				bool ok = tmp.type == OPERATION || tmp.type == CLOSEBR;
				if (!ok) {
					throw TExpError("Operation expected", tmp.pos, tmp.name);
				}
			}
			else {
				bool ok = tmp.type == NUMBER || tmp.type == VARIABLE || tmp.type == OPENBR || tmp.type == UNARYMINUS;
				if (!ok) {
					throw TExpError("Operand expected", tmp.pos, tmp.name);
				}
			}
		}

		if (tmp.type == OPENBR) {
			openbr.Push(tmp.pos);
		}
		else if (tmp.type == CLOSEBR) {
			if (openbr.IsEmpty()) {
				throw TExpError("Extra closing bracket", tmp.pos, tmp.name);
			}
			openbr.Pop();
		}
	}
	if (!openbr.IsEmpty()) {
		throw TExpError("Unclosed bracket", openbr.Top(), "(");
	}

	TLexem last = lexems.back();
	if (last.type == OPERATION || last.type == UNARYMINUS) {
		throw TExpError("Operand expected after operation", last.pos, last.name);
	}
}

void TPostfix::ToPostfix(){
	postfix.clear();
	TStack<TLexem> st;
	for (int i = 0; i < (int)lexems.size(); i++) {
		TLexem tmp = lexems[i];
		if (tmp.type == NUMBER || tmp.type == VARIABLE) {
			postfix.push_back(tmp);
		}
		else if (tmp.type == OPENBR) {
			st.Push(tmp);
		}
		else if (tmp.type == CLOSEBR) {
			while (!st.IsEmpty() && st.Top().type != OPENBR) {
				postfix.push_back(st.Pop());
			}
			if (!st.IsEmpty()) {
				st.Pop();
			}
		}
		else if (tmp.type == UNARYMINUS) {
			st.Push(tmp);
		}
		else {
			while (!st.IsEmpty() && priority[st.Top().name] >= priority[tmp.name]) {
				postfix.push_back(st.Pop());
			}
			st.Push(tmp);
		}
	}
	while (!st.IsEmpty()) {
		postfix.push_back(st.Pop());
	}
}

string TPostfix::GetInfix() const {
	return infix;
}

string TPostfix::GetPostfix() const {
	string res = "";
	for (int i = 0; i < (int)postfix.size(); i++) {
		if (i > 0) {
			res += " ";
		}
		res += postfix[i].name;
	}
	return res;
}

vector<string> TPostfix::GetOperands() const {
	vector<string> res;
	for (int i = 0; i < (int)lexems.size(); i++) {
		if (lexems[i].type != VARIABLE) {
			continue;
		}
		bool found = false;
		for (int j = 0; j < (int)res.size(); j++) {
			if (res[j] == lexems[i].name) {
				found = true;
			}
		}
		if (!found) {
			res.push_back(lexems[i].name);
		}
	}
	return res;
}

double TPostfix::Calculate(const map<string, double>& values) {
	TStack<double> st;
	for (int i = 0; i < (int)postfix.size(); i++) {
		TLexem tmp = postfix[i];
		if (tmp.type == NUMBER) {
			st.Push(tmp.value);
		}
		else if (tmp.type == VARIABLE) {
			if (values.count(tmp.name) == 0) {
				throw TExpError("No value for variable", tmp.pos, tmp.name);
			}
			st.Push(values.at(tmp.name));
		}
		else if (tmp.type == UNARYMINUS) {
			double a = st.Pop();
			st.Push(-a);
		}
		else {
			double b = st.Pop();
			double a = st.Pop();
			char op = tmp.name[0];
			if (op == '+') {
				st.Push(a + b);
			}
			else if (op == '-') {
				st.Push(a - b);
			}
			else if (op == '*') {
				st.Push(a * b);
			}
			else {
				if (b < 1e-12 && b > -1e-12) {
					throw TExpError("Division by zero", tmp.pos, tmp.name);
				}
				st.Push(a / b);
			}
		}
	}
	if (st.Size() != 1) {
		throw TExpError("Wrong expression", 0, "");
	}
	double res = st.Pop();
	if (res != res || res > 1e300 || res < -1e300) {
		throw TExpError("Result is out of range", 0, "");
	}
	return res;
}