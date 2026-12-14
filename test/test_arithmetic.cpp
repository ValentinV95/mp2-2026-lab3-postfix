// тесты для вычисления арифметических выражений

#include "arithmetic.h"
#include <gtest.h>

TEST(TPostfix, stores_infix_form)
{
	EXPECT_EQ("a + b", TPostfix("a + b").GetInfix());
}

TEST(TPostfix, converts_single_operand)
{
	EXPECT_EQ("a", TPostfix("a").GetPostfix());
}

TEST(TPostfix, converts_with_priorities)
{
	EXPECT_EQ("a b c * +", TPostfix("a+b*c").GetPostfix());
	EXPECT_EQ("a b * c +", TPostfix("a*b+c").GetPostfix());
}

TEST(TPostfix, converts_equal_priorities_from_left_to_right)
{
	EXPECT_EQ("a b - c -", TPostfix("a-b-c").GetPostfix());
	EXPECT_EQ("a b / c *", TPostfix("a/b*c").GetPostfix());
}

TEST(TPostfix, converts_with_brackets)
{
	EXPECT_EQ("a b + c *", TPostfix("(a+b)*c").GetPostfix());
	EXPECT_EQ("a b c + *", TPostfix("a*(b+c)").GetPostfix());
}

TEST(TPostfix, converts_nested_brackets)
{
	EXPECT_EQ("a b + c d - *", TPostfix("((a+b))*(c-d)").GetPostfix());
}

TEST(TPostfix, keeps_numbers_and_names_whole)
{
	EXPECT_EQ("12 3.5 + ab1 *", TPostfix("(12+3.5)*ab1").GetPostfix());
}

TEST(TPostfix, ignores_spaces)
{
	EXPECT_EQ("a b -", TPostfix("  a  -  b ").GetPostfix());
}

TEST(TPostfix, converts_unary_minus)
{
	EXPECT_EQ("a ~ b *", TPostfix("-a*b").GetPostfix());
	EXPECT_EQ("2 3 ~ *", TPostfix("2*-3").GetPostfix());
	EXPECT_EQ("a b + ~", TPostfix("-(a+b)").GetPostfix());
}

TEST(TPostfix, returns_each_variable_once)
{
	std::vector<std::string> names = TPostfix("x + y1 * x").GetVariables();

	EXPECT_EQ(2u, names.size());
	EXPECT_EQ("x", names[0]);
	EXPECT_EQ("y1", names[1]);
}

TEST(TPostfix, has_no_variables_in_numeric_expression)
{
	EXPECT_TRUE(TPostfix("1+2").GetVariables().empty());
}

TEST(TPostfix, calculates_single_number)
{
	EXPECT_DOUBLE_EQ(7.0, TPostfix("7").Calculate());
}

TEST(TPostfix, calculates_each_operation)
{
	EXPECT_DOUBLE_EQ(5.0, TPostfix("2+3").Calculate());
	EXPECT_DOUBLE_EQ(-1.0, TPostfix("2-3").Calculate());
	EXPECT_DOUBLE_EQ(6.0, TPostfix("2*3").Calculate());
	EXPECT_DOUBLE_EQ(2.5, TPostfix("5/2").Calculate());
}

TEST(TPostfix, respects_priorities)
{
	EXPECT_DOUBLE_EQ(14.0, TPostfix("2 + 3 * 4").Calculate());
	EXPECT_DOUBLE_EQ(20.0, TPostfix("(2+3)*4").Calculate());
}

TEST(TPostfix, calculates_from_left_to_right)
{
	EXPECT_DOUBLE_EQ(3.0, TPostfix("10-4-3").Calculate());
	EXPECT_DOUBLE_EQ(2.0, TPostfix("16/4/2").Calculate());
}

TEST(TPostfix, calculates_fractional_numbers)
{
	EXPECT_DOUBLE_EQ(3.75, TPostfix("1.5*2.5").Calculate());
}

TEST(TPostfix, calculates_nested_brackets)
{
	EXPECT_DOUBLE_EQ(21.0, TPostfix("((1+2)*(3+4))").Calculate());
}

TEST(TPostfix, calculates_expression_with_spaces)
{
	EXPECT_DOUBLE_EQ(5.0, TPostfix("  2 +   3 ").Calculate());
}

