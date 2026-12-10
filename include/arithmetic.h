// ���������� ������� � ������� ��� ���������� �������������� ��������

#include "stack.h"
#include <string>
#include <sstream>
#include <cctype>
#include <stdexcept>
#include <cmath>

template <typename T>

class TPostfix {
private:
	std::string main_str;
	std::string PF_str;
	TStack<T> stack_value;
	TStack<std::string> stack_symbol;
	T res;

public:
	TPostfix(std::string str) {
		main_str = str;
		this->toPF();
		this->countPostfix();
	}

	static bool isFunction(const std::string& s) {
		return s == "sin" || s == "cos" || s == "sqrt" || s == "ln";
	}

	static size_t priority(const std::string& op) {
		if (op == "+" || op == "-") return 1;
		if (op == "*" || op == "/") return 2;
		if (op == "~") return 3;
		if (isFunction(op)) return 4;
		return 0;
	}
    static bool rightAssoc(const std::string& op) {
        return op == "~" || isFunction(op);
    }
    static bool shouldPop(const std::string& top, const std::string& cur) {
        int pt = priority(top);
        int pc = priority(cur);
        if (pt > pc) return true;
        if (pt == pc && !rightAssoc(cur)) return true;
        return false;
    }
    static std::string ParseNumber(const std::string& s, size_t& i) {
        if (i >= s.size() || !(std::isdigit((unsigned char)s[i]) || s[i] == '.'))
            return "";
        std::string num;
        int dots = 0;
        bool has_digits = false;
        while (i < s.size() &&
            (std::isdigit((unsigned char)s[i]) || s[i] == '.')) {
            if (s[i] == '.') ++dots; else has_digits = true;
            num += s[i++];
        }
        if (dots > 1 || !has_digits)
            throw std::runtime_error("bad number: " + num);
        if (i < s.size() && (s[i] == 'e' || s[i] == 'E')) {
            num += s[i++];
            if (i < s.size() && (s[i] == '+' || s[i] == '-')) num += s[i++];
            if (i >= s.size() || !std::isdigit((unsigned char)s[i]))
                throw std::runtime_error("bad exponent in number: " + num);
            while (i < s.size() && std::isdigit((unsigned char)s[i]))
                num += s[i++];
        }
        return num;
    }

    static std::string ParseIdentifier(const std::string& s, size_t& i) {
        if (i >= s.size() || !std::isalpha((unsigned char)s[i])) return "";
        size_t start = i;
        while (i < s.size() && std::isalpha((unsigned char)s[i])) i++;
        return s.substr(start, i - start);
    }

    void toPF() {
        stack_symbol.clr();
        PF_str.clear();
        bool expect_operand = true;

        for (size_t i = 0; i < main_str.size(); i++) {
            unsigned char c = main_str[i];

            if (std::isspace(c)) continue;

            if (std::isdigit(c) || c == '.') {
                std::string num = ParseNumber(main_str, i);
                PF_str += num;
                PF_str += ' ';
                i--;
                expect_operand = false;
                continue;
            }

            if (std::isalpha(c)) {
                std::string name = ParseIdentifier(main_str, i);
                i--;
                if (!isFunction(name))
                    throw std::runtime_error("unknown function: " + name);
                size_t j = i + 1;
                while (j < main_str.size() && std::isspace((unsigned char)main_str[j])) ++j;
                if (j >= main_str.size() || main_str[j] != '(')
                    throw std::runtime_error("function '" + name + "' requires '('");
                stack_symbol.push_back(name);
                expect_operand = true;
                continue;
            }

            if (c == '(') {
                stack_symbol.push_back("(");
                expect_operand = true;
                continue;
            }
            if (c == ')') {
                while (!stack_symbol.isEmpty() && stack_symbol.top() != "(") {
                    PF_str += stack_symbol.pop_back() + ' ';
                }

                if (stack_symbol.isEmpty()) {
                    throw std::runtime_error("unbalanced ')'");
                }

                stack_symbol.pop_back();
                if (!stack_symbol.isEmpty() && isFunction(stack_symbol.top())) {
                    PF_str += stack_symbol.pop_back() + ' ';
                }
                expect_operand = false;
                continue;
            }

            std::string op(1, c);
            bool is_binary = (op == "+" || op == "-" || op == "*" || op == "/");

            if (op == "-" && expect_operand) {
                op = "~";
            }
            else if (!is_binary) {
                throw std::runtime_error("unexpected char: " + op);
            }
            else if (expect_operand) {
                throw std::runtime_error("misplaced operator: " + op);
            }

            while (!stack_symbol.isEmpty() && stack_symbol.top() != "(" && shouldPop(stack_symbol.top(), op)) {
                PF_str += stack_symbol.pop_back() + ' ';
            }
            stack_symbol.push_back(op);
            expect_operand = true;
        }

        while (!stack_symbol.isEmpty()) {
            if (stack_symbol.top() == "(") {
                throw std::runtime_error("unbalanced '('");
            }
            PF_str += stack_symbol.pop_back() + ' ';
        }

        if (expect_operand) {
            throw std::runtime_error("expression ends with operator");
        }
        if (!PF_str.empty() && PF_str.back() == ' ') {
            PF_str.pop_back();
        }
    }

    void countPostfix() {
        stack_value.clr();

        std::istringstream in(PF_str);
        std::string tok;

        while (in >> tok) {
            if (tok == "~") {
                if (stack_value.getSize() < 1)
                    throw std::runtime_error("not enough operands for '~'");
                T a = stack_value.pop_back();
                stack_value.push_back(-a);
            }
            else if (isFunction(tok)) {
                if (stack_value.getSize() < 1)
                    throw std::runtime_error("not enough operands for '" + tok + "'");
                T a = stack_value.pop_back();
                double x = static_cast<double>(a);
                double y = 0.0;
                if (tok == "sin") {
                    y = std::sin(x);
                }
                else if (tok == "cos") {
                    y = std::cos(x);
                }
                else if (tok == "sqrt") {
                    if (x < 0.0)
                        throw std::runtime_error("sqrt of negative number");
                    y = std::sqrt(x);
                }
                else if (tok == "ln") {
                    if (x <= 0.0)
                        throw std::runtime_error("ln of non-positive number");
                    y = std::log(x);
                }
                stack_value.push_back(static_cast<T>(y));
            }
            else if (tok == "+" || tok == "-" || tok == "*" || tok == "/") {
                if (stack_value.getSize() < 2)
                    throw std::runtime_error("not enough operands for '" + tok + "'");
                T b = stack_value.pop_back();
                T a = stack_value.pop_back();
                if (tok == "+") {
                    stack_value.push_back(a + b);
                }
                else if (tok == "-") {
                    stack_value.push_back(a - b);
                }
                else if (tok == "*") {
                    stack_value.push_back(a * b);
                }
                else {
                    if (b == T(0))
                        throw std::runtime_error("division by zero");
                    stack_value.push_back(a / b);
                }
            }
            else {
                try {
                    stack_value.push_back(static_cast<T>(std::stod(tok)));
                }
                catch (const std::exception&) {
                    throw std::runtime_error("bad number: " + tok);
                }
            }
        }

        if (stack_value.getSize() != 1)
            throw std::runtime_error("bad postfix expression");
        res = stack_value.pop_back();
    }

	const std::string GetMainStr() const {
		return main_str; 
	}
    const std::string GetPFStr() const {
		return PF_str;
	}
	T GetRes() const {
		return res;
	}
};