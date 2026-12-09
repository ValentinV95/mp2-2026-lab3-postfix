// тесты для стека

#include "stack.h"
#include <gtest.h>

TEST(TStack, can_create_stack_with_positive_leght) {
	ASSERT_NO_THROW(TStack<int> st(3));
}

TEST(TStack, can_create_stack_without_arg) {
	ASSERT_NO_THROW(TStack<int> st());
}

TEST(TStack, can_GetSize) {
	
	TStack<int> st(4);

	EXPECT_EQ(st.GetSize(),0);
}

TEST(TStack, can_GetSize_after_add_element) {

	TStack<int> st(4);
	st.push_back(3);
	st.push_back(2);

	EXPECT_EQ(st.GetSize(), 2);
}

TEST(TStack, can_GetCapasity) {

	TStack<int> st(4);

	EXPECT_EQ(st.GetCapasity(), 4);
}

TEST(TStack, corect_clr) {
	TStack<int> st(3);
	st.push_back(2);
	st.clr();
	EXPECT_EQ(st.GetSize(), 0);
}

TEST(TStack, corect_IsEmpty_if_stack_empty) {
	TStack<int> st(3);
	EXPECT_EQ(st.IsEmpty(), 1);
}

TEST(TStack, corect_IsEmpty_if_stack_not_empty) {
	TStack<int> st(3);
	st.push_back(1);
	EXPECT_EQ(st.IsEmpty(), 0);
}

TEST(TStack, corect_top_if_stack_empty) {
	TStack<int> st(3);
	EXPECT_ANY_THROW(st.top());
}

TEST(TStack, corect_top_if_stack_not_emty) {
	TStack<int> st(3);
	st.push_back(1);
	EXPECT_EQ(st.top(), 1);
}

TEST(TStack, corect_pop_if_stack_empty) {
	TStack<int> st(3);
	EXPECT_ANY_THROW(st.pop());
}

TEST(TStack, corect_return_pop_if_stack_not_empty) {
	TStack<int> st(3);
	st.push_back(1);
	
	EXPECT_EQ(st.pop(), 1);
}

TEST(TStack, corect_size_after_pop_if_stack_not_empty) {
	TStack<int> st(3);
	st.push_back(1);
	st.push_back(1);
	st.pop();
	EXPECT_EQ(st.GetSize(), 1);
}

TEST(TStack, corect_ellement_on_top_after_push_back) {
	TStack<int> st(4);
	st.push_back(3);
	

	EXPECT_EQ(st.top(), 3);
}

TEST(TStack, corect_new_capasity_after_push_back_with_old_even_capasity) { // подумать над названием теста

	TStack<int> st(4);
	st.push_back(3);
	st.push_back(2);
	st.push_back(2);
	st.push_back(2);
	st.push_back(2);

	EXPECT_EQ(st.GetCapasity(), 6);
}

TEST(TStack, corect_element_on_top_after_push_back_with_old_even_capasity) { // подумать над названием теста

	TStack<int> st(4);
	st.push_back(3);
	st.push_back(2);
	st.push_back(2);
	st.push_back(2);
	st.push_back(2);

	EXPECT_EQ(st.top(), 2);
}

TEST(TStack, corect_new_capasity_after_push_back_with_old_odd_capasity) { // подумать над названием теста

	TStack<int> st(3);
	st.push_back(3);
	st.push_back(2);
	st.push_back(2);
	st.push_back(2);
	

	EXPECT_EQ(st.GetCapasity(), 5);
}

TEST(TStack, corect_new_element_on_top_after_push_back_with_old_odd_capasity) { // подумать над названием теста

	TStack<int> st(3);
	st.push_back(3);
	st.push_back(2);
	st.push_back(2);
	st.push_back(2);


	EXPECT_EQ(st.top(), 2);
}


TEST(TStack, corect_new_capasity_after_push_back_with_zero_odd_capasity) { // подумать над названием теста

	TStack<int> st;
	
	st.push_back(3);

	EXPECT_EQ(st.GetCapasity(), 10);
}

TEST(TStack, corect_new_element_on_top_after_push_back_with_zero_odd_capasity) { // подумать над названием теста

	TStack<int> st;

	st.push_back(3);

	EXPECT_EQ(st.top(), 3);
}
