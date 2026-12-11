// реализация функций и классов для вычисления арифметических выражений
#include "arithmetic.h"
#include <cctype>
#include "stack.h"
#include <cmath>
#include <sstream>
#include <string>

namespace {
	bool isknownfunction(const std::string& name) {
		return name == "sin" || name == "cos" || name == "sqrt";
	}
	bool isoperator(char c) {
		return c == '-' || c == '+' || c == '/' || c == '*';
	}
	bool isparenthesis(char c) {
		return c == '(' || c == ')';
	}
	int getpriority(const std::string& op) {
		if (op == "+" || op == "-") return 1;
		if (op == "*" || op == "/") return 2;
		if (op == "~") return 3; // унарный 
		if (isknownfunction(op)) return 4;
		return 0; // для скобок 
	}
	bool isleftassoc(const std::string& op) {
		return op == "+" || op == "-" || op == "*" || op == "/";
	}
}

TPostfix::TPostfix() : infix("") {}

TPostfix::TPostfix(const std::string& s) : infix(s) {}

void TPostfix::setinfix(const std::string& s) {
	infix = s;
}

std::string TPostfix::getinfix() const {
	return infix;
}

void TPostfix::setvariable(const std::string& name, double value) {
	for (size_t i = 0; i < variables.size(); ++i) {
		if (variables[i].name == name) {
			variables[i].value = value;
			return;
		}
	}
	variables.push_back({ name, value });
}

TExprError::TExprError(const std::string& msg, size_t p)
	: std::runtime_error(msg), pos(p) {}

size_t TExprError::position() const {
	return pos;
}

std::vector<TPostfix::ExprPart> TPostfix::split() const {
	std::vector<ExprPart> parts;
	size_t i = 0;
	const size_t n = infix.size();

	while (i < n) {
		char c = infix[i];

		if (std::isspace(static_cast<unsigned char>(c))) {
			i++;
			continue;
		}

		if (std::isdigit(static_cast<unsigned char>(c)) || c == '.') {
			size_t start = i;
			bool hasdot = false;
			bool hasdigit = false;
			while (i < n && (std::isdigit(static_cast<unsigned char>(infix[i])) || infix[i] == '.')) {
				if (infix[i] == '.') {
					if (hasdot) {
						throw TExprError("bad number/two dots", start);
					}
					hasdot = true;
				}
				else {
					hasdigit = true;
				}
				++i;
			}
			if (!hasdigit) {
				throw TExprError("bad number/no number", start);
			}
			parts.push_back({ infix.substr(start, i - start), start });
			continue;
		}

		if (std::isalpha(static_cast<unsigned char>(c))) {
			size_t start = i;
			while (i < n && (std::isalpha(static_cast<unsigned char>(infix[i])) || std::isdigit(static_cast<unsigned char>(infix[i])))) {
				++i;
			}
			std::string name = infix.substr(start, i - start);
			parts.push_back({ name, start });
			continue;
		}

		if (isoperator(c) || isparenthesis(c)) {
			parts.push_back({ std::string(1, c), i });
			++i;
			continue;
		}
		throw TExprError(std::string("bad symbol: '") + c + "'", i);
	}
	return parts;
}

