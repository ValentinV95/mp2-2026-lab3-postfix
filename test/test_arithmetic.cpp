// ����� ��� ���������� �������������� ���������

#include <gtest.h>
#include "arithmetic.h"

TEST(TPostfixTest, can_create_postfix) 
{
    string st = "x+y";
    ASSERT_NO_THROW(TPostfix s(st));
}

TEST(TPostfixTest, correct_create_postfix_simple) 
{
    string str = "x+z";
    string correct = "x z + ";
    TPostfix s(str);
    EXPECT_EQ(correct, s.GetPost());
}

TEST(TPostfixTest, correct_create_postfix_with_unary_minus) 
{
    string str = "-(x+(-z))";
    string correct = "x z ~ + ~ ";
    TPostfix s(str);
    EXPECT_EQ(correct, s.GetPost());
}

TEST(TPostfixTest, correct_create_postfix_with_priorities)
 {
    string str = "-(x+y)*z";
    string correct = "x y + ~ z * ";
    TPostfix s(str);
    EXPECT_EQ(correct, s.GetPost());
}

TEST(TPostfixTest, correct_create_postfix_with_double) 
{
    string str = "-(x+y)*5.3";
    string correct = "x y + ~ 5.3 * ";
    TPostfix s(str);
    EXPECT_EQ(correct, s.GetPost());
}

TEST(TPostfixTest, cant_create_with_wrong_first_symbol) 
{
    string str = "*(x+y)*1.8";
    ASSERT_ANY_THROW(TPostfix s(str));
}

TEST(TPostfixTest, cant_create_with_wrong_symbol) 
{
    string str = "(x+y@)*1.8";
    ASSERT_ANY_THROW(TPostfix s(str));
}

TEST(TPostfixTest, cant_create_with_two_operations_together) 
{
    string str = "(x+/y)*1.8";
    ASSERT_ANY_THROW(TPostfix s(str));
}

TEST(TPostfixTest, cant_create_with_different_brackets) 
{
    string str = "x+y)*(1.8";
    ASSERT_ANY_THROW(TPostfix s(str));
}

TEST(TPostfixTest, cant_create_with_wrong_first_brackets) 
{
    string str = ")(x+y)*(1.8";
    ASSERT_ANY_THROW(TPostfix s(str));
}

TEST(TPostfixTest, cant_create_with_wrong_last_symbol) 
{
    string str = "(x+y)*1.8/";
    ASSERT_ANY_THROW(TPostfix s(str));
}

TEST(TPostfixTest, cant_create_with_many_dots) 
{
    string str = "3.4.5 + 2";
    ASSERT_ANY_THROW(TPostfix s(str));
}

TEST(TPostfixTest, correct_get_operands) 
{
    string str = "x+y";
    string correct = "x y ";
    TPostfix s(str);
    EXPECT_EQ(correct, s.GetOperand());
}

TEST(TPostfixTest, correct_get_operands_without_repeate) 
{
    string str = "x+y*x";
    string correct = "x y ";
    TPostfix s(str);
    EXPECT_EQ(correct, s.GetOperand());
}

TEST(TPostfixTest, correct_get_infix) 
{
    string str = "x+y";
    string correct = "x+y";
    TPostfix s(str);
    EXPECT_EQ(correct, s.GetInf());
}

TEST(TPostfixTest, correct_get_priorities) 
{
    string str = "x+y";
    TPostfix s(str);
    EXPECT_EQ(0, s.operation_Priority('('));
    EXPECT_EQ(1, s.operation_Priority('+'));
    EXPECT_EQ(1, s.operation_Priority('-'));
    EXPECT_EQ(2, s.operation_Priority('*'));
    EXPECT_EQ(2, s.operation_Priority('/'));
    EXPECT_EQ(3, s.operation_Priority('~'));
}

TEST(TPostfixTest, correct_make_double_from_string)
{
    string str = "-(x+y)*8.9";
    TPostfix s(str);
    double num = 8.9;
    EXPECT_EQ(num, s.MakeNum("8.9")); 
}

TEST(TPostfixTest, correct_calculate_simple)
 {
    string str = "2 + 3 * 4";
    TPostfix s(str);
    EXPECT_EQ(14, s.calculate());
}

TEST(TPostfixTest, correct_calculate_with_brackets) 
{
    string str = "(2 + 3) * 4";
    TPostfix s(str);
    EXPECT_EQ(20, s.calculate());
}

TEST(TPostfixTest, correct_create_postfix_with_long_double) 
{
    string str = "x * 2.5 - y / 1.5 + z";
    string correct = "x 2.5 * y 1.5 / - z + ";
    TPostfix s(str);
    EXPECT_EQ(correct, s.GetPost());
}

TEST(TPostfixTest, correct_create_postfix_with_brackets_and_double) 
{
    string str = "(x + 3.14) * (y - 0.5) / z";
    string correct = "x 3.14 + y 0.5 - * z / ";
    TPostfix s(str);
    EXPECT_EQ(correct, s.GetPost());
}

TEST(TPostfixTest, correct_postfix_with_exponent_negative) 
{
    string str = "2e-1 * x";
    string correct = "2e-1 x * ";
    TPostfix s(str);
    EXPECT_EQ(correct, s.GetPost());
}

TEST(TPostfixTest, correct_postfix_with_exponent_and_variables) 
{
    string str = "x * 1.5e2 + y";
    string correct = "x 1.5e2 * y + ";
    TPostfix s(str);
    EXPECT_EQ(correct, s.GetPost());
}
