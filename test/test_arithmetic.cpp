// тесты для вычисления арифметических выражений
#include "arithmetic.h"
#include <gtest.h>
using namespace std;

TEST(TPostfix, can_create_and_returns_source) {
	ASSERT_NO_THROW(TPostfix p("a+b"));
	TPostfix p("a + b*c");
	EXPECT_EQ(p.GetInfix(), "a + b*c");
}

TEST(TPostfix, postfix_basic_cases) {
	EXPECT_EQ(TPostfix("6").GetPostfix(), "6");
	EXPECT_EQ(TPostfix("a").GetPostfix(), "a");
	EXPECT_EQ(TPostfix("a+b").GetPostfix(), "a b +");
	EXPECT_EQ(TPostfix("A+B").GetPostfix(), "A B +");
	EXPECT_EQ(TPostfix(" a + b ").GetPostfix(), "a b +");
	EXPECT_EQ(TPostfix("(a+b)*c").GetPostfix(), "a b + c *");
	EXPECT_EQ(TPostfix("1.2e2+x").GetPostfix(), "1.2e2 x +");
	EXPECT_EQ(TPostfix("((a+b)*(c-d))").GetPostfix(), "a b + c d - *");
}

TEST(TPostfix, postfix_unary_minus) {
	EXPECT_EQ(TPostfix("-a").GetPostfix(), "a ~");
	EXPECT_EQ(TPostfix("-a*b").GetPostfix(), "a ~ b *");
	EXPECT_EQ(TPostfix("--a").GetPostfix(), "a ~ ~");
	EXPECT_EQ(TPostfix("-(a+b)").GetPostfix(), "a b + ~");
}

TEST(TPostfix, operands_basic) {
	EXPECT_EQ((int)TPostfix("1+2").GetOperands().size(), 0);
	vector<string> v = TPostfix("b+a").GetOperands();

	ASSERT_EQ((int)v.size(), 2);
	EXPECT_EQ(v[0], "b");
	EXPECT_EQ(v[1], "a");

	v = TPostfix("a*b+a*b+b+a").GetOperands();

	ASSERT_EQ((int)v.size(), 2);
	EXPECT_EQ(v[0], "a");
	EXPECT_EQ(v[1], "b");
}

TEST(TPostfix, calculate_basic) {
	map<string, double> v;
	EXPECT_DOUBLE_EQ(TPostfix("1+6*4").Calculate(v), 25);
	EXPECT_DOUBLE_EQ(TPostfix("7/2").Calculate(v), 3.5);
	EXPECT_DOUBLE_EQ(TPostfix("67-7-8").Calculate(v), 52);
	EXPECT_DOUBLE_EQ(TPostfix("(2+8)*4").Calculate(v), 40);
}

TEST(TPostfix, calc_unary_minus_and_real_numbers) {
	map<string, double> v;
	EXPECT_DOUBLE_EQ(TPostfix("-3").Calculate(v), -3);
	EXPECT_DOUBLE_EQ(TPostfix("5*-4").Calculate(v), -20);
	EXPECT_DOUBLE_EQ(TPostfix("--3").Calculate(v), 3);
	EXPECT_DOUBLE_EQ(TPostfix("8.3e-2+4").Calculate(v), 4.083);
}

TEST(TPostfix, calculate_variables) {
	map<string, double> v;
	v["x"] = 4;
	v["y"] = 9;
	v["e"] = 2;
	EXPECT_DOUBLE_EQ(TPostfix("x-y").Calculate(v), -5);
	EXPECT_DOUBLE_EQ(TPostfix("5*e").Calculate(v), 10);
}

TEST(TPostfix, throws_invalid_numbers) {
	ASSERT_THROW(TPostfix(".7"), TExpError);
	ASSERT_THROW(TPostfix("7."), TExpError);
	ASSERT_THROW(TPostfix("7.6.1"), TExpError);
	ASSERT_THROW(TPostfix("02"), TExpError);
	ASSERT_THROW(TPostfix("2e"), TExpError);
	ASSERT_THROW(TPostfix("1e999"), TExpError);
}

TEST(TPostfix, error_wrong_number_details) {
	try { 
		TPostfix p("7.6.1");
		FAIL(); 
	}
	catch (TExpError& e) {
		EXPECT_EQ(e.msg, "Wrong number");
		EXPECT_EQ(e.pos, 0);
		EXPECT_EQ(e.lexem, "7.6.");
	}
}

