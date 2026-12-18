#include "pch.h"
#include "../Lab#3/TPostfixR.h"

TEST(TStackTest, InitiallyEmpty) {
    TStack<int> st;
    EXPECT_TRUE(st.IsEmpty());
    EXPECT_EQ(st.Size(), 0u);
}

TEST(TStackTest, PushIncreasesSize) {
    TStack<int> st;
    st.Push(10);
    st.Push(20);
    st.Push(30);
    EXPECT_FALSE(st.IsEmpty());
    EXPECT_EQ(st.Size(), 3u);
}

TEST(TStackTest, TopReturnsLastPushed) {
    TStack<int> st;
    st.Push(1);
    st.Push(2);
    st.Push(3);
    EXPECT_EQ(st.Top(), 3);
    EXPECT_EQ(st.Size(), 3u);
}

TEST(TStackTest, PopReturnsLastAndRemoves) {
    TStack<int> st;
    st.Push(1);
    st.Push(2);
    st.Push(3);
    EXPECT_EQ(st.Pop(), 3);
    EXPECT_EQ(st.Pop(), 2);
    EXPECT_EQ(st.Pop(), 1);
    EXPECT_TRUE(st.IsEmpty());
}

TEST(TStackTest, PopEmptyThrows) {
    TStack<int> st;
    EXPECT_THROW(st.Pop(), std::runtime_error);
}

TEST(TStackTest, TopEmptyThrows) {
    TStack<int> st;
    EXPECT_THROW(st.Top(), std::runtime_error);
}

TEST(TStackTest, ClearEmptiesStack) {
    TStack<int> st;
    st.Push(1);
    st.Push(2);
    st.Clear();
    EXPECT_TRUE(st.IsEmpty());
    EXPECT_EQ(st.Size(), 0u);
}

TEST(TStackTest, WorksWithStrings) {
    TStack<std::string> st;
    st.Push("abc");
    st.Push("def");
    EXPECT_EQ(st.Top(), "def");
    EXPECT_EQ(st.Pop(), "def");
    EXPECT_EQ(st.Top(), "abc");
}

TEST(TStackTest, WorksWithDoubles) {
    TStack<double> st;
    st.Push(3.14);
    st.Push(2.71);
    EXPECT_DOUBLE_EQ(st.Pop(), 2.71);
    EXPECT_DOUBLE_EQ(st.Pop(), 3.14);
}

TEST(TStackTest, CopyIsIndependent) {
    TStack<int> a;
    a.Push(1);
    a.Push(2);
    TStack<int> b = a;
    b.Pop();
    EXPECT_EQ(a.Size(), 2u);
    EXPECT_EQ(b.Size(), 1u);
    EXPECT_EQ(a.Top(), 2);
    EXPECT_EQ(b.Top(), 1);
}

TEST(TPostfixTest, GetInfixReturnsOriginal) {
    TPostfix p(" 2 + 3 ");
    EXPECT_EQ(p.GetInfix(), " 2 + 3 ");
}

TEST(TPostfixTest, GetPostfixEmptyBeforeToPostfix) {
    TPostfix p("2+3");
    EXPECT_EQ(p.GetPostfix(), "");
}

TEST(TPostfixTest, SimpleAddition) {
    TPostfix p("2+3");
    ASSERT_TRUE(p.ToPostfix());
    EXPECT_EQ(p.GetPostfix(), "2 3 +");
    EXPECT_DOUBLE_EQ(p.Calculate(), 5.0);
    EXPECT_TRUE(p.GetErrorsText().empty());
}

TEST(TPostfixTest, MultiplicationPriority) {
    TPostfix p("2+3*4");
    ASSERT_TRUE(p.ToPostfix());
    EXPECT_EQ(p.GetPostfix(), "2 3 4 * +");
    EXPECT_DOUBLE_EQ(p.Calculate(), 14.0);
}

TEST(TPostfixTest, ParenthesesChangeOrder) {
    TPostfix p("(2+3)*4");
    ASSERT_TRUE(p.ToPostfix());
    EXPECT_EQ(p.GetPostfix(), "2 3 + 4 *");
    EXPECT_DOUBLE_EQ(p.Calculate(), 20.0);
}
//И. Лумпов
TEST(TPostfixTest, NestedParentheses) {
    TPostfix p("((2+3)*(4-1))");
    ASSERT_TRUE(p.ToPostfix());
    EXPECT_DOUBLE_EQ(p.Calculate(), 15.0);
}

TEST(TPostfixTest, MixedPrecedenceOrder) {
    TPostfix p("a+b*c-d/e");
    ASSERT_TRUE(p.ToPostfix());
    EXPECT_EQ(p.GetPostfix(), "a b c * + d e / -");
}
//И. Лумпов
TEST(TPostfixTest, UnaryMinusAtStart) {
    TPostfix p("-5+3");
    ASSERT_TRUE(p.ToPostfix());
    EXPECT_DOUBLE_EQ(p.Calculate(), -2.0);
}

