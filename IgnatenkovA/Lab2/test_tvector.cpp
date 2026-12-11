#include "matrix.h"
#include <gtest/gtest.h>

TEST(Vector, DefaultSizeAndInitialValues) {
    TVector<int> v;
    EXPECT_EQ(10, v.GetSize());
    EXPECT_EQ(0, v.GetStartIndex());
    for (int i = 0; i < v.GetSize(); ++i) {
        EXPECT_EQ(0, v[i]);
    }
}

TEST(Vector, OffsetAndConstAccess) {
    TVector<int> v(5, 2);
    v[2] = 9;
    v[4] = -3;
    const TVector<int>& c = v;
    EXPECT_EQ(9, c[2]);
    EXPECT_EQ(-3, c[4]);
    EXPECT_THROW(v[1], std::out_of_range);
    EXPECT_THROW(v[5], std::out_of_range);
    EXPECT_THROW(c[-1], std::out_of_range);
    EXPECT_THROW(c[5], std::out_of_range);
}

TEST(Vector, InvalidDimensions) {
    EXPECT_THROW(TVector<int>(-1), std::invalid_argument);
    EXPECT_THROW(TVector<int>(MAX_VECTOR_SIZE + 1), std::invalid_argument);
    EXPECT_THROW(TVector<int>(3, -1), std::invalid_argument);
    EXPECT_THROW(TVector<int>(3, 4), std::invalid_argument);
}

TEST(Vector, MaximumLogicalSizeCanStoreOneElement) {
    TVector<int> v(MAX_VECTOR_SIZE, MAX_VECTOR_SIZE - 1);
    v[MAX_VECTOR_SIZE - 1] = 17;
    EXPECT_EQ(17, v[MAX_VECTOR_SIZE - 1]);
    EXPECT_THROW(v[MAX_VECTOR_SIZE], std::out_of_range);
}

TEST(Vector, EmptyRange) {
    TVector<int> empty(0), shifted(4, 4);
    EXPECT_EQ(0, empty.GetSize());
    EXPECT_THROW(empty[0], std::out_of_range);
    EXPECT_THROW(shifted[3], std::out_of_range);
    EXPECT_THROW(shifted[4], std::out_of_range);
    EXPECT_EQ(0, shifted * shifted);
    EXPECT_TRUE((shifted + shifted) == shifted);
}

TEST(Vector, CopyOwnsItsElements) {
    TVector<int> a(4, 2);
    a[2] = 8;
    TVector<int> b(a);
    b[2] = 3;
    EXPECT_EQ(8, a[2]);
    EXPECT_EQ(3, b[2]);
    EXPECT_EQ(2, b.GetStartIndex());
}

TEST(Vector, AssignmentReplacesRangeAndHandlesSelfAssignment) {
    TVector<int> a(4, 2), b(1);
    a[3] = 7;
    EXPECT_EQ(&b, &(b = a));
    EXPECT_EQ(4, b.GetSize());
    EXPECT_EQ(2, b.GetStartIndex());
    b = b;
    EXPECT_EQ(7, b[3]);
    a[3] = 5;
    EXPECT_EQ(7, b[3]);
}

TEST(Vector, EqualityUsesRangeAndValues) {
    TVector<int> a(4, 1), b(4, 1);
    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a != b);
    b[3] = 1;
    EXPECT_TRUE(a != b);
    EXPECT_FALSE(a == TVector<int>(4));
    EXPECT_FALSE(a == TVector<int>(3, 1));
}

TEST(Vector, ArithmeticWithScalar) {
    TVector<double> a(4, 2);
    a[2] = -2.0;
    a[3] = 3.5;
    auto sum = a + 0.5;
    auto diff = a - 0.5;
    auto product = a * 2.0;
    EXPECT_DOUBLE_EQ(-1.5, sum[2]);
    EXPECT_DOUBLE_EQ(4.0, sum[3]);
    EXPECT_DOUBLE_EQ(-2.5, diff[2]);
    EXPECT_DOUBLE_EQ(3.0, diff[3]);
    EXPECT_DOUBLE_EQ(-4.0, product[2]);
    EXPECT_DOUBLE_EQ(7.0, product[3]);
    EXPECT_EQ(2, sum.GetStartIndex());
    EXPECT_DOUBLE_EQ(3.5, a[3]);
}

TEST(Vector, VectorArithmeticAndDotProduct) {
    TVector<int> a(4, 2), b(4, 2);
    a[2] = 2;
    a[3] = -3;
    b[2] = -4;
    b[3] = 5;
    auto sum = a + b;
    auto diff = a - b;
    EXPECT_EQ(-2, sum[2]);
    EXPECT_EQ(2, sum[3]);
    EXPECT_EQ(6, diff[2]);
    EXPECT_EQ(-8, diff[3]);
    EXPECT_EQ(-23, a * b);
    EXPECT_EQ(-3, a[3]);
    EXPECT_EQ(5, b[3]);
}

TEST(Vector, IncompatibleOperands) {
    TVector<int> a(4, 1), b(5, 1), c(4, 2);
    EXPECT_THROW(a + b, std::invalid_argument);
    EXPECT_THROW(a - b, std::invalid_argument);
    EXPECT_THROW(a * b, std::invalid_argument);
    EXPECT_THROW(a + c, std::invalid_argument);
    EXPECT_THROW(a - c, std::invalid_argument);
    EXPECT_THROW(a * c, std::invalid_argument);
}
