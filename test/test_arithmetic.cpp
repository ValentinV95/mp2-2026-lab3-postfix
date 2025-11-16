#include "arithmetic.h"
#include <gtest.h>

TEST(TPostfix, can_create_postfix)
{
    ASSERT_NO_THROW(TPostfix p);
}

TEST(TPostfix, can_create_postfix_with_expression)
{
    ASSERT_NO_THROW(TPostfix p("1+2"));
}

TEST(TPostfix, can_set_infix_expression)
{
    TPostfix p;
    ASSERT_NO_THROW(p.SetInfix("1+2"));
}

TEST(TPostfix, can_get_infix_expression)
{
    TPostfix p("1+2");
    EXPECT_EQ("1+2", p.GetInfix());
}

TEST(TPostfix, can_convert_simple_expression_to_postfix)
{
    TPostfix p("1+2");
    ASSERT_NO_THROW(p.ToPostfix());
}

TEST(TPostfix, converts_addition_correctly)
{
    TPostfix p("1+2");
    p.ToPostfix();
    EXPECT_EQ("1 2 + ", p.GetPostfix());
}

TEST(TPostfix, converts_subtraction_correctly)
{
    TPostfix p("5-3");
    p.ToPostfix();
    EXPECT_EQ("5 3 - ", p.GetPostfix());
}

TEST(TPostfix, converts_multiplication_correctly)
{
    TPostfix p("2*3");
    p.ToPostfix();
    EXPECT_EQ("2 3 * ", p.GetPostfix());
}

TEST(TPostfix, converts_division_correctly)
{
    TPostfix p("8/4");
    p.ToPostfix();
    EXPECT_EQ("8 4 / ", p.GetPostfix());
}

TEST(TPostfix, converts_expression_with_parentheses)
{
    TPostfix p("(1+2)*3");
    p.ToPostfix();
    EXPECT_EQ("1 2 + 3 * ", p.GetPostfix());
}

TEST(TPostfix, converts_complex_expression)
{
    TPostfix p("1+2*3");
    p.ToPostfix();
    EXPECT_EQ("1 2 3 * + ", p.GetPostfix());
}

TEST(TPostfix, throws_on_mismatched_parentheses_open)
{
    TPostfix p("(1+2");
    ASSERT_ANY_THROW(p.ToPostfix());
}

TEST(TPostfix, throws_on_mismatched_parentheses_close)
{
    TPostfix p("1+2)");
    ASSERT_ANY_THROW(p.ToPostfix());
}

TEST(TPostfix, can_calculate_simple_addition)
{
    TPostfix p("1+2");
    EXPECT_EQ(3, p.Calculate());
}

TEST(TPostfix, can_calculate_simple_subtraction)
{
    TPostfix p("5-3");
    EXPECT_EQ(2, p.Calculate());
}

TEST(TPostfix, can_calculate_simple_multiplication)
{
    TPostfix p("2*3");
    EXPECT_EQ(6, p.Calculate());
}

TEST(TPostfix, can_calculate_simple_division)
{
    TPostfix p("8/4");
    EXPECT_EQ(2, p.Calculate());
}

TEST(TPostfix, can_calculate_expression_with_parentheses)
{
    TPostfix p("(1+2)*3");
    EXPECT_EQ(9, p.Calculate());
}

TEST(TPostfix, can_calculate_complex_expression)
{
    TPostfix p("1+2*3");
    EXPECT_EQ(7, p.Calculate());
}

TEST(TPostfix, throws_on_division_by_zero)
{
    TPostfix p("1/0");
    ASSERT_ANY_THROW(p.Calculate());
}

TEST(TPostfix, can_calculate_expression_with_decimal_numbers)
{
    TPostfix p("1.5+2.5");
    EXPECT_DOUBLE_EQ(4.0, p.Calculate());
}