TEST(TPostfixTest, UnaryMinusBeforeMultiply) {
    TPostfix p("-2*-3");
    ASSERT_TRUE(p.ToPostfix());
    EXPECT_DOUBLE_EQ(p.Calculate(), 6.0);
}
//И. Лумпов
TEST(TPostfixTest, DoubleUnaryMinus) {
    TPostfix p("--5");
    ASSERT_TRUE(p.ToPostfix());
    EXPECT_DOUBLE_EQ(p.Calculate(), 5.0);
}

TEST(TPostfixTest, PlusThenUnaryMinus) {
    TPostfix p("2+-3");
    ASSERT_TRUE(p.ToPostfix());
    EXPECT_DOUBLE_EQ(p.Calculate(), -1.0);
}

TEST(TPostfixTest, UnaryMinusAlone) {
    TPostfix p("-5");
    ASSERT_TRUE(p.ToPostfix());
    EXPECT_DOUBLE_EQ(p.Calculate(), -5.0);
}

TEST(TPostfixTest, ExpOfZero) {
    TPostfix p("exp(0)");
    ASSERT_TRUE(p.ToPostfix());
    EXPECT_NEAR(p.Calculate(), 1.0, 1e-9);
}

TEST(TPostfixTest, ExpOfExpression) {
    TPostfix p("exp(1+1)");
    ASSERT_TRUE(p.ToPostfix());
    EXPECT_NEAR(p.Calculate(), std::exp(2.0), 1e-9);
}

TEST(TPostfixTest, MultipleFunctionCalls) {
    TPostfix p("exp(0)+exp(0)");
    ASSERT_TRUE(p.ToPostfix());
    EXPECT_NEAR(p.Calculate(), 2.0, 1e-9);
}

TEST(TPostfixTest, FloatNumbers) {
    TPostfix p("2.5+3.5");
    ASSERT_TRUE(p.ToPostfix());
    EXPECT_DOUBLE_EQ(p.Calculate(), 6.0);
}

TEST(TPostfixTest, LeadingDotInNumber) {
    TPostfix p(".5+.5");
    ASSERT_TRUE(p.ToPostfix());
    EXPECT_DOUBLE_EQ(p.Calculate(), 1.0);
}

TEST(TPostfixTest, SpacesIgnored) {
    TPostfix p("  2  +  3  ");
    ASSERT_TRUE(p.ToPostfix());
    EXPECT_EQ(p.GetPostfix(), "2 3 +");
    EXPECT_DOUBLE_EQ(p.Calculate(), 5.0);
}

TEST(TPostfixTest, DivisionByZeroThrows) {
    TPostfix p("1/0");
    ASSERT_TRUE(p.ToPostfix());
    EXPECT_THROW(p.Calculate(), std::runtime_error);
}

TEST(TPostfixTest, ComplexExpression) {
    TPostfix p("(1+2)*exp(0)+(3-4)/2");
    ASSERT_TRUE(p.ToPostfix());
    EXPECT_NEAR(p.Calculate(), 2.5, 1e-9);
}

TEST(TPostfixTest, ToPostfixIdempotent) {
    TPostfix p("2+3");
    ASSERT_TRUE(p.ToPostfix());
    std::string first = p.GetPostfix();
    ASSERT_TRUE(p.ToPostfix());
    EXPECT_EQ(p.GetPostfix(), first);
}

TEST(TPostfixTest, CalculateAutoCallsToPostfix) {
    TPostfix p("2*3");
    EXPECT_DOUBLE_EQ(p.Calculate(), 6.0);
}

TEST(TPostfixTest, CalculateTwiceSameResult) {
    TPostfix p("2+3");
    ASSERT_TRUE(p.ToPostfix());
    EXPECT_DOUBLE_EQ(p.Calculate(), 5.0);
    EXPECT_DOUBLE_EQ(p.Calculate(), 5.0);
}

TEST(TPostfixTest, EmptyExpressionError) {
    TPostfix p("");
    EXPECT_FALSE(p.ToPostfix());
    EXPECT_FALSE(p.GetErrorsText().empty());
}

TEST(TPostfixTest, WhitespaceOnlyError) {
    TPostfix p("   ");
    EXPECT_FALSE(p.ToPostfix());
    EXPECT_FALSE(p.GetErrorsText().empty());
}

TEST(TPostfixTest, TrailingOperatorError) {
    TPostfix p("2+");
    EXPECT_FALSE(p.ToPostfix());
    EXPECT_NE(p.GetErrorsText().find("operand"), std::string::npos);
}

TEST(TPostfixTest, LeadingOperatorError) {
    TPostfix p("*2+3");
    EXPECT_FALSE(p.ToPostfix());
    EXPECT_FALSE(p.GetErrorsText().empty());
}

