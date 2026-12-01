#include "matrix.h"
#include <gtest/gtest.h>

TEST(Matrix, RowsStartAtTheDiagonal) {
    TMatrix<int> m(4);
    const TMatrix<int>& c = m;
    for (int i = 0; i < 4; ++i) {
        EXPECT_EQ(i, c[i].GetStartIndex());
        EXPECT_EQ(4, c[i].GetSize());
        for (int j = i; j < 4; ++j) {
            EXPECT_EQ(0, c[i][j]);
        }
    }
    EXPECT_THROW(m[2][1], std::out_of_range);
    EXPECT_THROW(c[0][4], std::out_of_range);
    EXPECT_THROW(c[4], std::out_of_range);
}

TEST(Matrix, DefaultAndInvalidSizes) {
    TMatrix<int> m;
    EXPECT_EQ(10, m.GetSize());
    EXPECT_EQ(9, m[9].GetStartIndex());
    EXPECT_THROW(TMatrix<int>(-1), std::invalid_argument);
    EXPECT_THROW(TMatrix<int>(MAX_MATRIX_SIZE + 1), std::invalid_argument);
}

TEST(Matrix, EmptyAndSingleElement) {
    TMatrix<int> empty(0);
    EXPECT_THROW(empty[0], std::out_of_range);
    EXPECT_TRUE((empty + empty) == empty);
    TMatrix<double> a(1), b(1);
    a[0][0] = 1.25;
    b[0][0] = 0.5;
    EXPECT_DOUBLE_EQ(1.75, (a + b)[0][0]);
    EXPECT_DOUBLE_EQ(0.75, (a - b)[0][0]);
}

TEST(Matrix, CopyDoesNotShareRows) {
    TMatrix<int> a(3);
    a[1][2] = 12;
    TMatrix<int> b(a);
    EXPECT_EQ(12, b[1][2]);
    b[1][2] = 5;
    EXPECT_EQ(12, a[1][2]);
}

TEST(Matrix, AssignmentChangesSizeAndCopiesRows) {
    TMatrix<int> a(3), b(1);
    a[2][2] = 7;
    EXPECT_EQ(&b, &(b = a));
    b = b;
    EXPECT_EQ(3, b.GetSize());
    EXPECT_EQ(2, b[2].GetStartIndex());
    a[2][2] = 0;
    EXPECT_EQ(7, b[2][2]);
}

TEST(Matrix, EqualityUsesSizeAndEveryStoredEntry) {
    TMatrix<int> a(3), b(3);
    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a != b);
    b[2][2] = 4;
    EXPECT_FALSE(a == b);
    EXPECT_TRUE(a != b);
    EXPECT_FALSE(a == TMatrix<int>(2));
}

TEST(Matrix, AddAndSubtractAllStoredEntries) {
    TMatrix<int> a(3), b(3);
    for (int i = 0; i < 3; ++i) {
        for (int j = i; j < 3; ++j) {
            a[i][j] = 10 * i + j;
            b[i][j] = j + 1;
        }
    }
    auto sum = a + b;
    auto diff = a - b;
    for (int i = 0; i < 3; ++i) {
        for (int j = i; j < 3; ++j) {
            EXPECT_EQ(10 * i + 2 * j + 1, sum[i][j]);
            EXPECT_EQ(10 * i - 1, diff[i][j]);
        }
    }
    EXPECT_EQ(12, a[1][2]);
    EXPECT_EQ(3, b[1][2]);
}

TEST(Matrix, ArithmeticRequiresEqualSizes) {
    TMatrix<int> a(2), b(3);
    EXPECT_THROW(a + b, std::invalid_argument);
    EXPECT_THROW(b - a, std::invalid_argument);
}

TEST(Matrix, ConvertsDenseAndCompactRows) {
    TVector<TVector<int>> rows(3);
    rows[0] = TVector<int>(3);
    rows[1] = TVector<int>(3);
    rows[2] = TVector<int>(3, 2);
    rows[0][2] = 5;
    rows[1][1] = 7;
    rows[2][2] = 9;
    TMatrix<int> m(rows);
    rows[1][1] = 0;
    EXPECT_EQ(5, m[0][2]);
    EXPECT_EQ(7, m[1][1]);
    EXPECT_EQ(9, m[2][2]);
    EXPECT_EQ(1, m[1].GetStartIndex());
}

TEST(Matrix, RejectsInvalidSourceRows) {
    TVector<TVector<int>> rows(2);
    rows[0] = TVector<int>(2);
    rows[1] = TVector<int>(2);
    rows[1][0] = 1;
    EXPECT_THROW((void)TMatrix<int>(rows), std::invalid_argument);
    rows[1] = TVector<int>(1);
    EXPECT_THROW((void)TMatrix<int>(rows), std::invalid_argument);
    rows[1] = TVector<int>(2, 2);
    EXPECT_THROW((void)TMatrix<int>(rows), std::invalid_argument);
    TVector<TVector<int>> missing(2, 1);
    EXPECT_THROW((void)TMatrix<int>(missing), std::invalid_argument);
}
