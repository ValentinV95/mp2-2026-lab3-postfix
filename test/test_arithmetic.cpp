// тесты для вычисления арифметических выражений

#include <gtest.h>
#include "arithmetic.h"

TEST(SplitTest, SimpleNumber) {
    TPostfix p("42");
    auto parts = p.split();
    ASSERT_EQ(parts.size(), 1u);
    EXPECT_EQ(parts[0].text, "42");
    EXPECT_EQ(parts[0].pos, 0u);
}

TEST(SplitTest, SimpleExpression) {
    TPostfix p("12 + 3");
    auto parts = p.split();
    ASSERT_EQ(parts.size(), 3u);
    EXPECT_EQ(parts[0].text, "12");  EXPECT_EQ(parts[0].pos, 0u);
    EXPECT_EQ(parts[1].text, "+");   EXPECT_EQ(parts[1].pos, 3u);
    EXPECT_EQ(parts[2].text, "3");   EXPECT_EQ(parts[2].pos, 5u);
}

TEST(SplitTest, DecimalNumber) {
    TPostfix p("3.14");
    auto parts = p.split();
    ASSERT_EQ(parts.size(), 1u);
    EXPECT_EQ(parts[0].text, "3.14");
}

TEST(SplitTest, LeadingDot) {
    TPostfix p(".5");
    auto parts = p.split();
    ASSERT_EQ(parts.size(), 1u);
    EXPECT_EQ(parts[0].text, ".5");
}

TEST(SplitTest, AllOperators) {
    TPostfix p("1+2-3*4/5");
    auto parts = p.split();
    ASSERT_EQ(parts.size(), 9u);
    EXPECT_EQ(parts[1].text, "+");
    EXPECT_EQ(parts[3].text, "-");
    EXPECT_EQ(parts[5].text, "*");
    EXPECT_EQ(parts[7].text, "/");
}

TEST(SplitTest, Parentheses) {
    TPostfix p("(1+2)");
    auto parts = p.split();
    ASSERT_EQ(parts.size(), 5u);
    EXPECT_EQ(parts[0].text, "(");
    EXPECT_EQ(parts[4].text, ")");
}

TEST(SplitTest, Function) {
    TPostfix p("sin(2)");
    auto parts = p.split();
    ASSERT_EQ(parts.size(), 4u);
    EXPECT_EQ(parts[0].text, "sin");  EXPECT_EQ(parts[0].pos, 0u);
    EXPECT_EQ(parts[1].text, "(");    EXPECT_EQ(parts[1].pos, 3u);
    EXPECT_EQ(parts[2].text, "2");    EXPECT_EQ(parts[2].pos, 4u);
    EXPECT_EQ(parts[3].text, ")");    EXPECT_EQ(parts[3].pos, 5u);
}

TEST(SplitTest, NoSpaces) {
    TPostfix p("2+3*4");
    auto parts = p.split();
    ASSERT_EQ(parts.size(), 5u);
}

TEST(SplitTest, ManySpaces) {
    TPostfix p("  2   +   3  ");
    auto parts = p.split();
    ASSERT_EQ(parts.size(), 3u);
    EXPECT_EQ(parts[0].text, "2");
    EXPECT_EQ(parts[1].text, "+");
    EXPECT_EQ(parts[2].text, "3");
}

TEST(SplitTest, BadSymbol) {
    TPostfix p("2 $ 3");
    try {
        p.split();
        FAIL() << "Expected TExprError";
    }
    catch (const TExprError& e) {
        EXPECT_EQ(e.position(), 2u);
    }
}

TEST(SplitTest, TwoDots) {
    TPostfix p("3.1.4");
    try {
        p.split();
        FAIL() << "Expected TExprError";
    }
    catch (const TExprError& e) {
        EXPECT_EQ(e.position(), 0u);
    }
}

TEST(SplitTest, NoDigits) {
    TPostfix p(".");
    try {
        p.split();
        FAIL() << "Expected TExprError";
    }
    catch (const TExprError& e) {
        EXPECT_EQ(e.position(), 0u);
    }
}

TEST(SplitTest, VariableParsing) {
    TPostfix p("alpha + x1 - b");
    auto parts = p.split();
    ASSERT_EQ(parts.size(), 5u);
    EXPECT_EQ(parts[0].text, "alpha");
    EXPECT_EQ(parts[1].text, "+");
    EXPECT_EQ(parts[2].text, "x1");
    EXPECT_EQ(parts[3].text, "-");
    EXPECT_EQ(parts[4].text, "b");
}

TEST(PostfixTest, VariableTranslation) {
    TPostfix p("a * b + 2");
    EXPECT_EQ(p.getpostfix(), "a b * 2 +");
}

TEST(VariableTest, SimpleVariable) {
    TPostfix p("x + 5");
    p.setvariable("x", 10);
    EXPECT_DOUBLE_EQ(p.calculate(), 15.0);
}

