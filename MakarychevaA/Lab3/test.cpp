#include <gtest/gtest.h>
#include "TPostfix.h"
#include "TStack.h"
#include <cmath>

TEST(PostfixTest, SimpleExpression) {
    TPostfix p("2 + 3 * 4");
    EXPECT_EQ(p.GetPostfix(), "2 3 4 * + ");
    EXPECT_DOUBLE_EQ(p.Calculate(), 14.0);
}

TEST(PostfixTest, ParenthesesAndNested) {
    TPostfix p1("(2 + 3) * 4");
    TPostfix p2("((2 + 3) * (4 - 1))");
    EXPECT_DOUBLE_EQ(p1.Calculate(), 20.0);
    EXPECT_DOUBLE_EQ(p2.Calculate(), 15.0);
}

TEST(PostfixTest, PrecedenceAndAssociativity) {
    TPostfix p1("2 + 3 * 4 - 6 / 2");
    TPostfix p2("10 - 3 - 2");
    TPostfix p3("100 / 5 / 2");
    EXPECT_DOUBLE_EQ(p1.Calculate(), 11.0);
    EXPECT_DOUBLE_EQ(p2.Calculate(), 5.0);
    EXPECT_DOUBLE_EQ(p3.Calculate(), 10.0);
}

TEST(PostfixTest, UnaryMinusAtStartAndAfterParen) {
    TPostfix p1("-5 + 3");
    TPostfix p2("2 * (-3 + 1)");
    EXPECT_DOUBLE_EQ(p1.Calculate(), -2.0);
    EXPECT_DOUBLE_EQ(p2.Calculate(), -4.0);
}

TEST(PostfixTest, UnaryMinusVariants) {
    TPostfix p1("-7");
    TPostfix p4("+5 - 3");
    EXPECT_DOUBLE_EQ(p1.Calculate(), -7.0);
    EXPECT_DOUBLE_EQ(p4.Calculate(), 2.0);
}

TEST(PostfixTest, UnarySignOnlyAtStartOrAfterParen) {
    EXPECT_THROW(TPostfix("2 * -3").Validate(), std::runtime_error);
    EXPECT_THROW(TPostfix("2 + + 3").Validate(), std::runtime_error);
    EXPECT_THROW(TPostfix("2 - -3").Validate(), std::runtime_error);
    EXPECT_NO_THROW(TPostfix("2 * (-3)").Validate());
    EXPECT_NO_THROW(TPostfix("(-5 + 1)").Validate());
}

TEST(PostfixTest, MultipleDotsInNumber) {
    EXPECT_THROW(TPostfix("1.2.3 + 1").Validate(), std::runtime_error);
    EXPECT_THROW(TPostfix(". + 1").Validate(), std::runtime_error);
    EXPECT_NO_THROW(TPostfix("1.23 + 4.5").Validate());
}

TEST(PostfixTest, UnaryMinusBeforeVariable) {
    TPostfix p("-x + 1");
    std::map<std::string, double> vals = { {"x", 3.0} };
    EXPECT_DOUBLE_EQ(p.Calculate(vals), -2.0);
}

TEST(PostfixTest, DecimalNumbers) {
    TPostfix p1("1.5 + 2.5");
    TPostfix p2("0.5 * 0.5");
    EXPECT_DOUBLE_EQ(p1.Calculate(), 4.0);
    EXPECT_DOUBLE_EQ(p2.Calculate(), 0.25);
}

TEST(PostfixTest, DivisionAndByZero) {
    TPostfix p1("10 / 2");
    TPostfix p2("10 / 0");
    TPostfix p3("10 / (2 - 2)");
    EXPECT_DOUBLE_EQ(p1.Calculate(), 5.0);
    EXPECT_THROW(p2.Calculate(), std::runtime_error);
    EXPECT_THROW(p3.Calculate(), std::runtime_error);
}

TEST(PostfixTest, Variables) {
    TPostfix p("x + y * 2");
    std::map<std::string, double> vals = { {"x", 1.0}, {"y", 2.0} };
    EXPECT_DOUBLE_EQ(p.Calculate(vals), 5.0);
}

TEST(PostfixTest, VariablesNegative) {
    TPostfix p("x * y");
    std::map<std::string, double> vals = { {"x", -3.0}, {"y", 4.0} };
    EXPECT_DOUBLE_EQ(p.Calculate(vals), -12.0);
}

