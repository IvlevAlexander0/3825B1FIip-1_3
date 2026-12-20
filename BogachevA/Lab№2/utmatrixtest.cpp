#include "pch.h"
TEST(TMatrixTest, ConstructorDefault) {
    TMatrix<int> mt;

    EXPECT_EQ(mt.GetSize(), 10);
}
TEST(TMatrixTest, ConstructorWithSize) {
    TMatrix<int> mt(5);

    EXPECT_EQ(mt.GetSize(), 5);
}
TEST(TMatrixTest, ConstructorZeroSize) {
    TMatrix<int> mt(0);

    EXPECT_EQ(mt.GetSize(), 0);
}
TEST(TMatrixTest, ConstructorInvalidSize) {
    EXPECT_THROW({
        TMatrix<int> mt(-1);
        }, std::out_of_range);
}
TEST(TMatrixTest, ElementAccess) {
    TMatrix<int> mt(5);
    for (int i = 0; i < 5; i++) {
        for (int j = i; j < 5; j++) {
            mt[i][j] = i + j;
        }
    }
    for (int i = 0; i < 5; i++) {
        for (int j = i; j < 5; j++) {
            EXPECT_EQ(mt[i][j], i + j);
        }
    }
}
TEST(TMatrixTest, CopyConstructor) {
    TMatrix<int> mt(5);
    for (int i = 0; i < 5; i++) {
        for (int j = i; j < 5; j++) {
            mt[i][j] = i * j;
        }
    }
    TMatrix<int> copy(mt);
    EXPECT_TRUE(copy == mt);
}
TEST(TMatrixTest, AssignmentOperator) {
    TMatrix<int> mt(5);
    mt[2][4] = 100;
    TMatrix<int> copy;
    copy = mt;
    EXPECT_TRUE(copy == mt);
    EXPECT_EQ(copy[2][4], 100);
}
TEST(TMatrixTest, SelfAssignment) {
    TMatrix<int> mt(5);
    mt[1][3] = 50;
    mt = mt;
    EXPECT_EQ(mt[1][3], 50);
}
TEST(TMatrixTest, Equality) {
    TMatrix<int> a(5);
    TMatrix<int> b(5);
    EXPECT_TRUE(a == b);
    b[3][4] = 10;
    EXPECT_FALSE(a == b);
}
TEST(TMatrixTest, Inequality) {
    TMatrix<int> a(5);
    TMatrix<int> b(5);
    b[2][4] = 5;
    EXPECT_TRUE(a != b);
}
TEST(TMatrixTest, Addition) {
    TMatrix<int> a(5);
    TMatrix<int> b(5);
    for (int i = 0; i < 5; i++) {
        for (int j = i; j < 5; j++) {
            a[i][j] = i;
            b[i][j] = j;
        }
    }
    TMatrix<int> result = a + b;
    for (int i = 0; i < 5; i++) {
        for (int j = i; j < 5; j++) {
            EXPECT_EQ(result[i][j], i + j);
        }
    }
}
TEST(TMatrixTest, Subtraction) {
    TMatrix<int> a(5);
    TMatrix<int> b(5);
    for (int i = 0; i < 5; i++) {
        for (int j = i; j < 5; j++) {
            a[i][j] = 10;
            b[i][j] = 3;
        }
    }
    TMatrix<int> result = a - b;
    for (int i = 0; i < 5; i++) {
        for (int j = i; j < 5; j++) {
            EXPECT_EQ(result[i][j], 7);
        }
    }
}
TEST(TMatrixTest, DifferentSizesAddition) {
    TMatrix<int> a(5);
    TMatrix<int> b(10);
    EXPECT_THROW(a + b, std::invalid_argument);
}
TEST(TMatrixTest, DifferentSizesSubtraction) {
    TMatrix<int> a(5);
    TMatrix<int> b(10);
    EXPECT_THROW(a - b, std::invalid_argument);
}
TEST(TMatrixTest, RandomValues) {
    srand(time(NULL));
    const int size = 20;
    TMatrix<int> a(size);
    TMatrix<int> b(size);
    for (int i = 0; i < size; i++) {
        for (int j = i; j < size; j++) {
            a[i][j] = rand() % 1000;
            b[i][j] = rand() % 1000;
        }
    }
    TMatrix<int> result = a + b;
    for (int i = 0; i < size; i++) {
        for (int j = i; j < size; j++) {
            EXPECT_EQ(result[i][j], a[i][j] + b[i][j]);
        }
    }
}
TEST(TMatrixTest, RandomSubtraction) {
    srand(time(NULL));
    const int size = 20;
    TMatrix<int> a(size);
    TMatrix<int> b(size);

    for (int i = 0; i < size; i++) {
        for (int j = i; j < size; j++) {
            a[i][j] = rand() % 1000;
            b[i][j] = rand() % 1000;
        }
    }
    TMatrix<int> result = a - b;
    for (int i = 0; i < size; i++) {
        for (int j = i; j < size; j++) {
            EXPECT_EQ(result[i][j], a[i][j] - b[i][j]);
        }
    }
}
TEST(TMatrixTest, InputOutputStructure) {
    TMatrix<int> mt(3);
    mt[0][0] = 1;
    mt[0][1] = 2;
    mt[0][2] = 3;
    mt[1][1] = 4;
    mt[1][2] = 5;
    mt[2][2] = 6;
    EXPECT_EQ(mt[0][0], 1);
    EXPECT_EQ(mt[1][1], 4);
    EXPECT_EQ(mt[2][2], 6);
}