#include <gtest/gtest.h>
#include "matrix123.h"
#include <sstream>

TEST(TVectorTest, ConstructorAndAccess) {
    TVector<int> v(3, 1);
    EXPECT_EQ(v.GetSize(), 3);
    EXPECT_EQ(v.GetStartIndex(), 1);
    EXPECT_EQ(v[1], 0);
    v[1] = 10;
    EXPECT_EQ(v[1], 10);
}

TEST(TVectorTest, Exceptions) {
    EXPECT_THROW(TVector<int> v(-1), std::invalid_argument);
    TVector<int> v(3);
    EXPECT_THROW(v[-1], std::out_of_range);
    EXPECT_THROW(v[3], std::out_of_range);
}

TEST(TVectorTest, CopyAndAssign) {
    TVector<int> a(3);
    a[0] = 1; a[1] = 2; a[2] = 3;

    TVector<int> b(a);
    EXPECT_TRUE(a == b);

    TVector<int> c(5);
    c = a;
    EXPECT_EQ(c.GetSize(), 3);
    EXPECT_TRUE(a == c);
}

TEST(TVectorTest, Equality) {
    TVector<int> a(3), b(3);
    EXPECT_TRUE(a == b);
    a[0] = 5;
    EXPECT_TRUE(a != b);
}

TEST(TVectorTest, ScalarOperations) {
    TVector<int> a(3);
    a[0] = 1; a[1] = 2; a[2] = 3;

    TVector<int> b = a + 10;
    EXPECT_EQ(b[0], 11);

    TVector<int> c = a - 1;
    EXPECT_EQ(c[0], 0);

    TVector<int> d = a * 2;
    EXPECT_EQ(d[2], 6);
}

TEST(TVectorTest, VectorOperations) {
    TVector<int> a(2), b(2);
    a[0] = 1; a[1] = 2;
    b[0] = 3; b[1] = 4;

    TVector<int> sum = a + b;
    EXPECT_EQ(sum[0], 4);
    EXPECT_EQ(sum[1], 6);

    TVector<int> diff = b - a;
    EXPECT_EQ(diff[0], 2);

    int dot = a * b;
    EXPECT_EQ(dot, 11);
}

TEST(TVectorTest, VectorOperationsException) {
    TVector<int> a(2), b(3);
    EXPECT_THROW(a + b, std::invalid_argument);
    EXPECT_THROW(a * b, std::invalid_argument);
}

TEST(TVectorTest, IOOperator) {
    TVector<int> v(3);
    std::stringstream ss("1 2 3");
    ss >> v;
    EXPECT_EQ(v[0], 1);
    EXPECT_EQ(v[1], 2);
    EXPECT_EQ(v[2], 3);

    std::stringstream out;
    out << v;
    EXPECT_EQ(out.str(), "1 2 3");
}

TEST(TMatrixTest, ConstructorAndAccess) {
    TMatrix<int> m(3);
    EXPECT_EQ(m.GetSize(), 3);
    EXPECT_EQ(m[0].GetSize(), 3);
    EXPECT_EQ(m[1].GetSize(), 2);
    EXPECT_EQ(m[2].GetSize(), 1);

    m[0][0] = 5;
    EXPECT_EQ(m[0][0], 5);
}

TEST(TMatrixTest, CopyAndAssign) {
    TMatrix<int> a(2);
    a[0][0] = 1;
    TMatrix<int> b(a);
    EXPECT_TRUE(a == b);
}

TEST(TMatrixTest, AddSub) {
    TMatrix<int> a(2), b(2);
    a[0][0] = 1; a[0][1] = 2;
    b[0][0] = 3; b[0][1] = 4;

    TMatrix<int> sum = a + b;
    EXPECT_EQ(sum[0][0], 4);

    TMatrix<int> diff = b - a;
    EXPECT_EQ(diff[0][1], 2);

    TMatrix<int> c(3);
    EXPECT_THROW(a + c, std::invalid_argument);
}

