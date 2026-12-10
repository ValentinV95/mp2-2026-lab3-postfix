// тесты для стека

#include "stack.h"
#include <gtest.h>
#include <string>
#include <stdexcept>

using namespace std;

TEST(TStack, can_create_with_valid_size) {
	ASSERT_NO_THROW(TStack<int> s1);
	ASSERT_NO_THROW(TStack<int> s2(2));
	ASSERT_NO_THROW(TStack<int> s3(100));

	TStack<int> s;
	EXPECT_TRUE(s.IsEmpty());
	EXPECT_EQ(0, s.Size());
}

TEST(TStack, error_non_positive_size) {
	ASSERT_THROW(TStack<int>(0), invalid_argument);
	ASSERT_THROW(TStack<int>(-6), invalid_argument);
}

TEST(TStack, push_increases_size_and_top_returns_last) {
	TStack<int> s;
	s.Push(1);
	s.Push(2);
	s.Push(3);

	EXPECT_FALSE(s.IsEmpty());
	EXPECT_EQ(3, s.Size());
	EXPECT_EQ(3, s.Top());
	EXPECT_EQ(3, s.Size());
}

TEST(TStack, FILO_order) {
	TStack<int> s;
	s.Push(1);
	s.Push(6);
	s.Push(7);

	EXPECT_EQ(7, s.Pop());
	EXPECT_EQ(6, s.Pop());
	EXPECT_EQ(1, s.Pop());
	EXPECT_TRUE(s.IsEmpty());
	EXPECT_EQ(0, s.Size());
}

TEST(TStack, can_push_after_pop) {
	TStack<int> s;
	s.Push(1);
	s.Pop();
	s.Push(7);

	EXPECT_EQ(1, s.Size());
	EXPECT_EQ(7, s.Top());
}

TEST(TStack, pop_from_empty_throws) {
	TStack<int> s;
	ASSERT_THROW(s.Pop(), out_of_range);

	s.Push(1);
	s.Pop();
	ASSERT_THROW(s.Pop(), out_of_range);
}

TEST(TStack, top_from_empty_throws) {
	TStack<int> s;
	ASSERT_THROW(s.Top(), out_of_range);

	s.Push(1);
	s.Pop();
	ASSERT_THROW(s.Top(), out_of_range);
}

TEST(TStack, grows_beyond_initial_capacity_and_keeps_elements) {
	TStack<int> s(1);
	for (int i = 0; i < 100; i++) {
		ASSERT_NO_THROW(s.Push(i));
	}
	EXPECT_EQ(100, s.Size());

	for (int i = 99; i >= 0; i--) {
		EXPECT_EQ(i, s.Pop());
	}
	EXPECT_TRUE(s.IsEmpty());
}

TEST(TStack, clear_empties_stack) {
	TStack<int> s;
	s.Push(100);
	s.Push(7);
	s.Clear();

	EXPECT_TRUE(s.IsEmpty());
	EXPECT_EQ(0, s.Size());
	ASSERT_THROW(s.Pop(), out_of_range);

	s.Push(4);
	EXPECT_EQ(1, s.Size());
	EXPECT_EQ(4, s.Top());
}

TEST(TStack, clear_empty_stack_is_safe) {
	TStack<int> s;
	ASSERT_NO_THROW(s.Clear());
	EXPECT_TRUE(s.IsEmpty());
}

TEST(TStack, copy_constructor) {
	TStack<int> s;
	s.Push(6);
	s.Push(7);
	TStack<int> c(s);

	EXPECT_EQ(2, c.Size());
	EXPECT_EQ(7, c.Pop());
	EXPECT_EQ(6, c.Pop());

	c.Push(4);
	EXPECT_EQ(2, s.Size());
	EXPECT_EQ(7, s.Top());
}

TEST(TStack, copy_empty_stack_gives_empty) {
	TStack<int> s;
	TStack<int> c(s);
	EXPECT_TRUE(c.IsEmpty());
}

TEST(TStack, assigment_operator) {
	TStack<int> a, b;
	b.Push(6);
	b.Push(7);
	b.Push(2);
	a = b;

	EXPECT_EQ(3, a.Size());
	EXPECT_EQ(2, a.Pop());
	EXPECT_EQ(7, a.Pop());
	EXPECT_EQ(6, a.Pop());

	a.Push(4);
	EXPECT_EQ(3, b.Size());
	EXPECT_EQ(2, b.Top());
}

TEST(TStack, assigment_operator_overwrites_previous_content) {
	TStack<int> a, b;
	a.Push(6);
	a = b;
	EXPECT_TRUE(a.IsEmpty());
}

TEST(TStack, assignment_reallocates_if_needed) {
	TStack<int> a(7);
	TStack<int> b(66);
	for (int i = 0; i < 30; i++) {
		(b.Push(i));
	}
	a = b;
	EXPECT_EQ(30, a.Size());
	a.Push(6);
	EXPECT_EQ(31, a.Size());
	EXPECT_EQ(6, a.Top());
}

TEST(TStack, self_assignment_keeps_elements) {
	TStack<int> s;
	s.Push(1);
	s.Push(2);
	TStack<int>& r = s;
	s = r;
	EXPECT_EQ(2, s.Size());
	EXPECT_EQ(2, s.Pop());
	EXPECT_EQ(1, s.Pop());
}

TEST(TStack, chain_assignment_works) {
	TStack<int> a, b, c;
	c.Push(67);
	a = b = c;
	EXPECT_EQ(67, a.Top());
	EXPECT_EQ(67, b.Top());
	EXPECT_EQ(67, c.Top());
}

TEST(TStack, works_with_double) {
	TStack<double> s;
	s.Push(1.5);
	s.Push(3.5);
	EXPECT_DOUBLE_EQ(3.5, s.Pop());
	EXPECT_DOUBLE_EQ(1.5, s.Pop());
}

TEST(TStack, works_with_string) {
	TStack<string> s;
	s.Push("abc");
	s.Push("def");
	EXPECT_EQ("def", s.Pop());
	EXPECT_EQ("abc", s.Pop());
}