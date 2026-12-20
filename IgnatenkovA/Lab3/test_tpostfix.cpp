#include <gtest/gtest.h>
#include "tpostfix.h"
#include <sstream>
#include <stdexcept>

using namespace std;

TEST(TPostfixTest, OriginalAndPostfix) {
    TPostfix p(" 12 + 3 * 4 ");
    EXPECT_EQ(" 12 + 3 * 4 ", p.GetInfix());
    EXPECT_EQ("12 3 4 * +", p.GetPostfix());
    EXPECT_DOUBLE_EQ(24, p.Calculate());
}

TEST(TPostfixTest, Brackets) {
    TPostfix p("((2+3)*4-6)/2");
    EXPECT_EQ("2 3 + 4 * 6 - 2 /", p.GetPostfix());
    EXPECT_DOUBLE_EQ(7, p.Calculate());
}

TEST(TPostfixTest, LeftToRight) {
    TPostfix p("20/5/2-3-1");
    EXPECT_EQ("20 5 / 2 / 3 - 1 -", p.GetPostfix());
    EXPECT_DOUBLE_EQ(-2, p.Calculate());
}

TEST(TPostfixTest, RealNumbers) {
    EXPECT_DOUBLE_EQ(7.25, TPostfix("7.25").Calculate());
    EXPECT_DOUBLE_EQ(3, TPostfix(".5 + 1.25 * 2.").Calculate());
}

TEST(TPostfixTest, UnaryMinus) {
    TPostfix p(" - (2 + 3) * ( -4 )");
    EXPECT_EQ("2 3 + ~ 4 ~ *", p.GetPostfix());
    EXPECT_DOUBLE_EQ(20, p.Calculate());
}

TEST(TPostfixTest, UnaryMinusAfterOperator) {
    TPostfix p("2*-5");
    EXPECT_EQ("2 5 ~ *", p.GetPostfix());
    EXPECT_DOUBLE_EQ(-10, p.Calculate());
    EXPECT_DOUBLE_EQ(-4, TPostfix("8 / -2").Calculate());
    EXPECT_DOUBLE_EQ(-1, TPostfix("2+-3").Calculate());
    EXPECT_DOUBLE_EQ(7, TPostfix("5--2").Calculate());
}

TEST(TPostfixTest, UnaryMinusPriority) {
    TPostfix p("1+2*-(3+4)");
    EXPECT_EQ("1 2 3 4 + ~ * +", p.GetPostfix());
    EXPECT_DOUBLE_EQ(-13, p.Calculate());
    EXPECT_DOUBLE_EQ(-2, TPostfix("2*-exp(0)").Calculate());
}

TEST(TPostfixTest, Exponential) {
    TPostfix p("-exp (-1) + exp(0)");
    EXPECT_EQ("1 ~ exp ~ 0 exp +", p.GetPostfix());
    EXPECT_NEAR(0.6321205588285577, p.Calculate(), 1e-12);
}

TEST(TPostfixTest, NestedFunctions) {
    TPostfix p("exp(exp(2-2))");
    EXPECT_EQ("2 2 - exp exp", p.GetPostfix());
    EXPECT_NEAR(2.718281828459045, p.Calculate(), 1e-12);
}

TEST(TPostfixTest, Variables) {
    TPostfix p("x1 + y_2*x1");
    istringstream input("2\n3.5\n");
    ostringstream output;
    EXPECT_DOUBLE_EQ(9, p.Calculate(input, output));
    EXPECT_EQ("x1 = y_2 = ", output.str());
}

TEST(TPostfixTest, RepeatedCalculation) {
    TPostfix p("exp(x)");
    istringstream input("0\n1\n");
    ostringstream output;
    EXPECT_DOUBLE_EQ(1, p.Calculate(input, output));
    EXPECT_NEAR(2.718281828459045, p.Calculate(input, output), 1e-12);
    EXPECT_EQ("x = x = ", output.str());
}

static void CheckError(const string& expression, const string& expected) {
    try {
        TPostfix p(expression);
        FAIL() << expression;
    }
    catch (const invalid_argument& e) {
        EXPECT_EQ(expected, e.what()) << expression;
    }
}

TEST(TPostfixTest, EmptyExpression) {
    CheckError("", "Пустое выражение, позиция 1");
    CheckError("   ", "Пустое выражение, позиция 1");
}

TEST(TPostfixTest, WrongSymbol) {
    CheckError("2 + @", "Недопустимый символ, позиция 5");
    CheckError("1~2", "Недопустимый символ, позиция 2");
}

TEST(TPostfixTest, WrongNumber) {
    CheckError("1.2.3", "Лишняя точка в числе, позиция 4");
    CheckError(".", "В числе нет цифр, позиция 1");
}

TEST(TPostfixTest, MissingOperator) {
    CheckError("1 2", "Пропущена операция, позиция 3");
    CheckError("2(x)", "Пропущена операция, позиция 2");
    CheckError("(2)x", "Пропущена операция, позиция 4");
}

TEST(TPostfixTest, MissingOperand) {
    CheckError("*2", "Нет операнда перед операцией, позиция 1");
    CheckError("2*+3", "Нет операнда перед операцией, позиция 3");
    CheckError("2*-", "Нет операнда после операции, позиция 3");
    CheckError("4 +  ", "Нет операнда после операции, позиция 3");
    CheckError("(1+)", "Перед скобкой нет операнда, позиция 4");
}

TEST(TPostfixTest, WrongBrackets) {
    CheckError("(1+(2)", "Не закрыта скобка, позиция 1");
    CheckError("2+3)", "Лишняя закрывающая скобка, позиция 4");
    CheckError("( )", "Пустые скобки, позиция 3");
}

TEST(TPostfixTest, WrongFunction) {
    CheckError("sin(1)", "Неизвестная функция sin, позиция 1");
    CheckError("2+exp 3", "После exp нужна открывающая скобка, позиция 3");
    CheckError("exp()", "Пустые скобки, позиция 5");
}

TEST(TPostfixTest, DivisionByZero) {
    EXPECT_THROW(TPostfix("3/(2-2)").Calculate(), domain_error);
}

TEST(TPostfixTest, Overflow) {
    EXPECT_THROW(TPostfix("exp(1000)").Calculate(), overflow_error);
    EXPECT_THROW(TPostfix(string(400, '9')).Calculate(), out_of_range);
}

TEST(TPostfixTest, WrongInput) {
    TPostfix p("a+1");
    istringstream input("5abc\n");
    ostringstream output;
    EXPECT_THROW(p.Calculate(input, output), invalid_argument);
    EXPECT_THROW(p.Calculate(input, output), runtime_error);
}
