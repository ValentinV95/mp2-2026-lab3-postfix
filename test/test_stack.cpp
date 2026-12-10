// ����� ��� �����

#include "stack.h"
#include <gtest.h>
#include <string>

TEST(TStack, can_create_stack)
{
    TStack<int> stack;
    EXPECT_TRUE(stack.IsEmpty());
}

TEST(TStack, can_push_element)
{
    TStack<int> stack;
    stack.Push(10);
    EXPECT_EQ(1u, stack.GetSize());
    EXPECT_EQ(10, stack.Top());
}

TEST(TStack, pop_returns_last_added_element)
{
    TStack<int> stack;
    stack.Push(10);
    stack.Push(20);
    EXPECT_EQ(20, stack.Pop());
    EXPECT_EQ(10, stack.Pop());
}

TEST(TStack, pop_from_empty_stack_throws_exception)
{
    TStack<int> stack;
    ASSERT_ANY_THROW(stack.Pop());
}

TEST(TStack, top_of_empty_stack_throws_exception)
{
    TStack<int> stack;
    ASSERT_ANY_THROW(stack.Top());
}

TEST(TStack, increases_capacity_when_stack_is_full)
{
    TStack<int> stack(2);
    stack.Push(1);
    stack.Push(2);
    stack.Push(3);

    EXPECT_EQ(3u, stack.GetSize());
    EXPECT_EQ(4u, stack.GetMaxSize());
    EXPECT_EQ(3, stack.Top());
}

TEST(TStack, can_clear_stack)
{
    TStack<int> stack;
    stack.Push(1);
    stack.Push(2);
    stack.Clear();
    EXPECT_TRUE(stack.IsEmpty());
}

TEST(TStack, can_work_with_string_elements)
{
    TStack<std::string> stack;
    stack.Push("hello");
    EXPECT_EQ(std::string("hello"), stack.Pop());
}

TEST(TStack, can_copy_stack)
{
    TStack<int> stack1;
    stack1.Push(10);
    stack1.Push(20);
    TStack<int> stack2(stack1);

    EXPECT_EQ(2u, stack2.GetSize());
    EXPECT_EQ(20, stack2.Top());
}

TEST(TStack, can_assign_stack)
{
    TStack<int> stack1;
    stack1.Push(10);
    stack1.Push(20);
    TStack<int> stack2;
    stack2 = stack1;

    EXPECT_EQ(2u, stack2.GetSize());
    EXPECT_EQ(20, stack2.Top());
}

TEST(TStack, can_change_top_element)
{
    TStack<int> stack;
    stack.Push(10);
    stack.Top() = 50;

    EXPECT_EQ(50, stack.Top());
}

TEST(TStack, can_clear_empty_stack)
{
    TStack<int> stack;
    stack.Clear();

    EXPECT_TRUE(stack.IsEmpty());
}