TEST(TPostfixTest, OperatorAfterOperatorError) {
    TPostfix p("2-+3");
    EXPECT_FALSE(p.ToPostfix());
    EXPECT_FALSE(p.GetErrorsText().empty());
}

TEST(TPostfixTest, MissingClosingParenError) {
    TPostfix p("(2+3");
    EXPECT_FALSE(p.ToPostfix());
    EXPECT_NE(p.GetErrorsText().find("closing"), std::string::npos);
}

TEST(TPostfixTest, ExtraClosingParenError) {
    TPostfix p("2+3)");
    EXPECT_FALSE(p.ToPostfix());
    EXPECT_NE(p.GetErrorsText().find("extra"), std::string::npos);
}

TEST(TPostfixTest, MissingOperatorBetweenNumbers) {
    TPostfix p("2 3");
    EXPECT_FALSE(p.ToPostfix());
    EXPECT_FALSE(p.GetErrorsText().empty());
}

TEST(TPostfixTest, ExtraTokenAfterParenthesis) {
    TPostfix p("(2+3)4");
    EXPECT_FALSE(p.ToPostfix());
    EXPECT_FALSE(p.GetErrorsText().empty());
}

TEST(TPostfixTest, InvalidCharacterError) {
    TPostfix p("2+@");
    EXPECT_FALSE(p.ToPostfix());
    EXPECT_NE(p.GetErrorsText().find("Invalid"), std::string::npos);
}

TEST(TPostfixTest, MultipleDotsInNumber) {
    TPostfix p("2.3.4");
    EXPECT_FALSE(p.ToPostfix());
    EXPECT_NE(p.GetErrorsText().find("dots"), std::string::npos);
}

TEST(TPostfixTest, FunctionWithoutParen) {
    TPostfix p("exp 2");
    EXPECT_FALSE(p.ToPostfix());
    EXPECT_FALSE(p.GetErrorsText().empty());
}

TEST(TPostfixTest, ErrorTextHasPosition) {
    TPostfix p("2+");
    EXPECT_FALSE(p.ToPostfix());
    EXPECT_NE(p.GetErrorsText().find("Position"), std::string::npos);
}

TEST(TPostfixTest, CalculateInvalidThrows) {
    TPostfix p("2+");
    EXPECT_THROW(p.Calculate(), std::runtime_error);
}

TEST(TPostfixTest, SingleVariable) {
    TPostfix p("x");
    ASSERT_TRUE(p.ToPostfix());

    std::istringstream in("7\n");
    std::ostringstream out;

    EXPECT_DOUBLE_EQ(p.Calculate(in, out), 7.0);
}

TEST(TPostfixTest, TwoVariablesSum) {
    TPostfix p("a+b");
    ASSERT_TRUE(p.ToPostfix());

    std::istringstream in("5\n3\n");
    std::ostringstream out;

    EXPECT_DOUBLE_EQ(p.Calculate(in, out), 8.0);
}

TEST(TPostfixTest, VariableRepeatedInExpression) {
    TPostfix p("x+x");
    ASSERT_TRUE(p.ToPostfix());

    std::istringstream in("7\n");
    std::ostringstream out;

    EXPECT_DOUBLE_EQ(p.Calculate(in, out), 14.0);
}

TEST(TPostfixTest, ComplexWithVariables) {
    TPostfix p("x+y*z");
    ASSERT_TRUE(p.ToPostfix());

    std::istringstream in("2\n3\n4\n");
    std::ostringstream out;

    EXPECT_DOUBLE_EQ(p.Calculate(in, out), 14.0);
}

TEST(TPostfixTest, VariablesWithFunctions) {
    TPostfix p("x*exp(y)");
    ASSERT_TRUE(p.ToPostfix());

    std::istringstream in("2\n0\n");
    std::ostringstream out;

    EXPECT_NEAR(p.Calculate(in, out), 2.0, 1e-9);
}

TEST(TPostfixTest, BadVariableInputThrows) {
    TPostfix p("x");
    ASSERT_TRUE(p.ToPostfix());

    std::istringstream in("notanumber\n");
    std::ostringstream out;

    EXPECT_THROW(p.Calculate(in, out), std::runtime_error);
}
TEST(TPostfixTest, CalculateUsesCachedVariablesByDefault) {
    TPostfix p("x+1");
    ASSERT_TRUE(p.ToPostfix());
    std::istringstream in1("5\n");
    std::ostringstream out;
    EXPECT_DOUBLE_EQ(p.Calculate(in1, out), 6.0);
    std::istringstream in2("999\n");
    EXPECT_DOUBLE_EQ(p.Calculate(in2, out), 6.0);
}

