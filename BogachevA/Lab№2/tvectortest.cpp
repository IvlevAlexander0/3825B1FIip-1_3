#include "pch.h"
TEST(TVectorTest, ConstructorDefault) {
    TVector<int> v;
    EXPECT_EQ(v.GetSize(), 10);
    EXPECT_EQ(v.GetStartIndex(), 0);
}
TEST(TVectorTest, ConstructorWithStartIndex) {
    TVector<int> v(10, 5);
    EXPECT_EQ(v.GetSize(), 10);
    EXPECT_EQ(v.GetStartIndex(), 5);
}
TEST(TVectorTest, ConstructorZeroSize) {
    TVector<int> v(0);
    EXPECT_EQ(v.GetSize(), 0);
    EXPECT_EQ(v.GetStartIndex(), 0);
}
TEST(TVectorTest, ConstructorInvalidSize) {
    EXPECT_THROW({
        TVector<int> v(-1);
        }, std::out_of_range);
}
TEST(TVectorTest, ConstructorInvalidStartIndex) {
    EXPECT_THROW({
        TVector<int> v(5, 6);
        }, std::invalid_argument);
}
TEST(TVectorTest, ElementAccess) {
    TVector<int> v(5);
    for (int i = 0; i < 5; i++) {
        v[i] = i * 10;
    }
    for (int i = 0; i < 5; i++) {
        EXPECT_EQ(v[i], i * 10);
    }
}
TEST(TVectorTest, ElementAccessWithStartIndex) {
    TVector<int> v(10, 5);
    for (int i = 5; i < 10; i++) {
        v[i] = i;
    }
    for (int i = 5; i < 10; i++) {
        EXPECT_EQ(v[i], i);
    }
}
TEST(TVectorTest, AccessOutOfRange) {
    TVector<int> v(5);
    EXPECT_THROW(v[-1], std::out_of_range);
    EXPECT_THROW(v[5], std::out_of_range);
}
TEST(TVectorTest, CopyConstructor) {
    TVector<int> v(5);
    for (int i = 0; i < 5; i++) {
        v[i] = i + 1;
    }
    TVector<int> copy(v);
    EXPECT_TRUE(copy == v);
}
TEST(TVectorTest, AssignmentOperator) {
    TVector<int> v(5);
    for (int i = 0; i < 5; i++) {
        v[i] = i + 10;
    }
    TVector<int> copy;
    copy = v;
    EXPECT_TRUE(copy == v);
}
TEST(TVectorTest, SelfAssignment) {
    TVector<int> v(5);
    v[0] = 100;
    v = v;
    EXPECT_EQ(v[0], 100);
}
TEST(TVectorTest, Equality) {
    TVector<int> a(5);
    TVector<int> b(5);
    EXPECT_TRUE(a == b);
    b[2] = 10;
    EXPECT_FALSE(a == b);
}
TEST(TVectorTest, Inequality) {
    TVector<int> a(5);
    TVector<int> b(5);
    b[1] = 5;
    EXPECT_TRUE(a != b);
}
TEST(TVectorTest, ScalarAddition) {
    TVector<int> v(5);
    for (int i = 0; i < 5; i++) {
        v[i] = i;
    }
    TVector<int> result = v + 10;
    for (int i = 0; i < 5; i++) {
        EXPECT_EQ(result[i], i + 10);
    }
}
TEST(TVectorTest, ScalarSubtraction) {
    TVector<int> v(5);
    for (int i = 0; i < 5; i++) {
        v[i] = i + 10;
    }
    TVector<int> result = v - 5;
    for (int i = 0; i < 5; i++) {
        EXPECT_EQ(result[i], i + 5);
    }
}
TEST(TVectorTest, ScalarMultiplication) {
    TVector<int> v(5);
    for (int i = 0; i < 5; i++) {
        v[i] = i;
    }
    TVector<int> result = v * 3;
    for (int i = 0; i < 5; i++) {
        EXPECT_EQ(result[i], i * 3);
    }
}
TEST(TVectorTest, VectorAddition) {
    TVector<int> a(5);
    TVector<int> b(5);
    for (int i = 0; i < 5; i++) {
        a[i] = i;
        b[i] = i;
    }
    TVector<int> result = a + b;
    for (int i = 0; i < 5; i++) {
        EXPECT_EQ(result[i], i * 2);
    }
}
TEST(TVectorTest, VectorSubtraction) {
    TVector<int> a(5);
    TVector<int> b(5);
    for (int i = 0; i < 5; i++) {
        a[i] = i + 5;
        b[i] = i;
    }
    TVector<int> result = a - b;
    for (int i = 0; i < 5; i++) {
        EXPECT_EQ(result[i], 5);
    }
}
TEST(TVectorTest, ScalarProduct) {
    TVector<int> a(5);
    TVector<int> b(5);
    for (int i = 0; i < 5; i++) {
        a[i] = i;
        b[i] = i;
    }
    int result = a * b;
    EXPECT_EQ(result, 30);
}
TEST(TVectorTest, DifferentSizesOperations) {
    TVector<int> a(5);
    TVector<int> b(10);
    EXPECT_THROW(a + b, std::invalid_argument);
    EXPECT_THROW(a - b, std::invalid_argument);
    EXPECT_THROW(a * b, std::invalid_argument);
}
TEST(TVectorTest, DifferentStartIndexOperations) {
    TVector<int> a(10, 2);
    TVector<int> b(10, 3);
    EXPECT_THROW(a + b, std::invalid_argument);
    EXPECT_THROW(a - b, std::invalid_argument);
    EXPECT_THROW(a * b, std::invalid_argument);
}
TEST(TVectorTest, RandomValues) {
    srand(time(NULL));
    const int size = 100;
    TVector<int> a(size);
    TVector<int> b(size);
    for (int i = 0; i < size; i++) {
        a[i] = rand() % 1000;
        b[i] = rand() % 1000;
    }
    TVector<int> sum = a + b;
    for (int i = 0; i < size; i++) {
        EXPECT_EQ(sum[i], a[i] + b[i]);
    }
}
TEST(TVectorTest, RandomScalarOperations) {
    srand(time(NULL));
    const int size = 50;
    int value = rand() % 100;
    TVector<int> v(size);
    for (int i = 0; i < size; i++) {
        v[i] = rand() % 1000;
    }
    TVector<int> result = v * value;
    for (int i = 0; i < size; i++) {
        EXPECT_EQ(result[i], v[i] * value);
    }
}