TEST(TPostfix, calculates_unary_minus)
{
	EXPECT_DOUBLE_EQ(-1.0, TPostfix("-3+2").Calculate());
	EXPECT_DOUBLE_EQ(-6.0, TPostfix("2*-3").Calculate());
	EXPECT_DOUBLE_EQ(5.0, TPostfix("-(-5)").Calculate());
	EXPECT_DOUBLE_EQ(5.0, TPostfix("2--3").Calculate());
}

TEST(TPostfix, calculates_with_variables)
{
	std::map<std::string, double> values;
	values["x"] = 2.0;
	values["y1"] = 5.0;

	EXPECT_DOUBLE_EQ(12.0, TPostfix("x+y1*x").Calculate(values));
}

TEST(TPostfix, calculates_with_negative_variable)
{
	std::map<std::string, double> values;
	values["x"] = -3.0;

	EXPECT_DOUBLE_EQ(9.0, TPostfix("x*x").Calculate(values));
}

TEST(TPostfix, accepts_correct_expression)
{
	EXPECT_EQ(-1, TPostfix::FindError("(1+2)*a - -3"));
}

TEST(TPostfix, finds_error_in_empty_expression)
{
	EXPECT_EQ(0, TPostfix::FindError(""));
	EXPECT_EQ(3, TPostfix::FindError("   "));
}

TEST(TPostfix, finds_misplaced_operation)
{
	EXPECT_EQ(0, TPostfix::FindError("+2"));
	EXPECT_EQ(0, TPostfix::FindError("*2"));
	EXPECT_EQ(2, TPostfix::FindError("2+*3"));
	EXPECT_EQ(2, TPostfix::FindError("2-*3"));
}

TEST(TPostfix, finds_unfinished_expression)
{
	EXPECT_EQ(2, TPostfix::FindError("2+"));
	EXPECT_EQ(2, TPostfix::FindError("2*"));
	EXPECT_EQ(1, TPostfix::FindError("-"));
}

TEST(TPostfix, finds_missing_operation)
{
	EXPECT_EQ(2, TPostfix::FindError("2 3"));
	EXPECT_EQ(1, TPostfix::FindError("2x"));
	EXPECT_EQ(2, TPostfix::FindError("a b"));
	EXPECT_EQ(1, TPostfix::FindError("2(3)"));
	EXPECT_EQ(3, TPostfix::FindError("(1)2"));
}

TEST(TPostfix, finds_unclosed_bracket)
{
	EXPECT_EQ(0, TPostfix::FindError("(2+3"));
	EXPECT_EQ(3, TPostfix::FindError("(1+(2"));
	EXPECT_EQ(0, TPostfix::FindError("((1+2)"));
}

TEST(TPostfix, finds_extra_closing_bracket)
{
	EXPECT_EQ(3, TPostfix::FindError("2+3)"));
	EXPECT_EQ(0, TPostfix::FindError(")1+2("));
}

TEST(TPostfix, finds_empty_brackets)
{
	EXPECT_EQ(1, TPostfix::FindError("()"));
	EXPECT_EQ(3, TPostfix::FindError("2+()"));
}

TEST(TPostfix, finds_wrong_symbol)
{
	EXPECT_EQ(1, TPostfix::FindError("2$3"));
	EXPECT_EQ(4, TPostfix::FindError("2 + $"));
}

TEST(TPostfix, finds_wrong_number)
{
	EXPECT_EQ(3, TPostfix::FindError("1.2.3"));
	EXPECT_EQ(0, TPostfix::FindError(".5"));
	EXPECT_EQ(1, TPostfix::FindError("5."));
}

TEST(TPostfix, reports_only_first_error)
{
	EXPECT_EQ(2, TPostfix::FindError("2+*3)"));
}

TEST(TPostfix, throws_on_wrong_expression)
{
	EXPECT_THROW(TPostfix("2+"), std::invalid_argument);
	EXPECT_THROW(TPostfix(""), std::invalid_argument);
}

TEST(TPostfix, throws_on_division_by_zero)
{
	EXPECT_THROW(TPostfix("1/(2-2)").Calculate(), std::runtime_error);
}

TEST(TPostfix, throws_on_missing_variable)
{
	EXPECT_THROW(TPostfix("x+1").Calculate(), std::runtime_error);
}