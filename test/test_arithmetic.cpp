// тесты для вычисления арифметических выражений

#include <gtest.h>
#include "arithmetic.h"


//конструктор

TEST(TPostfix, can_create_postfix)
{
    ASSERT_NO_THROW(TPostfix<double>("2+3"));
}

TEST(TPostfix, can_get_original_string)
{
    TPostfix<double> postfix("2+3");
    EXPECT_EQ("2+3", postfix.GetOriginalStr());
}

// арифметические операции

TEST(TPostfix, can_calculate_addition)
{
    TPostfix<double> postfix("2+3");
    EXPECT_DOUBLE_EQ(5.0, postfix.GetResult());
}

TEST(TPostfix, can_calculate_subtraction)
{
    TPostfix<double> postfix("8-3");
    EXPECT_DOUBLE_EQ(5.0, postfix.GetResult());
}

TEST(TPostfix, can_calculate_multiplication)
{
    TPostfix<double> postfix("4*5");
    EXPECT_DOUBLE_EQ(20.0, postfix.GetResult());
}

TEST(TPostfix, can_calculate_division)
{
    TPostfix<double> postfix("7/2");
    EXPECT_DOUBLE_EQ(3.5, postfix.GetResult());
}

TEST(TPostfix, can_calculate_single_number)
{
    TPostfix<double> postfix("123");
    EXPECT_DOUBLE_EQ(123.0, postfix.GetResult());
}

TEST(TPostfix, can_calculate_zero)
{
    TPostfix<double> postfix("0");
    EXPECT_DOUBLE_EQ(0.0, postfix.GetResult());
}

// приоритеты операторов

TEST(TPostfix, multiplication_has_higher_priority)
{
    TPostfix<double> postfix("2+3*4");
    EXPECT_DOUBLE_EQ(14.0, postfix.GetResult());
}

TEST(TPostfix, division_has_higher_priority)
{
    TPostfix<double> postfix("10-8/2");
    EXPECT_DOUBLE_EQ(6.0, postfix.GetResult());
}

TEST(TPostfix, can_calculate_multiple_operations)
{
    TPostfix<double> postfix("2+3*4-8/2");
    EXPECT_DOUBLE_EQ(10.0, postfix.GetResult());
}

// отрицательные числа

TEST(TPostfix, can_calculate_negative_number)
{
    TPostfix<double> postfix("-12");
    EXPECT_DOUBLE_EQ(-12.0, postfix.GetResult());
}

TEST(TPostfix, can_add_negative_number)
{
    TPostfix<double> postfix("5+-3");
    EXPECT_DOUBLE_EQ(2.0, postfix.GetResult());
}

TEST(TPostfix, can_subtract_negative_number)
{
    TPostfix<double> postfix("5--3");
    EXPECT_DOUBLE_EQ(8.0, postfix.GetResult());
}

TEST(TPostfix, can_multiply_by_negative_number)
{
    TPostfix<double> postfix("5*-3");
    EXPECT_DOUBLE_EQ(-15.0, postfix.GetResult());
}

TEST(TPostfix, can_divide_by_negative_number)
{
    TPostfix<double> postfix("10/-2");
    EXPECT_DOUBLE_EQ(-5.0, postfix.GetResult());
}

// ==================== Дробные числа ====================

TEST(TPostfix, can_calculate_fractional_numbers)
{
    TPostfix<double> postfix("2,5+3,25");
    EXPECT_DOUBLE_EQ(5.75, postfix.GetResult());
}

TEST(TPostfix, can_calculate_fraction_with_zero_integer_part)
{
    TPostfix<double> postfix("0,5+0,25");
    EXPECT_DOUBLE_EQ(0.75, postfix.GetResult());
}

TEST(TPostfix, can_calculate_negative_fraction)
{
    TPostfix<double> postfix("-0,5*4");
    EXPECT_DOUBLE_EQ(-2.0, postfix.GetResult());
}

TEST(TPostfix, can_calculate_fraction_with_zeros)
{
    TPostfix<double> postfix("1,005+2");
    EXPECT_NEAR(3.005, postfix.GetResult(), 1e-10);
}

// запись с 'e'

TEST(TPostfix, can_calculate_positive_exponent)
{
    TPostfix<double> postfix("2e3+1");
    EXPECT_DOUBLE_EQ(2001.0, postfix.GetResult());
}

TEST(TPostfix, can_calculate_explicit_positive_exponent)
{
    TPostfix<double> postfix("2e+3");
    EXPECT_DOUBLE_EQ(2000.0, postfix.GetResult());
}

TEST(TPostfix, can_calculate_negative_exponent)
{
    TPostfix<double> postfix("2e-3");
    EXPECT_NEAR(0.002, postfix.GetResult(), 1e-10);
}

TEST(TPostfix, can_calculate_zero_exponent)
{
    TPostfix<double> postfix("12e0");
    EXPECT_DOUBLE_EQ(12.0, postfix.GetResult());
}

TEST(TPostfix, can_calculate_fraction_with_exponent)
{
    TPostfix<double> postfix("1,5e2");
    EXPECT_DOUBLE_EQ(150.0, postfix.GetResult());
}

TEST(TPostfix, can_calculate_negative_number_with_exponent)
{
    TPostfix<double> postfix("-2,5e-2");
    EXPECT_NEAR(-0.025, postfix.GetResult(), 1e-10);
}

TEST(TPostfix, can_calculate_exponent_with_multiple_digits)
{
    TPostfix<double> postfix("2e10");
    EXPECT_DOUBLE_EQ(2e10, postfix.GetResult());
}