std::vector<TPostfix::ExprPart> TPostfix::infixtopostfix(const std::vector<ExprPart>& parts) const {
	std::vector<ExprPart> output;
	Stack<ExprPart> opstack;
	bool expectoperand = true;

	for (size_t i = 0; i < parts.size(); ++i) {
		std::string part = parts[i].text;
		size_t pos = parts[i].pos;

		if (std::isdigit(static_cast<unsigned char>(part[0])) || part[0] == '.' || (std::isalpha(static_cast<unsigned char>(part[0])) && !isknownfunction(part))) {
			if (!expectoperand) throw TExprError("missing operator", pos);
			output.push_back({ part, pos });
			expectoperand = false;
			continue;
		}

		if (isknownfunction(part) || part == "(") {
			opstack.push({ part, pos });
			expectoperand = true;
			continue;
		}

		if (part == ")") {
			bool foundopen = false;
			while (!opstack.isempty()) {
				ExprPart top = opstack.seetop();
				if (top.text == "(") {
					foundopen = true;
					break;
				}
				output.push_back(top);
				opstack.pop();
			}
			if (!foundopen) throw TExprError("no pair for the )", pos);
			opstack.pop();

			if (!opstack.isempty() && isknownfunction(opstack.seetop().text)) {
				output.push_back(opstack.seetop());
				opstack.pop();
			}
			expectoperand = false;
			continue;
		}

		if (isoperator(part[0]) || part == "~") {
			std::string op = part;
			if (op == "-" && expectoperand) {
				op = "~"; // унарный минус
			}

			while (!opstack.isempty() && opstack.seetop().text != "(") {
				ExprPart top = opstack.seetop();
				int ptop = getpriority(top.text);
				int pop = getpriority(op);

				if (ptop > pop || (ptop == pop && isleftassoc(op))) {
					output.push_back(top);
					opstack.pop();
				}
				else break;
			}
			opstack.push({ op, pos });
			expectoperand = true;
			continue;
		}
		throw TExprError("unknown token", pos);
	}

	if (expectoperand) throw TExprError("expression ends with an operator", infix.size());

	while (!opstack.isempty()) {
		if (opstack.seetop().text == "(") {
			throw TExprError("no pair for (", infix.size());
		}
		output.push_back(opstack.seetop());
		opstack.pop();
	}
	return output;
}

std::string TPostfix::getpostfix() const {
	std::vector<ExprPart> parts = split();
	std::vector<ExprPart> postfix = infixtopostfix(parts);

	std::string result = "";
	for (size_t i = 0; i < postfix.size(); ++i) {
		if (i > 0) result += " ";
		result += postfix[i].text;
	}
	return result;
}

double TPostfix::evalpostfix(const std::vector<ExprPart>& postfix_parts) const {
	Stack<double> stack;

	for (size_t i = 0; i < postfix_parts.size(); ++i) {
		std::string op = postfix_parts[i].text;
		size_t pos = postfix_parts[i].pos;

		if (std::isdigit(static_cast<unsigned char>(op[0])) || op[0] == '.') {
			stack.push(std::stod(op));
		}
		else if (std::isalpha(static_cast<unsigned char>(op[0])) && !isknownfunction(op)) {
			bool found = false;
			for (size_t j = 0; j < variables.size(); ++j) {
				if (variables[j].name == op) {
					stack.push(variables[j].value);
					found = true;
					break;
				}
			}
			if (!found) throw TExprError("unknown variable: '" + op + "'", pos);
		}
		else if (op == "~") {
			if (stack.isempty()) throw TExprError("no operand for ~", pos);
			double a = stack.seetop();
			stack.pop();
			stack.push(-a);
		}
		else if (isknownfunction(op)) {
			if (stack.isempty()) throw TExprError("no operand for " + op, pos);
			double a = stack.seetop();
			stack.pop();

			if (op == "sin") stack.push(std::sin(a));
			else if (op == "cos") stack.push(std::cos(a));
			else if (op == "sqrt") {
				if (a < 0) throw TExprError("sqrt of negative", pos);
				stack.push(std::sqrt(a));
			}
		}
		else {
			if (stack.size() < 2) throw TExprError("no operand for " + op, pos);

			double b = stack.seetop(); stack.pop();
			double a = stack.seetop(); stack.pop();

			if (op == "+") stack.push(a + b);
			else if (op == "-") stack.push(a - b);
			else if (op == "*") stack.push(a * b);
			else if (op == "/") {
				if (b == 0) throw TExprError("divide by 0", pos);
				stack.push(a / b);
			}
			else throw TExprError("unknown operator " + op, pos);
		}
	}
	if (stack.size() != 1) {
		throw TExprError("incorrect expression", infix.size());
	}
	return stack.seetop();
}

double TPostfix::calculate() const {
	std::vector<ExprPart> parts = split();
	std::vector<ExprPart> postfix = infixtopostfix(parts);
	return evalpostfix(postfix);
}