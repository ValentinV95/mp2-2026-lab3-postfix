// реализация пользовательского приложения
#include <iostream>
#include <map>
#include <string>
#include <vector>
#include "arithmetic.h"

using namespace std;

int main()
{
	while (true) {
		string expr;
		cout << "Enter an expression (empty line to exit)\n";
		getline(cin, expr);
		if (expr == "") {
			break;
		}
		try {
			TPostfix p(expr);
			cout << "Postfix: " << p.GetPostfix() << "\n";
			map<string, double> values;
			vector<string> vars = p.GetOperands();
			for (int i = 0; i < (int)vars.size(); i++) {
				string s;
				cout << vars[i] << " = ";
				getline(cin, s);
				values[vars[i]] = StringToNumber(s);
			}
			cout << "Result: " << p.Calculate(values) << "\n";
		}
		catch (TExpError& e) {
			cout << "Error: " << e.msg << ", position " << e.pos;
			if (e.lexem != "") {
				cout << ", symbol ' " << e.lexem << "'";
			}
			cout << "\n";
		}
		catch (...) {
			cout << "Invalid input" << "\n";
		}
	}
	return 0;
}
