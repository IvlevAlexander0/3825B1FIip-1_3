#include <gtest/gtest.h>
#include "TPostfix.h"
#include "TStack.h"
#include <stdexcept>

// тесты для TStack
TEST(TStackTest, BasicOperations) {
    TStack<int> s;
    EXPECT_TRUE(s.IsEmpty());
    s.Push(1); s.Push(2); s.Push(3);
    EXPECT_EQ(s.GetSize(), 3);
    EXPECT_EQ(s.Top(), 3);
    EXPECT_EQ(s.Pop(), 3);
    EXPECT_EQ(s.Pop(), 2);
}

TEST(TStackTest, Exceptions) {
    TStack<int> s;
    EXPECT_THROW(s.Pop(), std::underflow_error);
    EXPECT_THROW(s.Top(), std::underflow_error);
}

TEST(TStackTest, TopReturnsReference) {
    TStack<int> s;
    s.Push(42);
    const int& ref = s.Top();
    EXPECT_EQ(ref, 42);
    EXPECT_EQ(&ref, &s.Top());
}

// тесты для TPostfix
TEST(TPostfixTest, SimpleTranslation) {
    TPostfix p("2 + 3");
    p.ToPostfix();
    EXPECT_EQ(p.GetPostfix(), "2 3 +");
}

TEST(TPostfixTest, Priorities) {
    TPostfix p("2 + 3 * 4");
    p.ToPostfix();
    EXPECT_EQ(p.GetPostfix(), "2 3 4 * +");
}

TEST(TPostfixTest, Parentheses) {
    TPostfix p("(2 + 3) * 4");
    p.ToPostfix();
    EXPECT_EQ(p.GetPostfix(), "2 3 + 4 *");
}

TEST(TPostfixTest, UnaryMinus) {
    TPostfix p("-5 + 3");
    p.ToPostfix();
    EXPECT_EQ(p.GetPostfix(), "5 ~ 3 +");
}

TEST(TPostfixTest, LnFunction) {
    TPostfix p("ln(5) + 2");
    p.ToPostfix();
    EXPECT_EQ(p.GetPostfix(), "5 ln 2 +");
}

TEST(TPostfixTest, CalculateSimple) {
    TPostfix p("2 + 3 * 4");
    EXPECT_DOUBLE_EQ(p.Calculate(), 14.0);
}

TEST(TPostfixTest, CalculateVariables) {
    TPostfix p("x + y * 2");
    p.SetVariable("x", 10);
    p.SetVariable("y", 5);
    EXPECT_DOUBLE_EQ(p.Calculate(), 20.0);
}

TEST(TPostfixTest, CalculateLn) {
    TPostfix p("ln(1)");
    EXPECT_DOUBLE_EQ(p.Calculate(), 0.0);
}

TEST(TPostfixTest, ErrorMismatchedParentheses) {
    TPostfix p("(2 + 3");
    EXPECT_THROW(p.ToPostfix(), std::invalid_argument);
}

TEST(TPostfixTest, ComplexPriorities) {
    TPostfix p("2 + 3 * 4 - 5 / 5");
    p.ToPostfix();
    EXPECT_EQ(p.GetPostfix(), "2 3 4 * + 5 5 / -");
    EXPECT_DOUBLE_EQ(p.Calculate(), 13.0);
}

TEST(TPostfixTest, NestedParentheses) {
    TPostfix p("(2 + (3 - 1)) * 4");
    p.ToPostfix();
    EXPECT_EQ(p.GetPostfix(), "2 3 1 - + 4 *");
    EXPECT_DOUBLE_EQ(p.Calculate(), 16.0);
}

TEST(TPostfixTest, UnaryMinusAtStart) {
    TPostfix p("-5 + 3");
    p.ToPostfix();
    EXPECT_EQ(p.GetPostfix(), "5 ~ 3 +");
    EXPECT_DOUBLE_EQ(p.Calculate(), -2.0);
}

TEST(TPostfixTest, UnaryMinusAfterParenthesis) {
    TPostfix p("(-5 + 3) * 2");
    p.ToPostfix();
    EXPECT_EQ(p.GetPostfix(), "5 ~ 3 + 2 *");
    EXPECT_DOUBLE_EQ(p.Calculate(), -4.0);
}

TEST(TPostfixTest, DoubleUnaryMinus) {
    TPostfix p("--5");
    p.ToPostfix();
    EXPECT_EQ(p.GetPostfix(), "5 ~ ~");
    EXPECT_DOUBLE_EQ(p.Calculate(), 5.0);
}

TEST(TPostfixTest, LnWithUnaryMinus) {
    TPostfix p("-ln(5)");
    p.ToPostfix();
    EXPECT_EQ(p.GetPostfix(), "5 ln ~");
    EXPECT_DOUBLE_EQ(p.Calculate(), -1.6094379124341003);
}

TEST(TPostfixTest, ErrorEmptyParentheses) {
    TPostfix p("()");
    EXPECT_THROW(p.ToPostfix(), std::invalid_argument);
}

TEST(TPostfixTest, ErrorMissingOperand) {
    TPostfix p("2 + * 3");
    EXPECT_THROW(p.ToPostfix(), std::invalid_argument);
}

TEST(TPostfixTest, VariableStartingWithL) {
    TPostfix p("lnx + 1");
    p.SetVariable("lnx", 5.0);
    p.ToPostfix();
    EXPECT_EQ(p.GetPostfix(), "lnx 1 +");
    EXPECT_DOUBLE_EQ(p.Calculate(), 6.0);
}

TEST(TPostfixTest, ErrorMultipleDots) {
    TPostfix p("1.2.3 + 1");
    EXPECT_THROW(p.ToPostfix(), std::invalid_argument);
}

TEST(TPostfixTest, ErrorTrailingDot) {
    TPostfix p("1. + 2");
    EXPECT_THROW(p.ToPostfix(), std::invalid_argument);
}