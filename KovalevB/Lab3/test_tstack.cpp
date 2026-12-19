#include <gtest/gtest.h>
#include <string>

#include "TStack.h"

TEST(TStack, can_create_stack_with_positive_capacity) {
    ASSERT_NO_THROW(TStack<int> st(10));
}

TEST(TStack, throws_when_create_stack_with_zero_or_negative_capacity) {
    ASSERT_ANY_THROW(TStack<int> st(0));
    ASSERT_ANY_THROW(TStack<int> st(-5));
}

TEST(TStack, new_stack_is_empty) {
    TStack<int> st;
    EXPECT_TRUE(st.IsEmpty());
    EXPECT_EQ(st.Size(), 0u);
}

TEST(TStack, can_push_and_top_element) {
    TStack<int> st;
    st.Push(42);
    EXPECT_FALSE(st.IsEmpty());
    EXPECT_EQ(st.Size(), 1u);
    EXPECT_EQ(st.Top(), 42);
}

TEST(TStack, follows_lifo_order) {
    TStack<int> st;
    st.Push(1);
    st.Push(2);
    st.Push(3);

    EXPECT_EQ(st.Pop(), 3);
    EXPECT_EQ(st.Pop(), 2);
    EXPECT_EQ(st.Pop(), 1);
    EXPECT_TRUE(st.IsEmpty());
}

TEST(TStack, throws_on_pop_from_empty_stack) {
    TStack<int> st;
    ASSERT_THROW(st.Pop(), std::out_of_range);
}

TEST(TStack, throws_on_top_from_empty_stack) {
    TStack<int> st;
    ASSERT_THROW(st.Top(), std::out_of_range);
}

TEST(TStack, grows_automatically_beyond_initial_capacity) {
    TStack<int> st(2);
    for (int i = 0; i < 100; ++i) {
        st.Push(i);
    }
    EXPECT_EQ(st.Size(), 100u);
    EXPECT_EQ(st.Top(), 99);
}

TEST(TStack, can_clear_stack) {
    TStack<std::string> st;
    st.Push("a");
    st.Push("b");
    st.Clear();
    EXPECT_TRUE(st.IsEmpty());
    EXPECT_EQ(st.Size(), 0u);
}

TEST(TStack, copied_stack_is_independent) {
    TStack<int> st1;
    st1.Push(10);
    st1.Push(20);

    TStack<int> st2(st1);
    st2.Pop();
    st2.Push(99);

    EXPECT_EQ(st1.Top(), 20);
    EXPECT_EQ(st2.Top(), 99);
}

TEST(TStack, capacity_is_at_least_requested) {
    TStack<int> st(10);
    EXPECT_GE(st.Capacity(), 10u);
}

TEST(TStack, const_top_works) {
    TStack<int> st;
    st.Push(7);
    const TStack<int>& c = st;
    EXPECT_EQ(c.Top(), 7);
}

TEST(TStack, assignment_makes_independent_copy) {
    TStack<int> a, b;
    a.Push(1);
    b.Push(5);
    b.Push(6);
    b = a;
    b.Push(2);
    EXPECT_EQ(a.Size(), 1u);
    EXPECT_EQ(b.Size(), 2u);
}

TEST(TStack, throws_invalid_argument_on_bad_capacity) {
    EXPECT_THROW(TStack<int>(0), std::invalid_argument);
}