TEST(TPostfixTest, CalculateRereadsVariablesWhenRequested) {
    TPostfix p("x+1");
    ASSERT_TRUE(p.ToPostfix());
    std::istringstream in1("5\n");
    std::ostringstream out;
    EXPECT_DOUBLE_EQ(p.Calculate(in1, out), 6.0);

    std::istringstream in2("10\n");
    EXPECT_DOUBLE_EQ(p.Calculate(in2, out, true), 11.0);
}

TEST(TPostfixTest, ClearVariablesForcesReread) {
    TPostfix p("x+1");
    ASSERT_TRUE(p.ToPostfix());
    std::istringstream in1("5\n");
    std::ostringstream out;
    EXPECT_DOUBLE_EQ(p.Calculate(in1, out), 6.0);

    p.ClearVariables();
    std::istringstream in2("10\n");
    EXPECT_DOUBLE_EQ(p.Calculate(in2, out), 11.0);
}


TEST(TPostfixTest, ToPostfixPreservesVariables) {
    TPostfix p("x+1");
    ASSERT_TRUE(p.ToPostfix());
    std::istringstream in1("5\n");
    std::ostringstream out;
    EXPECT_DOUBLE_EQ(p.Calculate(in1, out), 6.0);

    ASSERT_TRUE(p.ToPostfix());
    std::istringstream in2("");
    EXPECT_DOUBLE_EQ(p.Calculate(in2, out), 6.0);
}

TEST(TPostfixTest, InputVariablesDirectly) {
    TPostfix p("x+y");
    ASSERT_TRUE(p.ToPostfix());
    std::istringstream in("3\n4\n");
    std::ostringstream out;
    p.InputVariables(in, out);
    EXPECT_DOUBLE_EQ(p.Calculate(in, out), 7.0);
}

TEST(TPostfixTest, InputVariablesSkipsAlreadyKnown) {
    TPostfix p("x+x");
    ASSERT_TRUE(p.ToPostfix());
    std::istringstream in("7\n");
    std::ostringstream out;
    p.InputVariables(in, out);
    EXPECT_NO_THROW(p.InputVariables(in, out));
}

TEST(TPostfixTest, UnaryMinusBeforeParen) {
    TPostfix p("-(2+3)");
    ASSERT_TRUE(p.ToPostfix());
    EXPECT_DOUBLE_EQ(p.Calculate(), -5.0);
}

TEST(TPostfixTest, UnaryMinusBeforeFunction) {
    TPostfix p("-exp(0)");
    ASSERT_TRUE(p.ToPostfix());
    EXPECT_NEAR(p.Calculate(), -1.0, 1e-9);
}

TEST(TPostfixTest, UnaryMinusInsideParen) {
    TPostfix p("2*(3+-4)");
    ASSERT_TRUE(p.ToPostfix());
    EXPECT_DOUBLE_EQ(p.Calculate(), -2.0);
}

TEST(TPostfixTest, NestedExp) {
    TPostfix p("exp(exp(0))");
    ASSERT_TRUE(p.ToPostfix());
    EXPECT_NEAR(p.Calculate(), std::exp(1.0), 1e-9);
}

TEST(TPostfixTest, TripleNestedExp) {
    TPostfix p("exp(exp(exp(0)))");
    ASSERT_TRUE(p.ToPostfix());
    EXPECT_NEAR(p.Calculate(), std::exp(std::exp(1.0)), 1e-9);
}

TEST(TPostfixTest, EmptyParensError) {
    TPostfix p("()");
    EXPECT_FALSE(p.ToPostfix());
    EXPECT_FALSE(p.GetErrorsText().empty());
}

TEST(TPostfixTest, EmptyFuncArgError) {
    TPostfix p("exp()");
    EXPECT_FALSE(p.ToPostfix());
    EXPECT_FALSE(p.GetErrorsText().empty());
}

TEST(TPostfixTest, MultipleTokenizeErrors) {
    TPostfix p("2+@+$");
    EXPECT_FALSE(p.ToPostfix());
    std::string text = p.GetErrorsText();
    size_t count = 0, pos = 0;
    while ((pos = text.find("Position", pos)) != std::string::npos) {
        ++count;
        ++pos;
    }
    EXPECT_GE(count, 2u);
}

TEST(TPostfixTest, UnderscoreVariableNames) {
    TPostfix p("_x+_y");
    ASSERT_TRUE(p.ToPostfix());
    std::istringstream in("1\n2\n");
    std::ostringstream out;
    EXPECT_DOUBLE_EQ(p.Calculate(in, out), 3.0);
}

TEST(TPostfixTest, AlnumVariableNames) {
    TPostfix p("x1+x2");
    ASSERT_TRUE(p.ToPostfix());
    std::istringstream in("4\n5\n");
    std::ostringstream out;
    EXPECT_DOUBLE_EQ(p.Calculate(in, out), 9.0);
} 