#include "pch.h"
#include <vector>
#include <string>
#include "TPostfix.h"

TEST(TStackTest, PushTopPop) {
    TStack<int> st;
    st.Push(10);
    st.Push(20);
    EXPECT_EQ(st.Top(), 20);
    st.Pop();
    EXPECT_EQ(st.Top(), 10);
    st.Pop();
    EXPECT_TRUE(st.IsEmpty());
}

TEST(TStackTest, EmptyExceptions) {
    TStack<int> st;
    EXPECT_THROW(st.Top(), std::out_of_range);
    EXPECT_THROW(st.Pop(), std::out_of_range);
}

TEST(TStackTest, ClearStack) {
    TStack<int> st;
    st.Push(1);
    st.Push(2);
    st.Clear();
    EXPECT_TRUE(st.IsEmpty());
}

TEST(TPostfixTest, SimplePostfix) {
    TPostfix p("1 + 2 * 3");
    EXPECT_EQ(p.GetPostfix(), "1 2 3 * +");
}

TEST(TPostfixTest, ParenthesesPostfix) {
    TPostfix p("(1 + 2) * 3");
    EXPECT_EQ(p.GetPostfix(), "1 2 + 3 *");
}

TEST(TPostfixTest, UnaryMinusPostfix) {
    TPostfix p("-1 + 2");
    EXPECT_EQ(p.GetPostfix(), "1 neg 2 +");

    TPostfix p2("3 * (-2)");
    EXPECT_EQ(p2.GetPostfix(), "3 2 neg *");
}

TEST(TPostfixTest, ExpFunctionPostfix) {
    TPostfix p("exp(2) + 1");
    EXPECT_EQ(p.GetPostfix(), "2 exp 1 +");
}

TEST(TPostfixTest, VariablesExtraction) {
    TPostfix p("x + y * x");
    std::vector<std::string> vars = p.GetVariables();
    ASSERT_EQ(vars.size(), 2);
    EXPECT_EQ(vars[0], "x");
    EXPECT_EQ(vars[1], "y");
}

TEST(TPostfixTest, ValidationErrors) {
    EXPECT_THROW(TPostfix("1 + + 2"), std::invalid_argument);
    EXPECT_THROW(TPostfix("(1 + 2"), std::invalid_argument);
    EXPECT_THROW(TPostfix("1 + 2)"), std::invalid_argument);
    EXPECT_THROW(TPostfix("1 + "), std::invalid_argument);
    EXPECT_THROW(TPostfix("a b +"), std::invalid_argument);
    EXPECT_THROW(TPostfix("1.2.3 + 4"), std::invalid_argument);
    EXPECT_THROW(TPostfix("1. + 2"), std::invalid_argument);
    EXPECT_THROW(TPostfix(".5 + 2"), std::invalid_argument);
    EXPECT_THROW(TPostfix(""), std::invalid_argument);
}

TEST(TPostfixTest, EvaluateSimple) {
    TPostfix p("1 + 2 * 3");
    EXPECT_EQ(p.Evaluate(), 7.0);
}

TEST(TPostfixTest, EvaluateParentheses) {
    TPostfix p("(1 + 2) * 3");
    EXPECT_EQ(p.Evaluate(), 9.0);
}

TEST(TPostfixTest, EvaluateUnaryMinus) {
    TPostfix p("-5 + 3");
    EXPECT_EQ(p.Evaluate(), -2.0);

    TPostfix p2("-(2 + 3) * 2");
    std::cout << "Postfix for p2: " << p2.GetPostfix() << std::endl;
    EXPECT_EQ(p2.Evaluate(), -10.0);
}
TEST(TPostfixTest, EvaluateExp) {
    TPostfix p("exp(0)");
    EXPECT_EQ(p.Evaluate(), 1.0);

    TPostfix p2("exp(1)");
    EXPECT_EQ(p2.Evaluate(), std::exp(1.0));
}

TEST(TPostfixTest, EvaluateVariables) {
    TPostfix p("x + y * 2");
    p.SetVariable("x", 3.0);
    p.SetVariable("y", 4.0);
    EXPECT_EQ(p.Evaluate(), 11.0);
}

TEST(TPostfixTest, EvaluateDivisionByZero) {
    TPostfix p("1 / 0");
    EXPECT_THROW(p.Evaluate(), std::invalid_argument);
}

TEST(TPostfixTest, EvaluateMissingVariable) {
    TPostfix p("x + 1");
    EXPECT_THROW(p.Evaluate(), std::invalid_argument);
}

TEST(TPostfixTest, SetUnknownVariableThrows) {
    TPostfix p("x + 1");
    EXPECT_THROW(p.SetVariable("y", 5.0), std::invalid_argument);
}

TEST(TPostfixTest, ExpRequiresParentheses) {
    EXPECT_THROW(TPostfix("exp 2"), std::invalid_argument);
    EXPECT_THROW(TPostfix("exp + 1"), std::invalid_argument);
    EXPECT_NO_THROW(TPostfix("exp(2)"));
    EXPECT_NO_THROW(TPostfix("exp (2)"));
}