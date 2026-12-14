// тесты для стека

#include "stack.h"
#include <gtest.h>
#include <string>


TEST(TStack, new_stack_is_empty) {
	TStack<int> st;

	EXPECT_TRUE(st.IsEmpty());
	EXPECT_EQ(0u, st.Size());
}

TEST(Tstack, cannot_create_with_zero_capacity) {
	EXPECT_THROW(TStack<int> st(0), std::invalid_argument);
}

TEST(TStack, push_adds_element) {
	TStack<int> st;
	st.Push(3);

	EXPECT_FALSE(st.IsEmpty());
	EXPECT_EQ(1u, st.Size());
	EXPECT_EQ(3, st.Top());
}

TEST(TStack, top_returns_last_pushed_element) {
	TStack<int> st;
	st.Push(1);
	st.Push(2);

	EXPECT_EQ(2, st.Top());
}

TEST(TStack, top_does_not_remove_element) {
	TStack<int> st;
	st.Push(5);
	st.Top();

	EXPECT_EQ(1u, st.Size());
}

TEST(TStack, pop_removes_top_element) {
	TStack<int> st;
	st.Push(1);
	st.Push(2);
	st.Pop();

	EXPECT_EQ(1u, st.Size());
	EXPECT_EQ(1, st.Top());
}

TEST(TStack, pop_of_last_element_makes_stack_empty) {
	TStack<int> st;
	st.Push(1);
	st.Pop();

	EXPECT_TRUE(st.IsEmpty());
}

TEST(TStack, extracts_elements_in_reverse_order)
{
	TStack<int> st;
	st.Push(1);
	st.Push(2);
	st.Push(3);

	EXPECT_EQ(3, st.Top());
	st.Pop();
	EXPECT_EQ(2, st.Top());
	st.Pop();
	EXPECT_EQ(1, st.Top());
}

TEST(TStack, keeps_elements_after_reallocation)
{
	TStack<int> st(1);
	for (int i = 0; i < 100; i++)
		st.Push(i);

	EXPECT_EQ(100u, st.Size());
	for (int i = 99; i >= 0; i--)
	{
		EXPECT_EQ(i, st.Top());
		st.Pop();
	}
}

TEST(TStack, can_push_own_top)
{
	TStack<int> st(1);
	st.Push(7);
	st.Push(st.Top());

	EXPECT_EQ(2u, st.Size());
	EXPECT_EQ(7, st.Top());
}

TEST(TStack, clear_removes_all_elements)
{
	TStack<int> st;
	st.Push(1);
	st.Push(2);
	st.Clear();

	EXPECT_TRUE(st.IsEmpty());
	EXPECT_EQ(0u, st.Size());
}

TEST(TStack, can_be_used_after_clear)
{
	TStack<int> st;
	st.Push(1);
	st.Clear();
	st.Push(4);

	EXPECT_EQ(1u, st.Size());
	EXPECT_EQ(4, st.Top());
}

TEST(TStack, top_throws_on_empty_stack)
{
	TStack<int> st;

	EXPECT_THROW(st.Top(), std::out_of_range);
}

TEST(TStack, pop_throws_on_empty_stack)
{
	TStack<int> st;

	EXPECT_THROW(st.Pop(), std::out_of_range);
}

TEST(TStack, throws_after_all_elements_are_removed)
{
	TStack<int> st;
	st.Push(1);
	st.Pop();

	EXPECT_THROW(st.Pop(), std::out_of_range);
}

TEST(TStack, stores_other_types)
{
	TStack<std::string> st;
	st.Push("abc");
	st.Push("de");

	EXPECT_EQ("de", st.Top());
	EXPECT_EQ(2u, st.Size());
}

TEST(TStack, copy_has_same_content)
{
	TStack<int> a;
	a.Push(1);
	a.Push(2);
	TStack<int> b(a);

	EXPECT_EQ(2u, b.Size());
	EXPECT_EQ(2, b.Top());
}

TEST(TStack, copy_is_independent)
{
	TStack<int> a;
	a.Push(1);
	TStack<int> b(a);
	b.Push(2);
	b.Pop();
	b.Pop();

	EXPECT_EQ(1u, a.Size());
	EXPECT_EQ(1, a.Top());
}

TEST(TStack, copy_of_empty_stack_is_empty)
{
	TStack<int> a;
	TStack<int> b(a);

	EXPECT_TRUE(b.IsEmpty());
}

TEST(TStack, assignment_replaces_content)
{
	TStack<int> a;
	TStack<int> b;
	a.Push(1);
	b.Push(8);
	b.Push(9);
	b = a;

	EXPECT_EQ(1u, b.Size());
	EXPECT_EQ(1, b.Top());
}

TEST(TStack, assignment_does_not_link_stacks)
{
	TStack<int> a;
	TStack<int> b;
	a.Push(1);
	b = a;
	a.Push(2);

	EXPECT_EQ(1u, b.Size());
}

TEST(TStack, self_assignment_keeps_content)
{
	TStack<int> a;
	TStack<int>& same = a;
	a.Push(1);
	a = same;

	EXPECT_EQ(1u, a.Size());
	EXPECT_EQ(1, a.Top());
}