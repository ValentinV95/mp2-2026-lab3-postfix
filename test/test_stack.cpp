// ����� ��� �����

#include "stack.h"
#include <gtest.h>

TEST(TstackTest, creates_with_valid_size) 
{
    ASSERT_NO_THROW(Tstack<int> st(10));
}

TEST(TstackTest, creates_with_default_size) 
{
    ASSERT_NO_THROW(Tstack<int> st);
}

TEST(TstackTest, throws_on_zero_size) 
{
    ASSERT_ANY_THROW(Tstack<int> st(0));
}

TEST(TstackTest, is_empty_after_creation) 
{
    Tstack<int> st(5);
    EXPECT_EQ(1, st.isEmpty());
}

TEST(TstackTest, is_not_empty_after_push) 
{
    Tstack<int> st(5);
    st.push(7);
    EXPECT_EQ(0, st.isEmpty());
}

TEST(TstackTest, is_empty_after_push_and_pop) 
{
    Tstack<int> st(5);
    st.push(7);
    st.pop();
    EXPECT_EQ(1, st.isEmpty());
}

TEST(TstackTest, push_works_without_errors) 
{
    Tstack<int> st(5);
    ASSERT_NO_THROW(st.push(7));
}

TEST(TstackTest, resizes_when_full) 
{
    Tstack<int> st(1);
    st.push(7);
    ASSERT_NO_THROW(st.push(5)); 
}

TEST(TstackTest, pop_works_on_non_empty_stack) 
{
    Tstack<int> st(5);
    st.push(7);
    ASSERT_NO_THROW(st.pop());
}

TEST(TstackTest, throws_when_pop_on_empty) 
{
    Tstack<int> st(5);
    ASSERT_ANY_THROW(st.pop());
}
TEST(TstackTest, top_doesnt_remove_element) 
{
    Tstack<int> st(5);
    st.push(7);
    st.top(); 
    EXPECT_EQ(0, st.isEmpty());
    EXPECT_EQ(7, st.pop());     
}

TEST(TstackTest, throws_when_top_on_empty)
{
    Tstack<int> st(5);
    ASSERT_ANY_THROW(st.top());
}

TEST(TstackTest, clear_works_without_errors) 
{
    Tstack<int> st(5);
    st.push(7);
    st.push(5);
    ASSERT_NO_THROW(st.clear());
}

TEST(TstackTest, clear_makes_stack_empty) 
{
    Tstack<int> st(5);
    st.push(7);
    st.push(5);
    st.clear();
    EXPECT_EQ(1, st.isEmpty());  
    EXPECT_EQ(0, st.sizestack()); 
}

TEST(TstackTest, size_reflects_pushed_elements) 
{
    Tstack<int> st(5);
    st.push(7);
    st.push(5);
    EXPECT_EQ(2, st.sizestack());
}