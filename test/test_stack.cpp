// тесты для стека

#include "stack.h"
#include <gtest.h>


TEST(TStack, can_create_stack)
{
    ASSERT_NO_THROW(TStack<int> s);
    ASSERT_NO_THROW(TStack<int> s(10));
}


TEST(TStack, cant_create_stack_with_invalid_size)
{
    ASSERT_ANY_THROW(TStack<int> s(0));
    ASSERT_ANY_THROW(TStack<int> s(-5));
}

TEST(TStack, new_stack_is_empty)
{
    TStack<int> s;
    EXPECT_TRUE(s.IsEmpty());
}

TEST(TStack, can_push_element)
{
    TStack<int> s;
    s.Push(5);
    EXPECT_EQ(5, s.Top());
}

TEST(TStack, pop_returns_and_removes_top_element)
{
    TStack<int> s;
    s.Push(1);
    s.Push(2);

    EXPECT_EQ(2, s.Pop());
    EXPECT_EQ(1, s.Top());
    EXPECT_EQ(1, s.size());
}

TEST(TStack, cant_pop_from_empty_stack)
{
    TStack<int> s;
    ASSERT_ANY_THROW(s.Pop());
}

TEST(TStack, cant_get_top_of_empty_stack)
{
    TStack<int> s;
    ASSERT_ANY_THROW(s.Top());
}

TEST(TStack, stack_is_full_when_all_memory_is_used)
{
    TStack<int> s(2);
    s.Push(1);
    s.Push(2);
    EXPECT_TRUE(s.IsFull());
}


TEST(TStack, memory_is_reallocated_when_stack_is_full)
{
    TStack<int> s(2);
    s.Push(1);
    s.Push(2);
    s.Push(3);

    EXPECT_EQ(3, s.Top());
    EXPECT_EQ(3, s.size());
    EXPECT_FALSE(s.IsFull());
}



TEST(TStack, clear_makes_stack_empty)
{
    TStack<int> s;
    s.Push(1);
    s.Push(2);
    s.Clear();

    EXPECT_TRUE(s.IsEmpty());
    EXPECT_EQ(0, s.size());
}


TEST(TStack, can_copy_stack)
{
    TStack<int> s;
    s.Push(1);
    s.Push(2);

    TStack<int> s2(s);

    EXPECT_EQ(2, s2.size());
    EXPECT_EQ(2, s2.Top());
}

TEST(TStack, copied_stack_has_its_own_memory)
{
    TStack<int> s;
    s.Push(1);

    TStack<int> s2(s);
    s2.Push(5);

    EXPECT_EQ(1, s.size());
    EXPECT_EQ(1, s.Top());
}



TEST(TStack, can_assign_stack)
{
    TStack<int> s1;
    TStack<int> s2;

    s1.Push(1);
    s1.Push(2);

    s2 = s1;

    EXPECT_EQ(2, s2.size());
    EXPECT_EQ(2, s2.Top());
}