TEST(VariableTest, MultipleVariables) {
    TPostfix p("a * b - 2");
    p.setvariable("a", 3);
    p.setvariable("b", 4);
    EXPECT_DOUBLE_EQ(p.calculate(), 10.0);
}

TEST(VariableTest, VariableUpdate) {
    TPostfix p("x + 1");
    p.setvariable("x", 1);
    EXPECT_DOUBLE_EQ(p.calculate(), 2.0);
    p.setvariable("x", 5);
    EXPECT_DOUBLE_EQ(p.calculate(), 6.0);
}

TEST(VariableTest, VariableWithFunction) {
    TPostfix p("sin(x) + 1");
    p.setvariable("x", 0);
    EXPECT_DOUBLE_EQ(p.calculate(), 1.0);
}

TEST(VariableTest, UnknownVariableThrows) {
    TPostfix p("y + 1");
    try {
        p.calculate();
        FAIL() << "Expected TExprError";
    }
    catch (const TExprError& e) {
        EXPECT_EQ(e.position(), 0u);
    }
}

TEST(PostfixTest, SimpleAddition) {
    TPostfix p("2 + 3");
    EXPECT_EQ(p.getpostfix(), "2 3 +");
}

TEST(PostfixTest, MultiplicationPriority) {
    TPostfix p("2 + 3 * 4");
    EXPECT_EQ(p.getpostfix(), "2 3 4 * +");
}

TEST(PostfixTest, ParenthesesPriority) {
    TPostfix p("(2 + 3) * 4");
    EXPECT_EQ(p.getpostfix(), "2 3 + 4 *");
}

TEST(PostfixTest, UnaryMinusAtStart) {
    TPostfix p("-5 + 3");
    EXPECT_EQ(p.getpostfix(), "5 ~ 3 +");
}

TEST(PostfixTest, UnaryMinusAfterOperator) {
    TPostfix p("2 * -3");
    EXPECT_EQ(p.getpostfix(), "2 3 ~ *");
}

TEST(PostfixTest, FunctionsTranslation) {
    TPostfix p("sin(2) + cos(0)");
    EXPECT_EQ(p.getpostfix(), "2 sin 0 cos +");
}

TEST(PostfixTest, GetInfixWorks) {
    TPostfix p("2+2");
    EXPECT_EQ(p.getinfix(), "2+2");
    p.setinfix("3+3");
    EXPECT_EQ(p.getinfix(), "3+3");
}

TEST(CalculateTest, SimpleMath) {
    TPostfix p("2 + 3 * 4");
    EXPECT_DOUBLE_EQ(p.calculate(), 14.0);
}

TEST(CalculateTest, DivisionAndSubtraction) {
    TPostfix p("10 / 2 - 3");
    EXPECT_DOUBLE_EQ(p.calculate(), 2.0);
}

TEST(CalculateTest, ParenthesesMath) {
    TPostfix p("(2 + 3) * 4");
    EXPECT_DOUBLE_EQ(p.calculate(), 20.0);
}

TEST(CalculateTest, DecimalMath) {
    TPostfix p("3.5 * 2");
    EXPECT_DOUBLE_EQ(p.calculate(), 7.0);
}

TEST(CalculateTest, UnaryMinusMath) {
    TPostfix p("-5 + 2");
    EXPECT_DOUBLE_EQ(p.calculate(), -3.0);

    TPostfix p2("2 * -3.5");
    EXPECT_DOUBLE_EQ(p2.calculate(), -7.0);
}

TEST(CalculateTest, FunctionsMath) {
    TPostfix p("sqrt(16) + sin(0)");
    EXPECT_DOUBLE_EQ(p.calculate(), 4.0);
}

TEST(ErrorTest, DivideByZero) {
    TPostfix p("5 / 0");
    try {
        p.calculate();
        FAIL() << "Expected TExprError";
    }
    catch (const TExprError& e) {
        EXPECT_EQ(e.position(), 2u);
    }
}

TEST(ErrorTest, SqrtNegative) {
    TPostfix p("sqrt(-4)");
    try {
        p.calculate();
        FAIL() << "Expected TExprError";
    }
    catch (const TExprError& e) {
        EXPECT_EQ(e.position(), 0u);
    }
}

TEST(ErrorTest, MissingOperandAtEnd) {
    TPostfix p("2 +");
    try {
        p.getpostfix();
        FAIL() << "Expected TExprError";
    }
    catch (const TExprError& e) {
        EXPECT_EQ(e.position(), 3u);
    }
}

TEST(ErrorTest, TwoNumbersInARow) {
    TPostfix p("2 3 +");
    try {
        p.getpostfix();
        FAIL() << "Expected TExprError";
    }
    catch (const TExprError& e) {
        EXPECT_EQ(e.position(), 2u);
    }
}

TEST(ErrorTest, UnmatchedParentheses) {
    TPostfix p("(2 + 3");
    EXPECT_THROW(p.getpostfix(), TExprError);

    TPostfix p2("2 + 3)");
    EXPECT_THROW(p2.getpostfix(), TExprError);
}