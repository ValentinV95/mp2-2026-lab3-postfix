#include <gtest.h>
#include <arithmetic.h>

TEST(TArithmetic, can_create_valid_expression)
{
	ASSERT_NO_THROW(TArithmetic expr("2 + 3 - 7 / 3 + 5 * (4 - 1 * 5 * -2)"));
}

TEST(TArithmetic, can_get_infix_and_postfix)
{
	TArithmetic expr("2 + 3 * 4");

	EXPECT_EQ(expr.GetInfix(), "2 + 3 * 4");
	EXPECT_EQ(expr.GetPostfix(), "2 3 4 * +");
}

TEST(TArithmetic, ignores_extra_whitespaces)
{
	TArithmetic expr("                (                   10            +               20            )              /               5                ");

	EXPECT_EQ(expr.GetPostfix(), "10 20 + 5 /");
	EXPECT_DOUBLE_EQ(expr.Calculate(), 6.0);
}

TEST(TArithmetic, handles_decimal_and_leading_dot_numbers)
{
	TArithmetic expr("0.5 + .25 * 4");
	EXPECT_DOUBLE_EQ(expr.Calculate(), 1.5);
}

TEST(TArithmetic, returns_empty_vector_when_no_variables)
{
	TArithmetic expr("(10 + 25.5) * 2 - 1e-2");
	EXPECT_TRUE(expr.GetOperands().empty());
}

TEST(TArithmetic, extracts_single_repeated_variable_once)
{
	TArithmetic expr("x + x * (x - 1) / -x");
	std::vector<std::string> expected = { "x" };

	EXPECT_EQ(expr.GetOperands(), expected);
}

TEST(TArithmetic, extracts_multiple_unique_variables)
{
	TArithmetic expr("z + a * m - b + a");
	std::vector<std::string> expected = { "a", "b", "m", "z" };

	EXPECT_EQ(expr.GetOperands(), expected);
}

TEST(TArithmetic, supports_multichar_and_alphanumeric_names)
{
	TArithmetic expr("var123sts + x2054 * alpha9876 - beta123qwerty456");
	std::vector<std::string> expected = { "alpha9876", "beta123qwerty456", "var123sts", "x2054" };

	EXPECT_EQ(expr.GetOperands(), expected);
}

TEST(TArithmetic, can_add_and_subtract)
{
	TArithmetic expr("15 - 4 + 9 - 20");
	EXPECT_DOUBLE_EQ(expr.Calculate(), 0.0);
}

TEST(TArithmetic, can_multiply_and_divide)
{
	TArithmetic expr("20 / 4 * 3 / 2");
	EXPECT_DOUBLE_EQ(expr.Calculate(), 7.5);
}

TEST(TArithmetic, throw_when_divide_by_zero)
{
	TArithmetic expr("20 / 0 * 3 / 2");
	EXPECT_THROW(expr.Calculate(), std::invalid_argument);
}

TEST(TArithmetic, respects_operator_precedence)
{
	TArithmetic expr("2 + 3 * 4 - 10 / 2");
	EXPECT_DOUBLE_EQ(expr.Calculate(), 9.0);
}

TEST(TArithmetic, respects_parentheses_and_nested_brackets)
{
	TArithmetic expr("((2 + 3) * (4 - 1)) / 3");
	EXPECT_EQ(expr.GetPostfix(), "2 3 + 4 1 - * 3 /");
	EXPECT_DOUBLE_EQ(expr.Calculate(), 5.0);
}

TEST(TArithmetic, unary_minus_at_start)
{
	TArithmetic expr("-5 + 8");
	EXPECT_EQ(expr.GetPostfix(), "5 ~ 8 +");
	EXPECT_DOUBLE_EQ(expr.Calculate(), 3.0);
}

TEST(TArithmetic, unary_minus_in_brackets_and_after_operator)
{
	TArithmetic expr("-5 + (-3 * -2)");
	EXPECT_EQ(expr.GetPostfix(), "5 ~ 3 ~ 2 ~ * +");
	EXPECT_DOUBLE_EQ(expr.Calculate(), 1.0);
}

TEST(TArithmetic, unary_minus_before_parentheses)
{
	TArithmetic expr("-(2 + 3) * 4");
	EXPECT_EQ(expr.GetPostfix(), "2 3 + ~ 4 *");
	EXPECT_DOUBLE_EQ(expr.Calculate(), -20.0);
}

TEST(TArithmetic, handles_scientific_notation)
{
	TArithmetic expr("1e-2 + 2.5E+1 + 3e2");
	EXPECT_DOUBLE_EQ(expr.Calculate(), 325.01);
}

