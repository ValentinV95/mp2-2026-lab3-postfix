// тесты для стека

#include "stack.h"
#include <gtest.h>

TEST(StackTest, EmptyOnCreation) {
    Stack<int> s;
    EXPECT_TRUE(s.isempty());
    EXPECT_EQ(s.size(), 0);
}

TEST(StackTest, PushAndSize) {
    Stack<int> s;
    s.push(10);
    EXPECT_FALSE(s.isempty());
    EXPECT_EQ(s.size(), 1);
    s.push(20);
    EXPECT_EQ(s.size(), 2);
}

TEST(StackTest, SeeTop) {
    Stack<int> s;
    s.push(10);
    s.push(20);
    EXPECT_EQ(s.seetop(), 20);
    EXPECT_EQ(s.size(), 2);
}

TEST(StackTest, Pop) {
    Stack<int> s;
    s.push(10);
    s.push(20);
    s.pop();
    EXPECT_EQ(s.seetop(), 10);
    EXPECT_EQ(s.size(), 1);
    s.pop();
    EXPECT_TRUE(s.isempty());
}

TEST(StackTest, Clear) {
    Stack<int> s;
    s.push(10);
    s.push(20);
    s.clear();
    EXPECT_TRUE(s.isempty());
    EXPECT_EQ(s.size(), 0);
}

TEST(StackTest, PopEmptyThrows) {
    Stack<int> s;
    EXPECT_THROW(s.pop(), std::out_of_range);
}

TEST(StackTest, SeeTopEmptyThrows) {
    Stack<int> s;
    EXPECT_THROW(s.seetop(), std::out_of_range);
}

TEST(StackTest, ReallocateManyElements) {
    Stack<int> s;
    for (int i = 0; i < 100; ++i) {
        s.push(i);
    }
    EXPECT_EQ(s.size(), 100);
    for (int i = 99; i >= 0; --i) {
        EXPECT_EQ(s.seetop(), i);
        s.pop();
    }
    EXPECT_TRUE(s.isempty());
}

TEST(StackTest, CopyConstructor) {
    Stack<int> s1;
    s1.push(10);
    s1.push(20);

    Stack<int> s2 = s1;
    EXPECT_EQ(s2.size(), 2);
    EXPECT_EQ(s2.seetop(), 20);

    s2.push(30);
    EXPECT_EQ(s1.size(), 2);
    EXPECT_EQ(s2.size(), 3);
}

TEST(StackTest, AssignmentOperator) {
    Stack<int> s1;
    s1.push(10);

    Stack<int> s2;
    s2.push(20);
    s2.push(30);

    s2 = s1;
    EXPECT_EQ(s2.size(), 1);
    EXPECT_EQ(s2.seetop(), 10);
}

TEST(StackTest, SelfAssignment) {
    Stack<int> s;
    s.push(10);
    s = s;
    EXPECT_EQ(s.size(), 1);
    EXPECT_EQ(s.seetop(), 10);
}

TEST(StackTest, StringStack) {
    Stack<std::string> s;
    s.push("sorokdva");
    s.push("bratuha");
    EXPECT_EQ(s.seetop(), "bratuha");
    s.pop();
    EXPECT_EQ(s.seetop(), "sorokdva");
}