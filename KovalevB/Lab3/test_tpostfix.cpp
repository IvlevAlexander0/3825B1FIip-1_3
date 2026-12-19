#include <gtest/gtest.h>
#include <cmath>
#include <stdexcept>
#include <string>
#include <vector>

#include "TPostfix.h"

namespace {
constexpr double kPi = 3.14159265358979323846;
constexpr double kEps = 1e-6;
}

TEST(TPostfix, returns_original_infix_expression) {
    TPostfix p("a + b * 2");
    EXPECT_EQ(p.GetInfix(), "a + b * 2");
}

TEST(TPostfix, converts_and_calculates_with_operator_priority) {
    TPostfix p("2 + 3 * 4");
    EXPECT_EQ(p.GetPostfix(), "2 3 4 * +");
    EXPECT_NEAR(p.Calculate({}, {}), 14.0, kEps);
}

TEST(TPostfix, respects_parentheses) {
    TPostfix p("(2 + 3) * 4");
    EXPECT_EQ(p.GetPostfix(), "2 3 + 4 *");
    EXPECT_NEAR(p.Calculate({}, {}), 20.0, kEps);
}

TEST(TPostfix, handles_left_associativity_of_sub_and_div) {
    TPostfix p1("10 - 3 - 2");
    EXPECT_EQ(p1.GetPostfix(), "10 3 - 2 -");
    EXPECT_NEAR(p1.Calculate({}, {}), 5.0, kEps);

    TPostfix p2("24 / 6 / 2");
    EXPECT_EQ(p2.GetPostfix(), "24 6 / 2 /");
    EXPECT_NEAR(p2.Calculate({}, {}), 2.0, kEps);
}

TEST(TPostfix, handles_floating_point_numbers) {
    TPostfix p("1.5 + 2.25 * 4");
    EXPECT_EQ(p.GetPostfix(), "1.5 2.25 4 * +");
    EXPECT_NEAR(p.Calculate({}, {}), 10.5, kEps);
}

TEST(TPostfix, handles_unary_minus_at_start) {
    TPostfix p("-5 + 3");
    EXPECT_EQ(p.GetPostfix(), "5 ~ 3 +");
    EXPECT_NEAR(p.Calculate({}, {}), -2.0, kEps);
}

TEST(TPostfix, handles_unary_minus_after_open_paren) {
    TPostfix p("2 * (-3 + 1)");
    EXPECT_EQ(p.GetPostfix(), "2 3 ~ 1 + *");
    EXPECT_NEAR(p.Calculate({}, {}), -4.0, kEps);
}

TEST(TPostfix, handles_nested_unary_minus_in_parens) {
    TPostfix p("-(-5)");
    EXPECT_EQ(p.GetPostfix(), "5 ~ ~");
    EXPECT_NEAR(p.Calculate({}, {}), 5.0, kEps);
}

TEST(TPostfix, calculates_sin_function) {
    TPostfix p("sin(x) + 1");
    EXPECT_EQ(p.GetPostfix(), "x sin 1 +");
    EXPECT_NEAR(p.Calculate({"x"}, {kPi / 2.0}), 2.0, kEps);
}

TEST(TPostfix, calculates_sin_with_unary_minus_and_expression) {
    TPostfix p1("-sin(x)");
    EXPECT_EQ(p1.GetPostfix(), "x sin ~");
    EXPECT_NEAR(p1.Calculate({"x"}, {kPi / 2.0}), -1.0, kEps);

    TPostfix p2("sin(-x)");
    EXPECT_EQ(p2.GetPostfix(), "x ~ sin");
    EXPECT_NEAR(p2.Calculate({"x"}, {kPi / 2.0}), -1.0, kEps);

    TPostfix p3("sin(sin(0))");
    EXPECT_EQ(p3.GetPostfix(), "0 sin sin");
    EXPECT_NEAR(p3.Calculate({}, {}), 0.0, kEps);
}

TEST(TPostfix, handles_multiple_and_repeated_variables) {
    TPostfix p("x * x + 2 * x + y");
    ASSERT_EQ(p.GetVariables().size(), 2u);
    EXPECT_NEAR(p.Calculate({"x", "y"}, {3.0, 5.0}), 20.0, kEps);
}

TEST(TPostfix, throws_when_variable_value_missing_or_size_mismatch) {
    TPostfix p("x + y");
    EXPECT_THROW(p.Calculate({"x"}, {1.0}), std::invalid_argument);
    EXPECT_THROW(p.Calculate({"x", "y"}, {1.0}), std::invalid_argument);
}

TEST(TPostfix, throws_on_empty_or_whitespace_expression) {
    EXPECT_THROW(TPostfix(""), std::invalid_argument);
    EXPECT_THROW(TPostfix("   \t\n "), std::invalid_argument);
    EXPECT_THROW(TPostfix().Calculate({}, {}), std::invalid_argument);
}

TEST(TPostfix, throws_on_unmatched_or_empty_parentheses) {
    EXPECT_THROW(TPostfix("(1 + 2"), std::invalid_argument);
    EXPECT_THROW(TPostfix("1 + 2)"), std::invalid_argument);
    EXPECT_THROW(TPostfix("()"), std::invalid_argument);
    EXPECT_THROW(TPostfix("sin()"), std::invalid_argument);
}

TEST(TPostfix, throws_on_missing_operator) {
    EXPECT_THROW(TPostfix("2 3"), std::invalid_argument);
    EXPECT_THROW(TPostfix("2x"), std::invalid_argument);
    EXPECT_THROW(TPostfix("(1 + 2)(3 + 4)"), std::invalid_argument);
    EXPECT_THROW(TPostfix("x sin(1)"), std::invalid_argument);
}

TEST(TPostfix, throws_on_invalid_operators) {
    EXPECT_NO_THROW(TPostfix("+2"));
    EXPECT_THROW(TPostfix("2 + * 3"), std::invalid_argument);
    EXPECT_THROW(TPostfix("2 + - 3"), std::invalid_argument);
    EXPECT_THROW(TPostfix("--5"), std::invalid_argument);
    EXPECT_THROW(TPostfix("2 + 3 *"), std::invalid_argument);
    EXPECT_THROW(TPostfix("-"), std::invalid_argument);
}

TEST(TPostfix, throws_on_invalid_number_format) {
    EXPECT_THROW(TPostfix("1.2.3 + 1"), std::invalid_argument);
    EXPECT_THROW(TPostfix(".5 + 1"), std::invalid_argument);
    EXPECT_THROW(TPostfix("5. + 1"), std::invalid_argument);
}

TEST(TPostfix, throws_on_unknown_function_or_invalid_sin_usage) {
    EXPECT_THROW(TPostfix("cos(0)"), std::invalid_argument);
    EXPECT_THROW(TPostfix("sin x"), std::invalid_argument);
    EXPECT_THROW(TPostfix("sin"), std::invalid_argument);
}

TEST(TPostfix, reports_error_position_on_invalid_character) {
    try {
        TPostfix p("2 + $");
        FAIL() << "Ожидалось исключение std::invalid_argument";
    } catch (const std::invalid_argument& e) {
        std::string msg = e.what();
        EXPECT_NE(msg.find('4'), std::string::npos);
    }
}

TEST(TPostfix, throws_on_division_by_zero) {
    TPostfix p("10 / (2 - 2)");
    EXPECT_THROW(p.Calculate({}, {}), std::invalid_argument);
}
