#include "stack.h"
#include <gtest.h>

TEST(TStack, can_create_stack_with_positive_size)
{
    ASSERT_NO_THROW(TStack<int> st(5));
}

TEST(TStack, throws_when_create_stack_with_negative_size)
{
    ASSERT_ANY_THROW(TStack<int> st(-5));
}

TEST(TStack, throws_when_create_too_large_stack)
{
    ASSERT_ANY_THROW(TStack<int> st(MaxStackSize + 1));
}

TEST(TStack, can_create_copied_stack)
{
    TStack<int> st(10);
    ASSERT_NO_THROW(TStack<int> st2(st));
}

TEST(TStack, copied_stack_is_equal_to_source_one)
{
    TStack<int> st(10);
    st.Push(1);
    st.Push(2);
    TStack<int> st2(st);
    EXPECT_EQ(st, st2);
}

TEST(TStack, copied_stack_has_its_own_memory)
{
    TStack<int> st(10);
    st.Push(1);
    TStack<int> st2(st);
    st.Push(2);
    EXPECT_NE(st, st2);
}

TEST(TStack, can_assign_stack_to_itself)
{
    TStack<int> st(10);
    ASSERT_NO_THROW(st = st);
}

TEST(TStack, can_assign_stacks_of_equal_size)
{
    TStack<int> st1(10);
    TStack<int> st2(10);
    st1.Push(1);
    st2 = st1;
    EXPECT_EQ(st1, st2);
}

TEST(TStack, can_assign_stacks_of_different_size)
{
    TStack<int> st1(10);
    TStack<int> st2(5);
    st1.Push(1);
    st2 = st1;
    EXPECT_EQ(st1, st2);
}

TEST(TStack, compare_equal_stacks_return_true)
{
    TStack<int> st1(10);
    TStack<int> st2(10);
    EXPECT_TRUE(st1 == st2);
}

TEST(TStack, compare_stack_with_itself_return_true)
{
    TStack<int> st(10);
    EXPECT_TRUE(st == st);
}

TEST(TStack, stacks_with_different_size_are_not_equal)
{
    TStack<int> st1(10);
    TStack<int> st2(5);
    EXPECT_TRUE(st1 != st2);
}

TEST(TStack, new_stack_is_empty)
{
    TStack<int> st(10);
    EXPECT_TRUE(st.IsEmpty());
}

TEST(TStack, new_stack_is_not_full)
{
    TStack<int> st(10);
    EXPECT_FALSE(st.IsFull());
}

TEST(TStack, can_push_element)
{
    TStack<int> st(10);
    ASSERT_NO_THROW(st.Push(5));
}

TEST(TStack, can_pop_element)
{
    TStack<int> st(10);
    st.Push(5);
    ASSERT_NO_THROW(st.Pop());
}

TEST(TStack, pop_return_correct_value)
{
    TStack<int> st(10);
    st.Push(5);
    EXPECT_EQ(5, st.Pop());
}

TEST(TStack, can_get_top_element)
{
    TStack<int> st(10);
    st.Push(5);
    EXPECT_EQ(5, st.Top());
}

TEST(TStack, top_does_not_remove_element)
{
    TStack<int> st(10);
    st.Push(5);
    st.Top();
    EXPECT_FALSE(st.IsEmpty());
}

TEST(TStack, throws_when_pop_empty_stack)
{
    TStack<int> st(10);
    ASSERT_ANY_THROW(st.Pop());
}

TEST(TStack, throws_when_get_top_of_empty_stack)
{
    TStack<int> st(10);
    ASSERT_ANY_THROW(st.Top());
}

TEST(TStack, throws_when_push_to_full_stack)
{
    TStack<int> st(2);
    st.Push(1);
    st.Push(2);
    ASSERT_ANY_THROW(st.Push(3));
}

TEST(TStack, stack_is_full_after_push_to_size_limit)
{
    TStack<int> st(2);
    st.Push(1);
    st.Push(2);
    EXPECT_TRUE(st.IsFull());
}

TEST(TStack, stack_is_empty_after_pop_all_elements)
{
    TStack<int> st(10);
    st.Push(1);
    st.Push(2);
    st.Pop();
    st.Pop();
    EXPECT_TRUE(st.IsEmpty());
}

TEST(TStack, can_push_and_pop_multiple_elements)
{
    TStack<int> st(10);
    st.Push(1);
    st.Push(2);
    st.Push(3);
    EXPECT_EQ(3, st.Pop());
    EXPECT_EQ(2, st.Pop());
    EXPECT_EQ(1, st.Pop());
}