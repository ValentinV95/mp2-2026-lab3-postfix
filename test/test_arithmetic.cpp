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

TEST(SplitTest, UnknownFunction) {
    TPostfix p("sinn(2)");
    try {
        p.split();
        FAIL() << "Expected TExprError";
    }
    catch (const TExprError& e) {
        EXPECT_EQ(e.position(), 0u);
    }
}