TEST(TPostfix, throws_unknown_symbol) {
	ASSERT_THROW(TPostfix p("a&b"), TExpError);
	try {
		TPostfix p("a&b");
		FAIL();
	}
	catch (TExpError& e) {
		EXPECT_EQ(e.msg, "Unknown symbol");
		EXPECT_EQ(e.pos, 1);
		EXPECT_EQ(e.lexem, "&");
	}
}

TEST(TPostfix, throws_empty) {
	ASSERT_THROW(TPostfix(""), TExpError);
	ASSERT_THROW(TPostfix("    "), TExpError);
}

TEST(TPostfix, throws_invalid_start) {
	ASSERT_THROW(TPostfix("+a"), TExpError);
	ASSERT_THROW(TPostfix(")a"), TExpError);
	try {
		TPostfix p(")a");
		FAIL();
	}
	catch (TExpError& e) {
		EXPECT_EQ(e.msg, "Unexpected closing bracket");
		EXPECT_EQ(e.pos, 0);
	}
}

TEST(TPostfix, throws_missing_operation) {
	ASSERT_THROW(TPostfix("ab"), TExpError);
	ASSERT_THROW(TPostfix("a(b)"), TExpError);
	ASSERT_THROW(TPostfix("(a)b"), TExpError);
	try {
		TPostfix p("ab");
		FAIL();
	}
	catch (TExpError& e) {
		EXPECT_EQ(e.msg, "Operation expected");
		EXPECT_EQ(e.pos, 1);
	}
}

TEST(TPostfix, throws_missing_operand) {
	ASSERT_THROW(TPostfix("a+*b"), TExpError);
	ASSERT_THROW(TPostfix("()"), TExpError);
	ASSERT_THROW(TPostfix("a+"), TExpError);
	try {
		TPostfix p("a+");
		FAIL();
	}
	catch (TExpError& e) {
		EXPECT_EQ(e.msg, "Operand expected after operation");
		EXPECT_EQ(e.pos, 1);
	}
}

TEST(TPostfix, throws_bracket_errors) {
	ASSERT_THROW(TPostfix("(a))"), TExpError);
	ASSERT_THROW(TPostfix("(a"), TExpError);
	try {
		TPostfix p("(a+(b");
		FAIL();
	}
	catch (TExpError& e) {
		EXPECT_EQ(e.msg, "Unclosed bracket");
		EXPECT_EQ(e.pos, 3);
	}
}

TEST(TPostfix, throws_variable_without_value) {
	TPostfix p("a+b");
	map<string, double> v;
	v["a"] = 1;
	try {
		p.Calculate(v);
		FAIL();
	}
	catch (TExpError& e) {
		EXPECT_EQ(e.msg, "No value for variable");
		EXPECT_EQ(e.lexem, "b");
	}
}

TEST(TPostfix, throws_division_by_zero) {
	map<string, double> v;
	ASSERT_THROW(TPostfix("67/0").Calculate(v), TExpError);
	ASSERT_THROW(TPostfix("67/1e-13").Calculate(v), TExpError);
}

TEST(TPostfix, throws_result_overflow) {
	map<string, double> v;
	v["x"] = 1e200;
	ASSERT_THROW(TPostfix("x*x").Calculate(v), TExpError);
	ASSERT_THROW(TPostfix("x*x-x*x").Calculate(v), TExpError);
}

TEST(StringToNumber, converts_and_throws) {
	EXPECT_DOUBLE_EQ(StringToNumber("8"), 8);
	EXPECT_DOUBLE_EQ(StringToNumber("-3.5"), -3.5);
	EXPECT_DOUBLE_EQ(StringToNumber("1e3"), 1000);
	ASSERT_THROW(StringToNumber(""), TExpError);
	ASSERT_THROW(StringToNumber("4abc"), TExpError);
	ASSERT_THROW(StringToNumber("1e999"), TExpError);
}

TEST(StringToNumber, error_details) {
	try {
		StringToNumber("4abc");
		FAIL();
	}
	catch (TExpError& e) {
		EXPECT_EQ(e.msg, "Wrong value");
		EXPECT_EQ(e.pos, 1);
		EXPECT_EQ(e.lexem, "a");
	}
}