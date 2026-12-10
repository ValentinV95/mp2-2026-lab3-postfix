// ����� ��� �����

#include "stack.h"
#include <gtest.h>


using namespace std;

TEST(TStack, can_create_stack)
{
    EXPECT_NO_THROW(TStack<int> stack);
}


TEST(TStack, is_empty_after_creation)
{
    TStack<int> stack;

    EXPECT_EQ(0, stack.getSize());
    EXPECT_TRUE(stack.isEmpty());
}


TEST(TStack, is_not_empty_after_push)
{
    TStack<int> stack;
    stack.push(1);

    EXPECT_TRUE(!stack.isEmpty());
}


TEST(TStack, can_get_size_after_pushing)
{
    TStack<int> stack;
    stack.push(1);
    stack.push(2);

    EXPECT_EQ(2, stack.getSize());
}


TEST(TStack, can_get_last_pushed_element)
{
    TStack<int> stack;
    stack.push(1);
    stack.push(2);

    EXPECT_EQ(2, stack.top());
}


TEST(TStack, top_keeps_stack_size)
{
    TStack<int> stack;
    stack.push(1);
    stack.top();

    EXPECT_EQ(1, stack.getSize());
}


TEST(TStack, pop_returns_stored_element)
{
    TStack<int> stack;
    stack.push(1);

    EXPECT_EQ(1, stack.pop());
}


TEST(TStack, can_get_previous_top_after_pop)
{
    TStack<int> stack;
    stack.push(1);
    stack.push(2);
    stack.pop();

    EXPECT_EQ(1, stack.top());
}


TEST(TStack, can_push_third_element)
{
    TStack<int> stack;
    stack.push(1);
    stack.push(2);
    stack.push(3);

    EXPECT_EQ(3, stack.top());
}


TEST(TStack, keeps_old_elements_after_growth)
{
    TStack<int> stack;
    stack.push(1);
    stack.push(2);
    stack.push(3);

    stack.pop();

    EXPECT_EQ(2, stack.pop());
    EXPECT_EQ(1, stack.pop());
}


TEST(TStack, clear_resets_size)
{
    TStack<int> stack;
    stack.push(1);
    stack.push(2);
    stack.clear();

    EXPECT_EQ(0, stack.getSize());
}


TEST(TStack, throws_when_reading_empty_top)
{
    TStack<int> stack;

    EXPECT_THROW(stack.top(), out_of_range);
}


TEST(TStack, throws_when_popping_empty_stack)
{
    TStack<int> stack;

    EXPECT_THROW(stack.pop(), out_of_range);
}


TEST(TStack, can_pop_double_value)
{
    TStack<double> stack;
    stack.push(0.75);

    EXPECT_DOUBLE_EQ(0.75, stack.pop());
}


TEST(TStack, copy_constructor_creates_independent_stack)
{
    TStack<int> s;
    s.push(1);

    TStack<int> copy = s;
    copy.pop();
    copy.push(2);

    EXPECT_EQ(1, s.top());
}
