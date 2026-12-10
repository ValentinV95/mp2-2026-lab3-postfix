// ����� ��� ���������� �������������� ���������

#include <gtest.h>
#include "arithmetic.h"
#include <cmath>
#include <string>

TEST(TPostfix, can_create_postfix_expression)
{
    TPostfix expression("5+3");
    EXPECT_EQ(std::string("5 3 +"), expression.getPostfix());
}

TEST(TPostfix, calculates_addition)
{
    TPostfix expression("5+3");
    EXPECT_DOUBLE_EQ(8.0, expression.calculate(0, 0, 0));
}

TEST(TPostfix, calculates_expression_with_priorities)
{
    TPostfix expression("2+3*4");
    EXPECT_DOUBLE_EQ(14.0, expression.calculate(0, 0, 0));
}

TEST(TPostfix, calculates_expression_with_parentheses)
{
    TPostfix expression("(2+3)*4");
    EXPECT_DOUBLE_EQ(20.0, expression.calculate(0, 0, 0));
}

TEST(TPostfix, calculates_expression_with_unary_minus)
{
    TPostfix expression("-5+3");
    EXPECT_DOUBLE_EQ(-2.0, expression.calculate(0, 0, 0));
}

TEST(TPostfix, calculates_expression_with_two_unary_minuses)
{
    TPostfix expression("--5");
    EXPECT_DOUBLE_EQ(5.0, expression.calculate(0, 0, 0));
}

TEST(TPostfix, calculates_expression_with_variables)
{
    TPostfix expression("x+2*y-z");
    EXPECT_DOUBLE_EQ(8.0, expression.calculate(10, 2, 6));
}

TEST(TPostfix, calculates_expression_with_decimal_numbers)
{
    TPostfix expression("1.5+2.25");
    EXPECT_DOUBLE_EQ(3.75, expression.calculate(0, 0, 0));
}

TEST(TPostfix, calculates_expression_with_exponential_number)
{
    TPostfix expression("5e2+1");
    EXPECT_DOUBLE_EQ(501.0, expression.calculate(0, 0, 0));
}

TEST(TPostfix, calculates_expression_with_functions)
{
    TPostfix expression("sqrt(9)+abs(-2)");
    EXPECT_DOUBLE_EQ(5.0, expression.calculate(0, 0, 0));
}

TEST(TPostfix, throws_when_expression_is_empty)
{
    ASSERT_ANY_THROW(TPostfix expression(""));
}

TEST(TPostfix, throws_when_expression_has_unknown_symbol)
{
    ASSERT_ANY_THROW(TPostfix expression("2+a"));
}

TEST(TPostfix, throws_when_expression_has_two_numbers_without_operation)
{
    ASSERT_ANY_THROW(TPostfix expression("2 3"));
}

TEST(TPostfix, throws_when_expression_has_unclosed_parenthesis)
{
    ASSERT_ANY_THROW(TPostfix expression("(2+3"));
}

TEST(TPostfix, throws_when_expression_has_extra_closing_parenthesis)
{
    ASSERT_ANY_THROW(TPostfix expression("2+3)"));
}

TEST(TPostfix, throws_when_expression_ends_with_operation)
{
    ASSERT_ANY_THROW(TPostfix expression("2+"));
}

TEST(TPostfix, throws_when_dividing_by_zero)
{
    TPostfix expression("10/(2-2)");
    ASSERT_ANY_THROW(expression.calculate(0, 0, 0));
}

TEST(TPostfix, throws_when_square_root_argument_is_negative)
{
    TPostfix expression("sqrt(-1)");
    ASSERT_ANY_THROW(expression.calculate(0, 0, 0));
}

TEST(TPostfix, calculates_subtraction)
{
    TPostfix expression("10-4");
    EXPECT_DOUBLE_EQ(6.0, expression.calculate(0, 0, 0));
}

TEST(TPostfix, calculates_division)
{
    TPostfix expression("10/2");
    EXPECT_DOUBLE_EQ(5.0, expression.calculate(0, 0, 0));
}

TEST(TPostfix, calculates_expression_with_unary_plus)
{
    TPostfix expression("+5+3");
    EXPECT_DOUBLE_EQ(8.0, expression.calculate(0, 0, 0));
}

TEST(TPostfix, calculates_expression_with_sin)
{
    TPostfix expression("sin(0)");
    EXPECT_DOUBLE_EQ(0.0, expression.calculate(0, 0, 0));
}

TEST(TPostfix, calculates_expression_with_cos)
{
    TPostfix expression("cos(0)");
    EXPECT_DOUBLE_EQ(1.0, expression.calculate(0, 0, 0));
}

TEST(TPostfix, calculates_expression_with_log)
{
    TPostfix expression("log(1)");
    EXPECT_DOUBLE_EQ(0.0, expression.calculate(0, 0, 0));
}

TEST(TPostfix, throws_when_log_argument_is_not_positive)
{
    TPostfix expression("log(-1)");
    ASSERT_ANY_THROW(expression.calculate(0, 0, 0));
}

TEST(TPostfix, throws_when_function_has_no_parentheses)
{
    ASSERT_ANY_THROW(TPostfix expression("sqrt 9"));
}

TEST(TPostfix, throws_when_expression_has_missing_operand)
{
    ASSERT_ANY_THROW(TPostfix expression("2+*3"));
}
