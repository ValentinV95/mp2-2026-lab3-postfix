#include <gtest.h>
#include "stack.h"


TEST(TStackTest, DefaultConstructorIsEmpty) {
    TStack<int> s;
    EXPECT_TRUE(s.isEmpty());
    EXPECT_EQ(s.getSize(), 0u);
    EXPECT_EQ(s.getAllocate(), 0u);
    EXPECT_THROW(s.top(), std::out_of_range);
    EXPECT_THROW(s.pop_back(), std::out_of_range);
}

TEST(TStackTest, SizeConstructorPreallocates) {
    TStack<int> s(5);
    EXPECT_TRUE(s.isEmpty());
    EXPECT_EQ(s.getSize(), 0u);
    EXPECT_EQ(s.getAllocate(), 5u);
}

TEST(TStackTest, PushPopTopLifo) {
    TStack<int> s;
    s.push_back(10);
    s.push_back(20);

    EXPECT_FALSE(s.isEmpty());
    EXPECT_EQ(s.getSize(), 2u);
    EXPECT_EQ(s.top(), 20);

    EXPECT_EQ(s.pop_back(), 20);
    EXPECT_EQ(s.top(), 10);
    EXPECT_EQ(s.pop_back(), 10);

    EXPECT_TRUE(s.isEmpty());
    EXPECT_EQ(s.getSize(), 0u);
    EXPECT_THROW(s.top(), std::out_of_range);
    EXPECT_THROW(s.pop_back(), std::out_of_range);
}

TEST(TStackTest, GrowthFromZeroCapacity) {
    TStack<int> s;
    s.push_back(1);
    EXPECT_EQ(s.getAllocate(), 10u);

    for (int i = 2; i <= 10; ++i) {
        s.push_back(i);
    }
    EXPECT_EQ(s.getSize(), 10u);
    EXPECT_EQ(s.getAllocate(), 10u);

    s.push_back(11);
    EXPECT_EQ(s.getSize(), 11u);
    EXPECT_EQ(s.getAllocate(), 15u);
}

TEST(TStackTest, GrowthFromOddCapacity) {
    TStack<int> s(5);
    for (int i = 0; i < 5; ++i) {
        s.push_back(i);
    }
    EXPECT_EQ(s.getSize(), 5u);
    EXPECT_EQ(s.getAllocate(), 5u);

    s.push_back(5);
    EXPECT_EQ(s.getSize(), 6u);
    EXPECT_EQ(s.getAllocate(), 8u);
}

TEST(TStackTest, CopyConstructorDeepCopy) {
    TStack<std::string> a;
    a.push_back("a");
    a.push_back("b");

    TStack<std::string> b(a);
    EXPECT_EQ(a.getSize(), 2u);
    EXPECT_EQ(b.getSize(), 2u);
    EXPECT_EQ(b.top(), "b");

    b.push_back("c");
    EXPECT_EQ(a.getSize(), 2u);
    EXPECT_EQ(b.getSize(), 3u);
    EXPECT_EQ(a.top(), "b");
    EXPECT_EQ(b.top(), "c");
}

TEST(TStackTest, CopyAssignmentAndSelfAssignment) {
    TStack<int> a;
    a.push_back(1);
    a.push_back(2);

    TStack<int> b;
    b.push_back(99);
    b = a;

    EXPECT_EQ(b.getSize(), 2u);
    EXPECT_EQ(b.top(), 2);
    EXPECT_EQ(b.pop_back(), 2);
    EXPECT_EQ(b.pop_back(), 1);

    b = b;
    EXPECT_EQ(b.getSize(), 0u);

    TStack<int> c;
    c.push_back(7);
    c = c;
    EXPECT_EQ(c.getSize(), 1u);
    EXPECT_EQ(c.top(), 7);
}

TEST(TStackTest, MoveConstructor) {
    TStack<int> a;
    a.push_back(1);
    a.push_back(2);

    TStack<int> b(std::move(a));

    EXPECT_EQ(b.getSize(), 2u);
    EXPECT_EQ(b.top(), 2);
    EXPECT_TRUE(a.isEmpty());
    EXPECT_EQ(a.getSize(), 0u);
    EXPECT_EQ(a.getAllocate(), 0u);

    a.push_back(5);
    EXPECT_EQ(a.getSize(), 1u);
    EXPECT_EQ(a.top(), 5);
}

TEST(TStackTest, MoveAssignmentAndSelfMove) {
    TStack<int> a;
    a.push_back(1);

    TStack<int> b;
    b.push_back(2);
    b.push_back(3);

    b = std::move(a);
    EXPECT_EQ(b.getSize(), 1u);
    EXPECT_EQ(b.top(), 1);
    EXPECT_TRUE(a.isEmpty());

    TStack<int> c;
    c.push_back(42);
    c = std::move(c);
    EXPECT_EQ(c.getSize(), 1u);
    EXPECT_EQ(c.top(), 42);
}

