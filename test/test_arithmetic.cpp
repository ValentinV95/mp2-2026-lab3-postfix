// ����� ��� ���������� �������������� ���������

#include <gtest.h>
#include "arithmetic.h"
#include <stdexcept>


using std::invalid_argument;


TEST(TPostfix, can_add_numbers)
{
    TPostfix expression("5+3");

    EXPECT_DOUBLE_EQ(8.0, expression.calculate(0, 0, 0));
}


TEST(TPostfix, can_subtract_numbers)
{
    TPostfix expression("5-9");

    EXPECT_DOUBLE_EQ(-4.0, expression.calculate(0, 0, 0));
}


TEST(TPostfix, can_multiply_numbers)
{
    TPostfix expression("5*3");

    EXPECT_DOUBLE_EQ(15.0, expression.calculate(0, 0, 0));
}


TEST(TPostfix, can_divide_numbers)
{
    TPostfix expression("9/4");

    EXPECT_DOUBLE_EQ(2.25, expression.calculate(0, 0, 0));
}


TEST(TPostfix, can_apply_unary_minus)
{
    TPostfix expression("-5");

    EXPECT_DOUBLE_EQ(-5.0, expression.calculate(0, 0, 0));
}


TEST(TPostfix, multiplies_before_adding)
{
    TPostfix expression("1+2*3");

    EXPECT_DOUBLE_EQ(7.0, expression.calculate(0, 0, 0));
}


TEST(TPostfix, can_calculate_brackets_inside_brackets)
{
    TPostfix expression("1+(2+(3+4))");

    EXPECT_DOUBLE_EQ(10.0, expression.calculate(0, 0, 0));
}


TEST(TPostfix, divides_from_left_to_right)
{
    TPostfix expression("9/3/2");

    EXPECT_DOUBLE_EQ(1.5, expression.calculate(0, 0, 0));
}


TEST(TPostfix, can_use_variables)
{
    TPostfix expression("x+y*z");

    EXPECT_DOUBLE_EQ(7.0, expression.calculate(1, 2, 3));
}


TEST(TPostfix, can_subtract_negative_number)
{
    TPostfix expression("5--3");

    EXPECT_DOUBLE_EQ(8.0, expression.calculate(0, 0, 0));
}


TEST(TPostfix, can_read_decimal_numbers)
{
    TPostfix expression("5.5+0.25");

    EXPECT_DOUBLE_EQ(5.75, expression.calculate(0, 0, 0));
}


TEST(TPostfix, can_read_positive_exponent)
{
    TPostfix expression("5e+2");

    EXPECT_DOUBLE_EQ(500.0, expression.calculate(0, 0, 0));
}


TEST(TPostfix, can_read_negative_exponent)
{
    TPostfix expression("5e-1");

    EXPECT_DOUBLE_EQ(0.5, expression.calculate(0, 0, 0));
}


TEST(TPostfix, can_print_postfix_with_correct_order)
{
    TPostfix expression("x+2*y");
    expression.calculate(1, 0, 3);

    testing::internal::CaptureStdout();
    expression.printPostfix();

    EXPECT_EQ("OPZ: x 2 y * +\n", testing::internal::GetCapturedStdout());
}


TEST(TPostfix, throws_when_expression_contains_only_spaces)
{
    TPostfix expression("     ");

    EXPECT_THROW(expression.calculate(0, 0, 0), invalid_argument);
}


TEST(TPostfix, throws_when_symbol_is_unknown)
{
    TPostfix expression("2`3");

    EXPECT_THROW(expression.calculate(0, 0, 0), invalid_argument);
}


TEST(TPostfix, throws_when_operation_between_numbers_is_missing)
{
    TPostfix expression("2 3");

    EXPECT_THROW(expression.calculate(0, 0, 0), invalid_argument);
}


TEST(TPostfix, throws_when_operation_before_bracket_is_missing)
{
    TPostfix expression("2(3+4)");

    EXPECT_THROW(expression.calculate(0, 0, 0), invalid_argument);
}


TEST(TPostfix, throws_when_expression_ends_with_operation)
{
    TPostfix expression("2+");

    EXPECT_THROW(expression.calculate(0, 0, 0), invalid_argument);
}


TEST(TPostfix, throws_when_closing_bracket_is_missing)
{
    TPostfix expression("(2+3");

    EXPECT_THROW(expression.calculate(0, 0, 0), invalid_argument);
}


TEST(TPostfix, throws_when_openning_bracket_is_missing)
{
    TPostfix expression("2+3)");

    EXPECT_THROW(expression.calculate(0, 0, 0), invalid_argument);
}


TEST(TPostfix, throws_when_brackets_are_empty)
{
    TPostfix expression("()");

    EXPECT_THROW(expression.calculate(0, 0, 0), invalid_argument);
}


TEST(TPostfix, throws_when_exponent_has_no_digits)
{
    TPostfix expression("1e-");

    EXPECT_THROW(expression.calculate(0, 0, 0), invalid_argument);
}


TEST(TPostfix, throws_when_integer_has_leading_zero)
{
    TPostfix expression("012");

    EXPECT_THROW(expression.calculate(0, 0, 0), invalid_argument);
}


TEST(TPostfix, throws_when_calculated_divisor_is_zero)
{
    TPostfix expression("8/0");

    EXPECT_THROW(expression.calculate(0, 0, 0), invalid_argument);
}