TEST(TMatrixTest, StartIndexCoverage) {
    TMatrix<int> m(4);
    EXPECT_EQ(m.GetStartIndex(), 0);

    EXPECT_EQ(m[0].GetStartIndex(), 0);
    EXPECT_EQ(m[1].GetStartIndex(), 1);
    EXPECT_EQ(m[2].GetStartIndex(), 2);
    EXPECT_EQ(m[3].GetStartIndex(), 3);
}

TEST(TVectorTest, SelfAssign) {
    TVector<int> a(3);
    a[0] = 7;
    a = a;
    EXPECT_EQ(a[0], 7);
    EXPECT_EQ(a.GetSize(), 3);
}

TEST(TVectorTest, SubtractionException) {
    TVector<int> a(2), b(3);
    EXPECT_THROW(a - b, std::invalid_argument);
}

TEST(TMatrixTest, EqualityAndNotEqual) {
    TMatrix<int> a(2), b(2);
    EXPECT_TRUE(a == b);
    a[0][0] = 5;
    EXPECT_TRUE(a != b);
}

TEST(TMatrixTest, SelfAssign) {
    TMatrix<int> a(2);
    a[0][0] = 7;
    a = a;
    EXPECT_EQ(a[0][0], 7);
}

TEST(TMatrixTest, AssignDifferentSize) {
    TMatrix<int> a(2), b(3);
    b[0][0] = 10;
    a = b;
    EXPECT_EQ(a.GetSize(), 3);
    EXPECT_EQ(a[0][0], 10);
}

TEST(TMatrixTest, ConstructorInvalidSize) {
    EXPECT_THROW(TMatrix<int> m(-1), std::invalid_argument);
    EXPECT_THROW(TMatrix<int> m(MAX_MATRIX_SIZE + 1), std::invalid_argument);
}

TEST(TMatrixTest, ConversionConstructorValid) {
    TVector<TVector<int>> rows(3);
    rows[0] = TVector<int>(3, 0);
    rows[1] = TVector<int>(2, 1);
    rows[2] = TVector<int>(1, 2);

    rows[0][0] = 1; rows[0][1] = 2; rows[0][2] = 3;
    rows[1][1] = 4; rows[1][2] = 5;
    rows[2][2] = 6;

    TMatrix<int> m(rows);

    EXPECT_EQ(m.GetSize(), 3);
    EXPECT_EQ(m[0][2], 3);
    EXPECT_EQ(m[1][1], 4);
    EXPECT_EQ(m[2][2], 6);
}

TEST(TMatrixTest, ConversionConstructorInvalid) {
    TVector<TVector<int>> bad1(3);
    EXPECT_THROW(TMatrix<int> m(bad1), std::invalid_argument);

    TVector<TVector<int>> bad2(2);
    bad2[0] = TVector<int>(2, 0);
    bad2[1] = TVector<int>(2, 1);
    EXPECT_THROW(TMatrix<int> m(bad2), std::invalid_argument);

    TVector<TVector<int>> bad3(2);
    bad3[0] = TVector<int>(2, 0);
    bad3[1] = TVector<int>(1, 0);
    EXPECT_THROW(TMatrix<int> m(bad3), std::invalid_argument);

    TVector<TVector<int>> bad4(2, 1);
    bad4[1] = TVector<int>(2, 0);
    bad4[2] = TVector<int>(1, 1);
    EXPECT_THROW(TMatrix<int> m(bad4), std::invalid_argument);
}

TEST(TMatrixTest, IOOperator) {
    TMatrix<int> m(3);
    std::stringstream in("1 2 3 4 5 6");
    in >> m;

    EXPECT_EQ(m[0][0], 1);
    EXPECT_EQ(m[0][1], 2);
    EXPECT_EQ(m[0][2], 3);
    EXPECT_EQ(m[1][1], 4);
    EXPECT_EQ(m[1][2], 5);
    EXPECT_EQ(m[2][2], 6);

    std::stringstream out;
    out << m;
    EXPECT_EQ(out.str(), "1 2 3\n0 4 5\n0 0 6");
}