TEST(PostfixTest, GetVariablesNoDuplicates) {
    TPostfix p("x + x * x");
    auto vars = p.GetVariables();
    ASSERT_EQ(vars.size(), 1u);
    EXPECT_EQ(vars[0], "x");
}

TEST(PostfixTest, GetVariablesList) {
    TPostfix p1("a + b * c");
    TPostfix p2("2 + 2");
    auto vars = p1.GetVariables();
    ASSERT_EQ(vars.size(), 3u);
    EXPECT_EQ(vars[0], "a");
    EXPECT_EQ(vars[1], "b");
    EXPECT_EQ(vars[2], "c");
    EXPECT_TRUE(p2.GetVariables().empty());
}

TEST(PostfixTest, GetInfixReturnsOriginal) {
    std::string expr = "2 + 3 * (x - 1)";
    TPostfix p(expr);
    EXPECT_EQ(p.GetInfix(), expr);
}

TEST(PostfixTest, ExpVariants) {
    TPostfix p1("exp(0)");
    TPostfix p2("exp(1 + 0)");
    TPostfix p3("2 * exp(0) + 1");
    TPostfix p4("exp(-1)");
    EXPECT_DOUBLE_EQ(p1.Calculate(), 1.0);
    EXPECT_NEAR(p2.Calculate(), std::exp(1.0), 1e-9);
    EXPECT_DOUBLE_EQ(p3.Calculate(), 3.0);
    EXPECT_NEAR(p4.Calculate(), std::exp(-1.0), 1e-9);
}

TEST(PostfixTest, ExpOfVariable) {
    TPostfix p("exp(x)");
    std::map<std::string, double> vals = { {"x", 0.0} };
    EXPECT_DOUBLE_EQ(p.Calculate(vals), 1.0);
}

TEST(PostfixTest, UnbalancedParens) {
    TPostfix p1("(2 + 3");
    TPostfix p2("2 + 3)");
    EXPECT_THROW(p1.Validate(), std::runtime_error);
    EXPECT_THROW(p2.Validate(), std::runtime_error);
}

TEST(PostfixTest, InvalidCharWithPosition) {
    TPostfix p("2 + $3");
    try {
        p.Validate();
        FAIL() << "Expected exception";
    }
    catch (const std::runtime_error& e) {
        std::string msg = e.what();
        EXPECT_NE(msg.find("position"), std::string::npos);
    }
}

TEST(PostfixTest, TrailingOperator) {
    TPostfix p("2 + ");
    EXPECT_THROW(p.Validate(), std::runtime_error);
}

TEST(PostfixTest, EmptyExpression) {
    TPostfix p("");
    EXPECT_THROW(p.Validate(), std::runtime_error);
}

TEST(PostfixTest, OtherValidationErrors) {
    TPostfix p1("* 2");
    TPostfix p2("2 * / 3");
    TPostfix p3("()");
    TPostfix p4("exp 1");
    EXPECT_THROW(p1.Validate(), std::runtime_error);
    EXPECT_THROW(p2.Validate(), std::runtime_error);
    EXPECT_THROW(p3.Validate(), std::runtime_error);
    EXPECT_THROW(p4.Validate(), std::runtime_error);
}

TEST(StackTest, PushPopTopSizeClear) {
    TStack<int> s;
    s.Push(1);
    s.Push(2);
    s.Push(3);
    EXPECT_EQ(s.Size(), 3u);
    EXPECT_EQ(s.Top(), 3);
    s.Pop();
    EXPECT_EQ(s.Top(), 2);
    s.Clear();
    EXPECT_TRUE(s.IsEmpty());
    EXPECT_EQ(s.Size(), 0u);
}

TEST(StackTest, EmptyThrowsAndTemplateTypes) {
    TStack<int> si;
    EXPECT_THROW(si.Pop(), std::underflow_error);
    EXPECT_THROW(si.Top(), std::underflow_error);

    TStack<double> sd;
    sd.Push(1.5);
    sd.Push(2.5);
    EXPECT_DOUBLE_EQ(sd.Top(), 2.5);

    TStack<char> sc;
    sc.Push('a');
    sc.Push('b');
    EXPECT_EQ(sc.Top(), 'b');
}