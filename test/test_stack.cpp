#include "../gtest/gtest.h"
#include "../include/stack.h"
#include <stdexcept>

TEST(TStackTest, PushElements) {
    TStack<int> st;

    st.push(10);
    st.push(20);
    st.push(30);

    EXPECT_EQ(st.size(), 3);
    EXPECT_FALSE(st.isEmpty());
}

TEST(TStackTest, TopElement) {
    TStack<int> st;

    st.push(10);
    st.push(20);

    EXPECT_EQ(st.top(), 20);
}

TEST(TStackTest, PopElements) {
    TStack<int> st;

    st.push(10);
    st.push(20);

    EXPECT_EQ(st.pop(), 20);
    EXPECT_EQ(st.pop(), 10);

    EXPECT_TRUE(st.isEmpty());
}


TEST(TStackTest, Size) {
    TStack<int> st;

    EXPECT_EQ(st.size(), 0);

    st.push(1);
    st.push(2);

    EXPECT_EQ(st.size(), 2);

    st.pop();

    EXPECT_EQ(st.size(), 1);
}

TEST(TStackTest, Clear) {
    TStack<int> st;

    st.push(1);
    st.push(2);
    st.push(3);

    st.clear();

    EXPECT_TRUE(st.isEmpty());
    EXPECT_EQ(st.size(), 0);
}


TEST(TStackTest, PopEmptyStack) {
    TStack<int> st;

    EXPECT_THROW(st.pop(), runtime_error);
}


TEST(TStackTest, TopEmptyStack) {
    TStack<int> st;

    EXPECT_THROW(st.top(), runtime_error);
}

TEST(TStackTest, EmptyStack) {
    TStack<int> st;

    EXPECT_TRUE(st.isEmpty());
    EXPECT_EQ(0u, st.size());
}

TEST(TStackTest, PushOneElement) {
    TStack<int> st;

    st.push(10);

    EXPECT_FALSE(st.isEmpty());
    EXPECT_EQ(1u, st.size());
    EXPECT_EQ(10, st.top());
}

TEST(TStackTest, PushSeveralElements) {
    TStack<int> st;

    st.push(10);
    st.push(20);
    st.push(30);

    EXPECT_EQ(3u, st.size());
    EXPECT_EQ(30, st.top());
}

TEST(TStackTest, LifoOrder) {
    TStack<int> st;

    st.push(10);
    st.push(20);
    st.push(30);

    EXPECT_EQ(30, st.pop());
    EXPECT_EQ(20, st.pop());
    EXPECT_EQ(10, st.pop());

    EXPECT_TRUE(st.isEmpty());
}

TEST(TStackTest, SizeAfterPop) {
    TStack<int> st;

    st.push(1);
    st.push(2);
    st.push(3);

    st.pop();

    EXPECT_EQ(2u, st.size());
}


TEST(TStackTest, TopDoesNotRemoveElement) {
    TStack<int> st;

    st.push(42);

    EXPECT_EQ(42, st.top());
    EXPECT_EQ(42, st.top());
    EXPECT_EQ(1u, st.size());
}


TEST(TStackTest, ClearStack) {
    TStack<int> st;

    st.push(10);
    st.push(20);
    st.push(30);

    st.clear();

    EXPECT_TRUE(st.isEmpty());
    EXPECT_EQ(0u, st.size());
}


TEST(TStackTest, ReuseAfterClear) {
    TStack<int> st;

    st.push(10);
    st.push(20);
    st.clear();

    st.push(50);

    EXPECT_EQ(50, st.top());
    EXPECT_EQ(1u, st.size());
}


