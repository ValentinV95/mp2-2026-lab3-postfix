// тесты для стека

#include "stack.h"
#include <gtest.h>

TEST(TStack, can_create_stack_with_positive_length)
{
	ASSERT_NO_THROW(TStack<int> s(5));
}

TEST(TStack, can_create_stack_with_default_length)
{
	ASSERT_NO_THROW(TStack<int> s);
}

TEST(TStack, throws_when_create_stack_with_zero_or_negative_length_or_bigger_than_max)
{
	ASSERT_ANY_THROW(TStack<int> s(0));
	ASSERT_ANY_THROW(TStack<int> s(-5));
	ASSERT_ANY_THROW(TStack<int> s(MAX_STACK_SIZE + 1));
}

TEST(TStack, new_stack_is_empty)
{
	TStack<int> s;

	EXPECT_TRUE(s.IsEmpty());
	EXPECT_EQ(0, s.size());
}

TEST(TStack, can_push_top_and_pop_elements)
{
	TStack<int> s(5);
	s.Push(15);
	s.Push(22);
	s.Push(33);

	EXPECT_FALSE(s.IsEmpty());
	EXPECT_EQ(3, s.size());

	EXPECT_EQ(33, s.Top());

	EXPECT_EQ(33, s.Pop());
	EXPECT_EQ(22, s.Top());
	
	EXPECT_EQ(22, s.Pop());
	EXPECT_EQ(15, s.Top());

	EXPECT_EQ(15, s.Pop());
	EXPECT_TRUE(s.IsEmpty());
	EXPECT_EQ(0, s.size());
}

TEST(TStack, throws_when_top_or_pop_from_empty_stack)
{
	TStack<int> s;

	ASSERT_ANY_THROW(s.Top());
	ASSERT_ANY_THROW(s.Pop());

	s.Push(10);
	s.Pop();

	ASSERT_ANY_THROW(s.Top());
	ASSERT_ANY_THROW(s.Pop());
}

TEST(TStack, can_clear_stack)
{
	TStack<int> s(5);
	s.Push(15);
	s.Push(22);
	s.Push(33);

	s.Clear();

	EXPECT_TRUE(s.IsEmpty());
	EXPECT_EQ(0, s.size());
	ASSERT_ANY_THROW(s.Top());
	ASSERT_ANY_THROW(s.Pop());

	ASSERT_NO_THROW(s.Push(55));
	EXPECT_EQ(55, s.Top());
	EXPECT_EQ(55, s.Pop());
}

TEST(TStack, reallocates_memory_when_stack_is_full)
{
	TStack<int> s(1);

	for (int i = 0; i < 10; ++i) {
		ASSERT_NO_THROW(s.Push(i));
		EXPECT_EQ(i, s.Top());
	}

	EXPECT_EQ(10, s.size()); 
	EXPECT_FALSE(s.IsEmpty());

	for (int i = 9; i >= 0; --i) {
		EXPECT_EQ(i, s.Pop());
	}
	EXPECT_TRUE(s.IsEmpty());
}

TEST(TStack, copied_stack_is_independent_from_original)
{
	TStack<int> s1(1);
	s1.Push(100);
	s1.Push(200);

	TStack<int> s2(s1);
	EXPECT_EQ(s1.size(), s2.size());
	EXPECT_EQ(200, s2.Top());

	s2.Pop();
	s2.Push(300);

	EXPECT_EQ(200, s1.Top());
	EXPECT_EQ(300, s2.Top());
	EXPECT_NE(s1.Top(), s2.Top());

	TStack<int> empty1;
	ASSERT_NO_THROW(TStack<int> empty2(empty1));

	TStack<int> empty3(empty1);
	EXPECT_EQ(empty1.size(), empty3.size());
}

TEST(TStack, Move_contructor_can_move_stack)
{
	TStack<int> s1(5);
	s1.Push(7);
	s1.Push(8);
	s1.Push(9);

	TStack<int> s2(std::move(s1));

	EXPECT_EQ(3, s2.size());
	EXPECT_EQ(9, s2.Pop());
	EXPECT_EQ(8, s2.Pop());
	EXPECT_EQ(7, s2.Pop());

	EXPECT_TRUE(s1.IsEmpty());
	EXPECT_EQ(0, s1.size());
}