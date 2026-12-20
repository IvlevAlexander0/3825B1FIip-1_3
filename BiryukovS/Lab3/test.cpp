#include "pch.h"
#include "Stack.h"
#include "TPostfix.h"

TEST(Stack, push_pop) {
    Stack<int> st(5);
    EXPECT_TRUE(st.isempty());
    st.push(10);
    st.push(20);
    EXPECT_EQ(st.pop(), 20);
    EXPECT_EQ(st.pop(), 10);
    EXPECT_TRUE(st.isempty());
}

TEST(Stack, top) {
    Stack<int> st(3);
    st.push(7);
    st.push(8);
    EXPECT_EQ(st.topelem(), 8);
    EXPECT_EQ(st.topelem(), 8);
    EXPECT_EQ(st.pop(), 8);
    EXPECT_EQ(st.topelem(), 7);
}

TEST(Stack, copy_and_assign) {
    Stack<int> a(3);
    a.push(1);
    a.push(2);
    Stack<int> b(a);
    a.push(99);
    EXPECT_EQ(b.topelem(), 2);
    Stack<int> c(5);
    c = b;
    EXPECT_EQ(c.topelem(), 2);
}

TEST(Stack, throws) {
    EXPECT_THROW(Stack<int>(-1), std::out_of_range);
    Stack<int> st(1);
    st.push(1);
    EXPECT_THROW(st.push(2), std::out_of_range);
    st.pop();
    EXPECT_THROW(st.pop(), std::out_of_range);
}

TEST(TPostfix, infix_postfix) {
    TPostfix p;
    p.setexpression("2 + 3");
    EXPECT_EQ(p.getinfix(), "2 + 3");
    p.topostfix();
    EXPECT_EQ(p.getpostfix(), "2 3 +");
    p.setexpression("2 + 3 * 4");
    p.topostfix();
    EXPECT_EQ(p.getpostfix(), "2 3 4 * +");
    p.setexpression("(2 + 3) * 4");
    p.topostfix();
    EXPECT_EQ(p.getpostfix(), "2 3 + 4 *");
    p.setexpression("-2 + 3");
    p.topostfix();
    EXPECT_EQ(p.getpostfix(), "2 u- 3 +");
    p.setexpression("sin(x)");
    p.topostfix();
    EXPECT_EQ(p.getpostfix(), "x sin");
}

TEST(TPostfix, numbers) {
    TPostfix p;
    p.setexpression("2,5 + 1.5");
    p.topostfix();
    EXPECT_EQ(p.getpostfix(), "2.5 1.5 +");
    EXPECT_DOUBLE_EQ(p.calc(), 4.0);
}

TEST(TPostfix, calc) {
    TPostfix p;
    p.setexpression("2 + 3");
    p.topostfix();
    EXPECT_DOUBLE_EQ(p.calc(), 5.0);
    p.setexpression("2 + 3 * 4");
    p.topostfix();
    EXPECT_DOUBLE_EQ(p.calc(), 14.0);
    p.setexpression("(2 + 3) * 4");
    p.topostfix();
    EXPECT_DOUBLE_EQ(p.calc(), 20.0);
    p.setexpression("10 - 4 / 2");
    p.topostfix();
    EXPECT_DOUBLE_EQ(p.calc(), 8.0);
    p.setexpression("-2 + 3");
    p.topostfix();
    EXPECT_DOUBLE_EQ(p.calc(), 1.0);
}

TEST(TPostfix, variable) {
    TPostfix p;
    p.setexpression("x * 2");
    p.setvariable("x", 5.0);
    p.topostfix();
    EXPECT_DOUBLE_EQ(p.calc(), 10.0);
}

TEST(TPostfix, sin) {
    TPostfix p;
    p.setexpression("sin(0)");
    p.topostfix();
    EXPECT_DOUBLE_EQ(p.calc(), 0.0);
}

TEST(TPostfix, throws) {
    TPostfix p;
    p.setexpression("");
    EXPECT_THROW(p.topostfix(), std::invalid_argument);
    p.setexpression("2 + # 3");
    EXPECT_THROW(p.topostfix(), std::invalid_argument);
    p.setexpression("(2 + 3");
    EXPECT_THROW(p.topostfix(), std::invalid_argument);
    p.setexpression("2 + 3)");
    EXPECT_THROW(p.topostfix(), std::invalid_argument);
    p.setexpression("2 / 0");
    p.topostfix();
    EXPECT_THROW(p.calc(), std::runtime_error);
    p.setexpression("2 + 2");
    EXPECT_THROW(p.calc(), std::runtime_error);
}