// ошибки

TEST(TPostfix, throws_when_dividing_by_zero)
{
    ASSERT_THROW(TPostfix<double>("5/0"), logic_error);
}

TEST(TPostfix, throws_when_dividing_by_zero_expression)
{
    ASSERT_THROW(TPostfix<double>("5/(3-3)"), logic_error);
}

TEST(TPostfix, throws_when_integer_division_by_zero)
{
    ASSERT_THROW(TPostfix<int>("5/0"), logic_error);
}


TEST(TPostfix, throws_when_expression_is_empty)
{
    ASSERT_THROW(TPostfix<double>(""), invalid_argument);
}

TEST(TPostfix, throws_when_expression_is_incomplete)
{
    ASSERT_THROW(TPostfix<double>("12+"), invalid_argument);
}

TEST(TPostfix, throws_when_invalid_symbol)
{
    ASSERT_THROW(TPostfix<double>("12a+3"), invalid_argument);
}

TEST(TPostfix, throws_when_two_invalid_consecutive_operators)
{
    ASSERT_THROW(TPostfix<double>("12+*3"), invalid_argument);
}

TEST(TPostfix, throws_when_expression_starts_with_multiplication)
{
    ASSERT_THROW(TPostfix<double>("*12"), invalid_argument);
}

TEST(TPostfix, throws_when_only_minus_is_entered)
{
    ASSERT_THROW(TPostfix<double>("-"), invalid_argument);
}


TEST(TPostfix, throws_when_closing_bracket_is_missing)
{
    ASSERT_THROW(TPostfix<double>("(2+3"), invalid_argument);
}

TEST(TPostfix, throws_when_opening_bracket_is_missing)
{
    ASSERT_THROW(TPostfix<double>("2+3)"), invalid_argument);
}

TEST(TPostfix, throws_when_brackets_are_empty)
{
    ASSERT_THROW(TPostfix<double>("()"), invalid_argument);
}

TEST(TPostfix, throws_when_operand_is_missing_inside_brackets)
{
    ASSERT_THROW(TPostfix<double>("(2+)"), invalid_argument);
}

TEST(TPostfix, throws_when_operator_after_brackets_is_missing)
{
    ASSERT_THROW(TPostfix<double>("(2+3)5"), invalid_argument);
}

TEST(TPostfix, throws_when_operator_before_brackets_is_missing)
{
    ASSERT_THROW(TPostfix<double>("2(3+4)"), invalid_argument);
}


TEST(TPostfix, throws_when_number_has_leading_zero)
{
    ASSERT_THROW(TPostfix<double>("012"), invalid_argument);
}

TEST(TPostfix, throws_when_negative_zero_is_entered)
{
    ASSERT_THROW(TPostfix<double>("-0"), invalid_argument);
}

TEST(TPostfix, throws_when_integer_part_is_missing)
{
    ASSERT_THROW(TPostfix<double>(",5"), invalid_argument);
}

TEST(TPostfix, throws_when_fractional_part_is_missing)
{
    ASSERT_THROW(TPostfix<double>("12,"), invalid_argument);
}

TEST(TPostfix, throws_when_number_has_two_commas)
{
    ASSERT_THROW(TPostfix<double>("12,3,4"), invalid_argument);
}

TEST(TPostfix, throws_when_exponent_is_missing)
{
    ASSERT_THROW(TPostfix<double>("12e"), invalid_argument);
}

TEST(TPostfix, throws_when_exponent_after_minus_is_missing)
{
    ASSERT_THROW(TPostfix<double>("12e-"), invalid_argument);
}

TEST(TPostfix, throws_when_exponent_after_plus_is_missing)
{
    ASSERT_THROW(TPostfix<double>("12e+"), invalid_argument);
}

TEST(TPostfix, throws_when_exponent_has_leading_zero)
{
    ASSERT_THROW(TPostfix<double>("12e01"), invalid_argument);
}

TEST(TPostfix, throws_when_zero_has_exponent)
{
    ASSERT_THROW(TPostfix<double>("0e5"), invalid_argument);
}

TEST(TPostfix, throws_when_exponent_is_negative_zero)
{
    ASSERT_THROW(TPostfix<double>("12e-0"), invalid_argument);
}


TEST(TPostfix, reports_invalid_symbol_position)
{
    try {
        TPostfix<double> postfix("12+*5");
        FAIL() << "Expected invalid_argument";
    }
    catch (const invalid_argument& e) {
        string message = e.what();

        EXPECT_NE(message.find("Позиция: 4"), string::npos);
    }
}

TEST(TPostfix, reports_incomplete_expression_position)
{
    try {
        TPostfix<double> postfix("12+");
        FAIL() << "Expected invalid_argument";
    }
    catch (const invalid_argument& e) {
        string message = e.what();

        EXPECT_NE(message.find("Позиция: 4"), string::npos);
    }
}

TEST(TPostfix, reports_missing_opening_bracket_position)
{
    try {
        TPostfix<double> postfix("12+5)");
        FAIL() << "Expected invalid_argument";
    }
    catch (const invalid_argument& e) {
        string message = e.what();

        EXPECT_NE(message.find("Позиция: 5"), string::npos);
    }
}

TEST(TPostfix, reports_missing_closing_bracket_position)
{
    try {
        TPostfix<double> postfix("(12+5");
        FAIL() << "Expected invalid_argument";
    }
    catch (const invalid_argument& e) {
        string message = e.what();

        EXPECT_NE(message.find("Позиция: 6"), string::npos);
    }
}