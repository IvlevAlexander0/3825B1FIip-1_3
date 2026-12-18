#include "pch.h"
#include <gtest/gtest.h>
#include "../lab3/tstack.h"
#include "../lab3/tpostfix.h"
#include <map>
#include <string>

TEST(TStackTest, ConstructorAndBasic) {
    TStack<int> st(3);
    EXPECT_TRUE(st.IsEmpty());
    EXPECT_FALSE(st.IsFull());
    EXPECT_EQ(st.GetSize(), 0);
    EXPECT_EQ(st.GetCapacity(), 3);

    st.Push(10);
    st.Push(20);
    EXPECT_EQ(st.Top(), 20);
    EXPECT_EQ(st.Pop(), 20);
    EXPECT_EQ(st.Pop(), 10);
    EXPECT_TRUE(st.IsEmpty());
}

TEST(TStackTest, Exceptions) {
    EXPECT_THROW(TStack<int> st(-1), std::invalid_argument);
    EXPECT_THROW(TStack<int> st(MAX_STACK_SIZE + 1), std::invalid_argument);

    TStack<int> st(2);
    EXPECT_THROW(st.Pop(), std::out_of_range);
    EXPECT_THROW(st.Top(), std::out_of_range);

    st.Push(1);
    st.Push(2);
    EXPECT_THROW(st.Push(3), std::overflow_error);
}

TEST(TStackTest, CopyAndAssign) {
    TStack<int> a(3);
    a.Push(1);
    a.Push(2);

    TStack<int> b(a);
    EXPECT_TRUE(a == b);

    TStack<int> c(5);
    c.Push(9);
    c = a;
    EXPECT_TRUE(a == c);
    c = c;
    EXPECT_TRUE(a == c);
}

TEST(TPostfixTest, BasicArithmetic) {
    TPostfix pf("2 + 3 * 4");
    EXPECT_EQ(pf.GetInfix(), "2 + 3 * 4");
    EXPECT_EQ(pf.GetPostfix(), "2 3 4 * +");
    EXPECT_DOUBLE_EQ(pf.Calculate(), 14.0);
}

TEST(TPostfixTest, Parentheses) {
    TPostfix pf("(2 + 3) * 4");
    EXPECT_DOUBLE_EQ(pf.Calculate(), 20.0);
}

TEST(TPostfixTest, UnaryMinus) {
    TPostfix p1("-5 + 3");
    EXPECT_DOUBLE_EQ(p1.Calculate(), -2.0);

    TPostfix p2("2 * (-3 + 1)");
    EXPECT_DOUBLE_EQ(p2.Calculate(), -4.0);
}

TEST(TPostfixTest, Functions) {
    TPostfix p1("sin(0)");
    EXPECT_DOUBLE_EQ(p1.Calculate(), 0.0);

    TPostfix p2("cos(0)");
    EXPECT_DOUBLE_EQ(p2.Calculate(), 1.0);

    TPostfix p3("exp(0)");
    EXPECT_DOUBLE_EQ(p3.Calculate(), 1.0);

    TPostfix p4("ln(1)");
    EXPECT_DOUBLE_EQ(p4.Calculate(), 0.0);
}

TEST(TPostfixTest, VariablesMap) {
    TPostfix pf("x + y * 2");
    std::map<std::string, double> vars = { {"x", 3.0}, {"y", 4.0} };
    EXPECT_DOUBLE_EQ(pf.Calculate(vars), 11.0);
}

TEST(TPostfixTest, SyntaxErrors) {
    EXPECT_THROW(TPostfix("").GetPostfix(), TPostfixError);
    EXPECT_THROW(TPostfix("2 + (3 * 4").GetPostfix(), TPostfixError);
    EXPECT_THROW(TPostfix("2 + 3)").GetPostfix(), TPostfixError);
    EXPECT_THROW(TPostfix("2 + * 3").GetPostfix(), TPostfixError);
    EXPECT_THROW(TPostfix("2 3").GetPostfix(), TPostfixError);
    EXPECT_THROW(TPostfix("2 + @").GetPostfix(), TPostfixError);
    EXPECT_THROW(TPostfix("sin 5").GetPostfix(), TPostfixError);
    EXPECT_THROW(TPostfix("5 +").GetPostfix(), TPostfixError);
    EXPECT_THROW(TPostfix("1.2.3 + 1").GetPostfix(), TPostfixError);
}

TEST(TPostfixTest, UnmatchedParenthesisPosition) {
    try {
        TPostfix pf("(1 + (2 * 3)");
        pf.GetPostfix();
        FAIL() << "Expected TPostfixError";
    }
    catch (const TPostfixError& e) {
        EXPECT_EQ(e.GetPos(), 5);
    }

    try {
        TPostfix pf2("1 + 2)");
        pf2.GetPostfix();
        FAIL() << "Expected TPostfixError";
    }
    catch (const TPostfixError& e) {
        EXPECT_EQ(e.GetPos(), 5);
    }
}

TEST(TPostfixTest, MathErrors) {
    TPostfix p1("1 / (2 - 2)");
    EXPECT_THROW(p1.Calculate(), std::domain_error);

    TPostfix p2("ln(-1)");
    EXPECT_THROW(p2.Calculate(), std::domain_error);
}