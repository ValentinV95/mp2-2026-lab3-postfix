#include <gtest.h>
#include "arithmetic.h"

#include <cmath>
#include <stdexcept>

TEST(TPostfixTest, SimplePriority) {
    TPostfix<double> pf("2+3*4");
    EXPECT_EQ(pf.GetPFStr(), "2 3 4 * +");
    EXPECT_DOUBLE_EQ(pf.GetRes(), 14.0);
}

TEST(TPostfixTest, Parentheses) {
    TPostfix<double> pf1("(2+3)*4");
    EXPECT_EQ(pf1.GetPFStr(), "2 3 + 4 *");
    EXPECT_DOUBLE_EQ(pf1.GetRes(), 20.0);

    TPostfix<double> pf2("2*(3+4)");
    EXPECT_EQ(pf2.GetPFStr(), "2 3 4 + *");
    EXPECT_DOUBLE_EQ(pf2.GetRes(), 14.0);
}

TEST(TPostfixTest, LeftAssociativeOperators) {
    TPostfix<double> pf1("10-3-2");
    EXPECT_EQ(pf1.GetPFStr(), "10 3 - 2 -");
    EXPECT_DOUBLE_EQ(pf1.GetRes(), 5.0);

    TPostfix<double> pf2("20/5/2");
    EXPECT_EQ(pf2.GetPFStr(), "20 5 / 2 /");
    EXPECT_DOUBLE_EQ(pf2.GetRes(), 2.0);
}

TEST(TPostfixTest, UnaryMinus) {
    TPostfix<double> pf1("-5+2");
    EXPECT_EQ(pf1.GetPFStr(), "5 ~ 2 +");
    EXPECT_DOUBLE_EQ(pf1.GetRes(), -3.0);

    TPostfix<double> pf2("2*-3");
    EXPECT_EQ(pf2.GetPFStr(), "2 3 ~ *");
    EXPECT_DOUBLE_EQ(pf2.GetRes(), -6.0);

    TPostfix<double> pf3("2--3");
    EXPECT_EQ(pf3.GetPFStr(), "2 3 ~ -");
    EXPECT_DOUBLE_EQ(pf3.GetRes(), 5.0);

    TPostfix<double> pf4("-(2+3)");
    EXPECT_EQ(pf4.GetPFStr(), "2 3 + ~");
    EXPECT_DOUBLE_EQ(pf4.GetRes(), -5.0);
}

TEST(TPostfixTest, Functions) {
    TPostfix<double> pf1("sin(0)+cos(0)");
    EXPECT_EQ(pf1.GetPFStr(), "0 sin 0 cos +");
    EXPECT_DOUBLE_EQ(pf1.GetRes(), 1.0);

    TPostfix<double> pf2("sqrt(9)+ln(1)");
    EXPECT_EQ(pf2.GetPFStr(), "9 sqrt 1 ln +");
    EXPECT_DOUBLE_EQ(pf2.GetRes(), 3.0);

    TPostfix<double> pf3("sin(cos(0))");
    EXPECT_EQ(pf3.GetPFStr(), "0 cos sin");
    EXPECT_NEAR(pf3.GetRes(), std::sin(1.0), 1e-12);

    TPostfix<double> pf4("sqrt(1+3)");
    EXPECT_EQ(pf4.GetPFStr(), "1 3 + sqrt");
    EXPECT_DOUBLE_EQ(pf4.GetRes(), 2.0);
}

TEST(TPostfixTest, SpacesAreIgnored) {
    TPostfix<double> pf("  2 +   3 * 4  ");
    EXPECT_EQ(pf.GetPFStr(), "2 3 4 * +");
    EXPECT_DOUBLE_EQ(pf.GetRes(), 14.0);
}

TEST(TPostfixTest, DecimalNumbers) {
    TPostfix<double> pf1("1.5+2.5");
    EXPECT_EQ(pf1.GetPFStr(), "1.5 2.5 +");
    EXPECT_DOUBLE_EQ(pf1.GetRes(), 4.0);

    TPostfix<double> pf2(".5+1");
    EXPECT_EQ(pf2.GetPFStr(), ".5 1 +");
    EXPECT_DOUBLE_EQ(pf2.GetRes(), 1.5);
}

TEST(TPostfixTest, GetMainStrReturnsOriginal) {
    const std::string src = " 2 + 3 ";
    TPostfix<double> pf(src);
    EXPECT_EQ(pf.GetMainStr(), src);
}

TEST(TPostfixTest, RepeatedCountPostfix) {
    TPostfix<double> pf("1+2");
    EXPECT_DOUBLE_EQ(pf.GetRes(), 3.0);

    pf.countPostfix();
    EXPECT_DOUBLE_EQ(pf.GetRes(), 3.0);
}

TEST(TPostfixTest, UnknownFunctionThrows) {
    EXPECT_THROW(TPostfix<double>("foo(1)"), std::runtime_error);
}

TEST(TPostfixTest, FunctionRequiresOpenParenthesis) {
    EXPECT_THROW(TPostfix<double>("sin 1"), std::runtime_error);
}

TEST(TPostfixTest, UnbalancedRightParenthesis) {
    EXPECT_THROW(TPostfix<double>("1+2)"), std::runtime_error);
}

TEST(TPostfixTest, UnbalancedLeftParenthesis) {
    EXPECT_THROW(TPostfix<double>("(1+2"), std::runtime_error);
}

TEST(TPostfixTest, ExpressionEndsWithOperator) {
    EXPECT_THROW(TPostfix<double>("1+"), std::runtime_error);
}

TEST(TPostfixTest, UnexpectedCharacter) {
    EXPECT_THROW(TPostfix<double>("1$2"), std::runtime_error);
}

TEST(TPostfixTest, MisplacedOperator) {
    EXPECT_THROW(TPostfix<double>("1*+2"), std::runtime_error);
    EXPECT_THROW(TPostfix<double>("1++2"), std::runtime_error);
}

TEST(TPostfixTest, EmptyExpressionThrows) {
    EXPECT_THROW(TPostfix<double>(""), std::runtime_error);
    EXPECT_THROW(TPostfix<double>("   "), std::runtime_error);
}

TEST(TPostfixTest, DivisionByZeroThrows) {
    EXPECT_THROW(TPostfix<double>("1/0"), std::runtime_error);
}

TEST(TPostfixTest, SqrtNegativeThrows) {
    EXPECT_THROW(TPostfix<double>("sqrt(-1)"), std::runtime_error);
}

TEST(TPostfixTest, LnNonPositiveThrows) {
    EXPECT_THROW(TPostfix<double>("ln(0)"), std::runtime_error);
    EXPECT_THROW(TPostfix<double>("ln(-1)"), std::runtime_error);
}

TEST(TPostfixTest, BadNumberThrows) {
    EXPECT_THROW(TPostfix<double>("1..2+3"), std::runtime_error);
}

TEST(TPostfixTest, NotEnoughOperandsForFunctionThrows) {
    EXPECT_THROW(TPostfix<double>("sin()"), std::runtime_error);
}

TEST(TPostfixTest, NotEnoughOperandsForBinaryOperatorThrows) {
    EXPECT_THROW(TPostfix<double>("1+()"), std::runtime_error);
}

TEST(TPostfixTest, NotEnoughOperandsForUnaryMinusThrows) {
    EXPECT_THROW(TPostfix<double>("-()"), std::runtime_error);
}

TEST(TPostfixTest, BadPostfixExpressionThrows) {
    EXPECT_THROW(TPostfix<double>("()"), std::runtime_error);
}