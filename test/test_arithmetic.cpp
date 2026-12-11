#include "../gtest/gtest.h"
#include "../include/arithmetic.h"

double calculateExpression(const string& expression) {
    TPostfix<double> postfix;

    vector<string> leks = postfix.toleks(expression);
    postfix.toPostfix(leks);

    return postfix.calculate();
}

TEST(TPostfixTest, LexicalAnalysis) {
    TPostfix<double> postfix;

    vector<string> expected = {
        "2", "+", "3", "*", "4"
    };

    EXPECT_EQ(postfix.toleks("2 + 3 * 4"), expected);
}


TEST(TPostfixTest, ConvertToPostfix) {
    TPostfix<double> postfix;

    vector<string> leks = postfix.toleks("2 + 3 * 4");

    string result = postfix.toPostfix(leks);

    EXPECT_EQ(result, "2 3 4 * + ");
}


TEST(TPostfixTest, OperatorPriority) {
    EXPECT_DOUBLE_EQ(calculateExpression("2 + 3 * 4"), 14);
}

TEST(TPostfixTest, Parentheses) {
    EXPECT_DOUBLE_EQ(calculateExpression("(2 + 3) * 4"), 20);
}

TEST(TPostfixTest, NestedParentheses) {
    EXPECT_DOUBLE_EQ(calculateExpression("((2 + 3) * (4 + 1))"), 25);
}

TEST(TPostfixTest, LeftAssociativity) {
    EXPECT_DOUBLE_EQ(calculateExpression("10 - 2 - 3"), 5);
}

TEST(TPostfixTest, Division) {
    EXPECT_DOUBLE_EQ(calculateExpression("20 / 4"), 5);
}

TEST(TPostfixTest, FloatingPointNumbers) {
    EXPECT_DOUBLE_EQ(calculateExpression("2.5 * 2"), 5);
}


TEST(TPostfixTest, ScientificNotation) {
    EXPECT_NEAR(calculateExpression("1e~3 + 2"), 2.001, 1e-10);
}

TEST(TPostfixTest, UnaryMinus) {
    EXPECT_DOUBLE_EQ(calculateExpression("(~5)"), -5);
}

TEST(TPostfixTest, UnaryMinusInExpression) {
    EXPECT_DOUBLE_EQ(calculateExpression("(~5 + 2)"), -3);
}


TEST(TPostfixTest, Variable) {
    TPostfix<double> postfix;

    vector<string> leks = postfix.toleks("x + 2");
    postfix.toPostfix(leks);

    istringstream input("7\n");
    streambuf* oldInput = cin.rdbuf(input.rdbuf());

    double result = postfix.calculate();

    cin.rdbuf(oldInput);

    EXPECT_DOUBLE_EQ(result, 9);
}


TEST(TPostfixTest, DivisionByZero) {
    EXPECT_THROW(calculateExpression("10 / 0"), invalid_argument);
}

TEST(TPostfixTest, EmptyExpression) {
    TPostfix<double> postfix;

    EXPECT_THROW(postfix.toleks(""), invalid_argument);
}


TEST(TPostfixTest, ExpressionEndsWithOperator) {
    TPostfix<double> postfix;

    EXPECT_THROW(postfix.toleks("2 +"), invalid_argument);
}


TEST(TPostfixTest, TwoNumbersWithoutOperator) {
    TPostfix<double> postfix;

    EXPECT_THROW(postfix.toleks("2 3"), invalid_argument);
}


TEST(TPostfixTest, TwoOperatorsInRow) {
    TPostfix<double> postfix;

    EXPECT_THROW(postfix.toleks("2 + * 3"), invalid_argument);
}


TEST(TPostfixTest, UnbalancedParentheses) {
    TPostfix<double> postfix;

    EXPECT_THROW(postfix.toleks("(2 + 3"), invalid_argument);
}


TEST(TPostfixTest, ExtraClosingParenthesis) {
    TPostfix<double> postfix;

    EXPECT_THROW(postfix.toleks("2 + 3)"), invalid_argument);
}

TEST(TPostfixTest, SimpleExpression) {
    TPostfix<double> p;

    std::vector<std::string> leks = p.toleks("2+3");

    EXPECT_EQ(3u, leks.size());
    EXPECT_EQ("2", leks[0]);
    EXPECT_EQ("+", leks[1]);
    EXPECT_EQ("3", leks[2]);

    EXPECT_EQ("2 3 + ", p.toPostfix(leks));
}

TEST(TPostfixTest, ParenthesesPriority) {
    TPostfix<double> p;

    std::vector<std::string> leks = p.toleks("(2+3)*4");

    EXPECT_EQ("2 3 + 4 * ", p.toPostfix(leks));
}



TEST(TPostfixTest, CalculateComplexExpression) {
    TPostfix<double> p;

    std::vector<std::string> leks = p.toleks("(10+5)*2-8/4");
    p.toPostfix(leks);

    EXPECT_DOUBLE_EQ(28.0, p.calculate());
}


TEST(TPostfixTest, MultipleDecimalPoints) {
    TPostfix<double> p;

    EXPECT_THROW(p.toleks("1.2.3"), std::invalid_argument);
}