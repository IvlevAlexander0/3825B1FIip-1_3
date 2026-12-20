#include "pch.h"
TEST(TPostfixTest, ReturnsOriginalFormula) {
    TPostfix formula("2+3");
    EXPECT_EQ(formula.GetFormula(), "2+3");
}
TEST(TPostfixTest, SimpleAdditionToPostfix) {
    TPostfix formula("2+3");
    formula.ToPostfix();
    EXPECT_EQ(formula.GetPostfix(), "2 3 +");
}
TEST(TPostfixTest, OperatorPriority) {
    TPostfix formula("2+3*4");
    formula.ToPostfix();
    EXPECT_EQ(formula.GetPostfix(), "2 3 4 * +");
}
TEST(TPostfixTest, BracketsChangePriority) {
    TPostfix formula("(2+3)*4");
    formula.ToPostfix();
    EXPECT_EQ(formula.GetPostfix(), "2 3 + 4 *");
}
TEST(TPostfixTest, UnaryMinusAtBeginning) {
    TPostfix formula("-5");
    formula.ToPostfix();
    EXPECT_EQ(formula.GetPostfix(), "5 ~");
}
TEST(TPostfixTest, UnaryMinusAfterBracket) {
    TPostfix formula("(-5)");
    formula.ToPostfix();
    EXPECT_EQ(formula.GetPostfix(), "5 ~");
}
TEST(TPostfixTest, UnaryMinusAfterOperator) {
    TPostfix formula("2*-3");
    formula.ToPostfix();
    EXPECT_EQ(formula.GetPostfix(), "2 3 ~ *");
}
TEST(TPostfixTest, CosFunctionWorks) {
    TPostfix formula("cos(0)");
    formula.ToPostfix();
    EXPECT_EQ(formula.GetPostfix(), "0 cos");
}
TEST(TPostfixTest, CalculateNumbers) {
    TPostfix formula("2+3");
    formula.ToPostfix();
    std::stringstream input;
    std::stringstream output;
    EXPECT_DOUBLE_EQ(formula.Calculate(input, output), 5);
}
TEST(TPostfixTest, CalculatePriority) {
    TPostfix formula("2+3*4");
    formula.ToPostfix();
    std::stringstream input;
    std::stringstream output;
    EXPECT_DOUBLE_EQ(formula.Calculate(input, output), 14);
}
TEST(TPostfixTest, CalculateBrackets) {
    TPostfix formula("(2+3)*4");
    formula.ToPostfix();
    std::stringstream input;
    std::stringstream output;
    EXPECT_DOUBLE_EQ(formula.Calculate(input, output), 20);
}
TEST(TPostfixTest, CalculateUnaryMinus) {
    TPostfix formula("-5+2");
    formula.ToPostfix();
    std::stringstream input;
    std::stringstream output;
    EXPECT_DOUBLE_EQ(formula.Calculate(input, output), -3);
}
TEST(TPostfixTest, CalculateCos) {
    TPostfix formula("cos(0)");
    formula.ToPostfix();
    std::stringstream input;
    std::stringstream output;
    EXPECT_DOUBLE_EQ(formula.Calculate(input, output),1);
}
TEST(TPostfixTest, VariableInputWorks) {
    TPostfix formula("a+2");
    formula.ToPostfix();
    std::stringstream input("5");
    std::stringstream output;
    EXPECT_DOUBLE_EQ(formula.Calculate(input, output),7);
}
TEST(TPostfixTest, DivisionByZeroThrows) {
    TPostfix formula("5/0");
    formula.ToPostfix();
    std::stringstream input;
    std::stringstream output;
    EXPECT_THROW(formula.Calculate(input, output), std::runtime_error);
}
TEST(TPostfixTest, EmptyFormulaThrows) {
    EXPECT_THROW(TPostfix(""),std::invalid_argument);
}
TEST(TPostfixTest, MissingClosingBracketThrows) {
    TPostfix formula("(2+3");
    EXPECT_THROW(formula.ToPostfix(),FormulaException);
}
TEST(TPostfixTest, ExtraClosingBracketThrows) {
    TPostfix formula("2+3)");
    EXPECT_THROW(formula.ToPostfix(),FormulaException);
}
TEST(TPostfixTest, TwoOperatorsThrows) {
    TPostfix formula("2++3");
    EXPECT_THROW(formula.ToPostfix(), FormulaException);
}