TEST(TStackTest, ClearResetsStack) {
    TStack<int> s;
    s.push_back(1);
    s.push_back(2);

    s.clr();
    EXPECT_TRUE(s.isEmpty());
    EXPECT_EQ(s.getSize(), 0u);
    EXPECT_EQ(s.getAllocate(), 0u);
    EXPECT_THROW(s.top(), std::out_of_range);

    s.push_back(3);
    EXPECT_EQ(s.getSize(), 1u);
    EXPECT_EQ(s.top(), 3);
    EXPECT_EQ(s.getAllocate(), 10u);
}

TEST(TStackTest, CopyConstructorFromEmpty) {
    TStack<int> a;
    TStack<int> b(a);
    EXPECT_TRUE(b.isEmpty());
    EXPECT_EQ(b.getSize(), 0u);
    EXPECT_EQ(b.getAllocate(), 0u);
    EXPECT_THROW(b.top(), std::out_of_range);
    b.push_back(1);
    EXPECT_EQ(b.top(), 1);
}

TEST(TStackTest, CopyAssignmentFromEmpty) {
    TStack<int> a;
    TStack<int> b;
    b.push_back(1);
    b.push_back(2);
    b = a;
    EXPECT_TRUE(b.isEmpty());
    EXPECT_EQ(b.getSize(), 0u);
    b.push_back(5);
    EXPECT_EQ(b.top(), 5);
}

TEST(TStackTest, MoveConstructorFromEmpty) {
    TStack<int> a;
    TStack<int> b(std::move(a));
    EXPECT_TRUE(b.isEmpty());
    EXPECT_TRUE(a.isEmpty());
    a.push_back(7);
    EXPECT_EQ(a.top(), 7);
}

TEST(TStackTest, MoveAssignmentFromEmpty) {
    TStack<int> a;
    TStack<int> b;
    b.push_back(1);
    b = std::move(a);
    EXPECT_TRUE(b.isEmpty());
    EXPECT_TRUE(a.isEmpty());
}

TEST(TStackTest, SelfAssignmentOnEmpty) {
    TStack<int> a;
    a = a;
    EXPECT_TRUE(a.isEmpty());
    a.push_back(3);
    EXPECT_EQ(a.top(), 3);
}

TEST(TStackTest, ClearOnEmptyAndRepeated) {
    TStack<int> s;
    s.clr();
    s.clr();
    EXPECT_TRUE(s.isEmpty());
    EXPECT_EQ(s.getAllocate(), 0u);
    s.push_back(1);
    EXPECT_EQ(s.top(), 1);
}

TEST(TStackTest, GrowthFromEvenCapacityFour) {
    TStack<int> s(4);
    for (int i = 0; i < 4; ++i) s.push_back(i);
    EXPECT_EQ(s.getAllocate(), 4u);

    s.push_back(4);
    EXPECT_EQ(s.getAllocate(), 6u);
    EXPECT_EQ(s.top(), 4);
}

TEST(TStackTest, MultipleGrowthStepsPreserveData) {
    TStack<int> s;
    for (int i = 0; i < 10; ++i) s.push_back(i);
    EXPECT_EQ(s.getAllocate(), 10u);

    s.push_back(10);                 // -> 15
    EXPECT_EQ(s.getAllocate(), 15u);
    for (int i = 11; i < 15; ++i) s.push_back(i);
    s.push_back(15);
    EXPECT_EQ(s.getAllocate(), 23u);
    EXPECT_EQ(s.getSize(), 16u);

    for (int i = 15; i >= 0; --i) {
        EXPECT_EQ(s.pop_back(), i);
    }
    EXPECT_TRUE(s.isEmpty());
}

TEST(TStackTest, PopBackKeepsCapacity) {
    TStack<int> s;
    for (int i = 0; i < 11; ++i) s.push_back(i);
    EXPECT_EQ(s.getAllocate(), 15u);
    for (int i = 0; i < 11; ++i) s.pop_back();
    EXPECT_EQ(s.getAllocate(), 15u);
    EXPECT_TRUE(s.isEmpty());
}

TEST(TStackTest, StressThousandElements) {
    TStack<int> s;
    const int N = 1000;
    for (int i = 0; i < N; ++i) s.push_back(i);
    EXPECT_EQ(s.getSize(), (size_t)N);
    for (int i = N - 1; i >= 0; --i) {
        EXPECT_EQ(s.pop_back(), i);
    }
    EXPECT_TRUE(s.isEmpty());
}