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
		return c == '-' || c == '+' || c == '/'|| c == '*';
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
			while (i < n && std::isalpha(static_cast<unsigned char>(infix[i]))) {
				++i;
			}
			std::string name = infix.substr(start, i - start);
			if (!isknownfunction(name)) {
				throw TExprError("unknown function: '" + name + "'", start);
			}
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

std::string TPostfix::infixtopostfix(const std::vector<ExprPart>& parts) const {
	std::vector<std::string> output; 
	Stack<std::string> opstack;      	
	bool expectoperand = true;

	for (size_t i = 0; i < parts.size(); ++i) {
		std::string part = parts[i].text;

		if (std::isdigit(static_cast<unsigned char>(part[0])) || part[0] == '.') {
			output.push_back(part);
			expectoperand = false; 
			continue;
		}

		if (isknownfunction(part)) {
			opstack.push(part);
			expectoperand = true;
			continue;
		}

		if (part == "(") {
			opstack.push(part);
			expectoperand = true; 
			continue;
		}

		if (part == ")") {
			bool foundopen = false;
			while (!opstack.isempty()) {
				std::string top = opstack.seetop();
				if (top == "(") {
					foundopen = true;
					break;
				}
				output.push_back(top);
				opstack.pop();
			}
			if (!foundopen) {
				throw TExprError("no pair for the )", parts[i].pos);
			}
			opstack.pop(); 

			if (!opstack.isempty() && isknownfunction(opstack.seetop())) {
				output.push_back(opstack.seetop());
				opstack.pop();
			}
			expectoperand = false;
			continue;
		}

		if (isoperator(part[0]) || part == "~") {
			std::string op = part;
			if (op == "-" && expectoperand) {
				op = "~";
			}

			while (!opstack.isempty() && opstack.seetop() != "(") {
				std::string top = opstack.seetop();
				int ptop = getpriority(top);
				int pop = getpriority(op);

				if (ptop > pop || (ptop == pop && isleftassoc(op))) {
					output.push_back(top);
					opstack.pop();
				}
				else {
					break;
				}
			}

			opstack.push(op);
			expectoperand = true; 
			continue;
		}

		throw TExprError("unknown token", parts[i].pos);
	}

	while (!opstack.isempty()) {
		if (opstack.seetop() == "(") {
			throw TExprError("no p", infix.size());
		}
		output.push_back(opstack.seetop());
		opstack.pop();
	}

	std::string result = "";
	for (size_t i = 0; i < output.size(); ++i) {
		if (i > 0) result += " ";
		result += output[i];
	}

	return result;
}

std::string TPostfix::getpostfix() const {
	std::vector<ExprPart> parts = split();
	return infixtopostfix(parts);
}

double TPostfix::evalpostfix(const std::string& postfix) const {
	Stack<double> stack;
	std::stringstream ss(postfix);
	std::string token;

	while (ss >> token) {
		if (std::isdigit(static_cast<unsigned char>(token[0])) || token[0] == '.') {
			stack.push(std::stod(token));
		}

		else if (token == "~") {
			if (stack.isempty()) throw TExprError("no operand for ~", 0);
			double a = stack.seetop();
			stack.pop();
			stack.push(-a);
		}
		else if (isknownfunction(token)) {
			if (stack.isempty()) throw TExprError("no operand for " + token, 0);
			double a = stack.seetop();
			stack.pop();

			if (token == "sin") stack.push(std::sin(a));
			else if (token == "cos") stack.push(std::cos(a));
			else if (token == "sqrt") {
				if (a < 0) throw TExprError("sqrt of negative", 0);
				stack.push(std::sqrt(a));
			}
		}
		
		else {
			if (stack.size() < 2) throw TExprError("no operand for " + token, 0);

			double b = stack.seetop(); stack.pop();
			double a = stack.seetop(); stack.pop();

			if (token == "+") stack.push(a + b);
			else if (token == "-") stack.push(a - b);
			else if (token == "*") stack.push(a * b);
			else if (token == "/") {
				if (b == 0) throw TExprError("diivde by 0", 0);
				stack.push(a / b);
			}
			else throw TExprError("unknown operator " + token, 0);
		}
	}
	if (stack.size() != 1) {
		throw TExprError("incorrect expression", 0);
	}
	return stack.seetop();
}

double TPostfix::calculate() const {
	std::string postfix = getpostfix();
	return evalpostfix(postfix);
}
