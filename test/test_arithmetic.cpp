// тесты для вычисления арифметических выражений

#include <gtest.h>
#include "arithmetic.h"




TEST(TPostfix, can_get_infix)
{
    TPostfix p("x+y");
    EXPECT_EQ("x+y", p.GetInfix());
}


TEST(TPostfix, postfix)
{
    TPostfix p("x+y");
    EXPECT_EQ("x y +", p.GetPostfix());
}

TEST(TPostfix, multiplication_has_higher_priority)
{
    TPostfix p("x+y*z");
    EXPECT_EQ("x y z * +", p.GetPostfix());
}

TEST(TPostfix, brackets_change_order)
{
    TPostfix p("(x+y)*z");
    EXPECT_EQ("x y + z *", p.GetPostfix());
}

TEST(TPostfix, postfix_with_unary_minus)
{
    TPostfix p("-x*(y+z)");
    EXPECT_EQ("x ~ y z + *", p.GetPostfix());
}

TEST(TPostfix, can_get_operands)
{
    TPostfix p("x+y*z");
    vector<string> op = p.GetOperands();

    ASSERT_EQ(3, op.size());
    EXPECT_EQ("x", op[0]);
    EXPECT_EQ("y", op[1]);
    EXPECT_EQ("z", op[2]);
}


TEST(TPostfix, numbers_are_not_operands)
{
    TPostfix p("2+3");
    EXPECT_EQ(0, p.GetOperands().size());
}



TEST(TPostfix, can_calculate_operations)
{
    TPostfix p("x+y");
    EXPECT_EQ(7, p.Calculate(5, 2, 0));

    TPostfix p1("x+y*z");
    EXPECT_EQ(7, p1.Calculate(1, 2, 3));

    TPostfix p2("x-y");
    EXPECT_EQ(3, p2.Calculate(5, 2, 0));

    TPostfix p3("x*y");
    EXPECT_EQ(10, p3.Calculate(5, 2, 0));

    TPostfix p4("x/y");
    EXPECT_EQ(2.5, p4.Calculate(5, 2, 0));
}

TEST(TPostfix, calculate_with_brackets)
{
    TPostfix p("(x+y)*z");
    EXPECT_EQ(9, p.Calculate(1, 2, 3));
}

TEST(TPostfix, calculate_with_unary_minus)
{
    TPostfix p("-x*(y+z)");
    EXPECT_EQ(-5, p.Calculate(1, 2, 3));
}


TEST(TPostfix, calculate_with_numbers)
{
    TPostfix p("1.5+2.5");
    EXPECT_EQ(4, p.Calculate(0, 0, 0));
}

TEST(TPostfix, calculate_with_exponent)
{
    TPostfix p("1e2+1");
    EXPECT_EQ(101, p.Calculate(0, 0, 0));
}


TEST(TPostfix, cant_divide_by_zero)
{
    TPostfix p("x/y");
    ASSERT_ANY_THROW(p.Calculate(1, 0, 0));
}


TEST(TPostfix, cant_create_empty_expression)
{
    ASSERT_ANY_THROW(TPostfix p(""));
}

TEST(TPostfix, error_on_unknown_symbol)
{
    ASSERT_ANY_THROW(TPostfix p("x+#"));
}

TEST(TPostfix, error_on_wrong_brackets)
{
    ASSERT_ANY_THROW(TPostfix p("(x+y"));
    ASSERT_ANY_THROW(TPostfix p("x+y)"));
    ASSERT_ANY_THROW(TPostfix p(")x+y("));
}

TEST(TPostfix, error_on_missing_operand)
{
    ASSERT_ANY_THROW(TPostfix p("x+"));
    ASSERT_ANY_THROW(TPostfix p("*x"));
}

TEST(TPostfix, error_on_missing_operation)
{
    ASSERT_ANY_THROW(TPostfix p("xy"));
    ASSERT_ANY_THROW(TPostfix p("x(y+z)"));
}