TEST(TArithmetic, calculates_expression_with_variables)
{
	TArithmetic expr("x1 * (y2 - z3) - 2");
	std::map<std::string, double> values = {
		{ "x1", 2.5 },
		{ "y2", 10.0 },
		{ "z3", 6.0 }
	};

	EXPECT_DOUBLE_EQ(expr.Calculate(values), 8.0);
}

TEST(TArithmetic, distinguishes_variables_from_scientific_notation)
{
	TArithmetic expr("e + E1 * 2e3");
	std::vector<std::string> expected = { "E1", "e" };

	EXPECT_EQ(expr.GetOperands(), expected);
	EXPECT_DOUBLE_EQ(expr.Calculate({ { "e", 2.0 }, { "E1", 0.5 } }), 1002.0);
}

TEST(TArithmetic, throws_when_identifier_starts_with_digit)
{
	EXPECT_THROW(TArithmetic("1x + 5"), std::invalid_argument);
	EXPECT_THROW(TArithmetic("2var"), std::invalid_argument);
}

TEST(TArithmetic, throws_when_any_operand_value_is_missing)
{
	TArithmetic expr("a + b * c");
	std::map<std::string, double> partial_values = {
		{ "a", 1.0 },
		{ "c", 3.0 }
	};

	EXPECT_THROW(expr.Calculate(partial_values),std::invalid_argument);
	EXPECT_THROW(expr.Calculate(), std::invalid_argument);
}

TEST(TArithmetic, can_recalculate_with_different_variable_values)
{
	TArithmetic expr("x * x + 1");

	EXPECT_DOUBLE_EQ(expr.Calculate({ { "x", 2.0 } }), 5.0);
	EXPECT_DOUBLE_EQ(expr.Calculate({ { "x", -3.0 } }), 10.0);
	EXPECT_DOUBLE_EQ(expr.Calculate({ { "x", 100.5 } }), 10101.25);
}

TEST(TArithmetic, throws_on_empty_or_whitespace_expression)
{
	EXPECT_THROW(TArithmetic(""), std::invalid_argument);
	EXPECT_THROW(TArithmetic("    "),std::invalid_argument);
}

TEST(TArithmetic, throws_on_unknown_symbols)
{
	EXPECT_THROW(TArithmetic("2 @ 3"), std::invalid_argument);
	EXPECT_THROW(TArithmetic("2?5 + 1"), std::invalid_argument);
}

TEST(TArithmetic, throws_on_unbalanced_or_empty_brackets)
{
	EXPECT_THROW(TArithmetic("(2 + 3"), std::invalid_argument);
	EXPECT_THROW(TArithmetic("((2 + 3)"), std::invalid_argument);
	EXPECT_THROW(TArithmetic("2 + 3)"), std::invalid_argument);
	EXPECT_THROW(TArithmetic(")("), std::invalid_argument);
	EXPECT_THROW(TArithmetic("()"), std::invalid_argument);
}

TEST(TArithmetic, throws_on_invalid_number_formats)
{
	EXPECT_THROW(TArithmetic("05 + 1"), std::invalid_argument);
	EXPECT_THROW(TArithmetic("0e5"), std::invalid_argument);
	EXPECT_THROW(TArithmetic(".e5"), std::invalid_argument);
	EXPECT_THROW(TArithmetic("."), std::invalid_argument);
	EXPECT_THROW(TArithmetic("1.2.3"), std::invalid_argument);
	EXPECT_THROW(TArithmetic("1e"), std::invalid_argument);
	EXPECT_THROW(TArithmetic("1e-"), std::invalid_argument);
	EXPECT_THROW(TArithmetic("1e2.5"), std::invalid_argument);
}

TEST(TArithmetic, throws_on_invalid_lexems)
{
	EXPECT_THROW(TArithmetic("+5"), std::invalid_argument);
	EXPECT_THROW(TArithmetic("5+"), std::invalid_argument);
	EXPECT_THROW(TArithmetic("5 * / 2"), std::invalid_argument);
	EXPECT_THROW(TArithmetic("--5"), std::invalid_argument);
	EXPECT_THROW(TArithmetic("2(3 + 4)"), std::invalid_argument);
	EXPECT_THROW(TArithmetic("(2 + 3)(4 + 5)"), std::invalid_argument);
	EXPECT_THROW(TArithmetic("2 x"), std::invalid_argument);
	EXPECT_THROW(TArithmetic("(*3)"), std::invalid_argument);
	EXPECT_THROW(TArithmetic("(3+)"), std::invalid_argument);
}

TEST(TArithmetic, throws_on_extra_closing_bracket_between_valid_groups)
{
	std::string expr = "((1 + 2) * (3 + 4))) + ((5 + 6) * (7 + 8))";

	EXPECT_THROW(TArithmetic ar(expr), std::invalid_argument);
}