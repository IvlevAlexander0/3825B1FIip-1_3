#include "pch.h"
#include "../lab2/utmatrix.h"
#include <vector>

using std::vector;

template <typename T>
void expectEqSTDVec(const TMatrix<T>& mt, vector<vector<T>> vec) {
	for (size_t i = 0; i < mt.GetSize(); ++i) {
		for (size_t j = 0; j < mt[i].GetSize(); ++j) {
			ASSERT_EQ(mt[i][j], vec[i][j]);
		}
	}
}

TEST(TMatrixConstructor, BaseConstructor) {
	EXPECT_THROW(TMatrix<int> mt(MAX_MATRIX_SIZE + 1), std::length_error);
	
	TMatrix<int> mt1;
	TMatrix<int> mt2(42);
	vector<vector<int>> checker1(10, vector<int>(10));
	vector<vector<int>> checker2(42, vector<int>(42));

	EXPECT_EQ(mt1.GetSize(), 10);
	EXPECT_EQ(mt2.GetSize(), 42);

	expectEqSTDVec(mt1, checker1);
	expectEqSTDVec(mt2, checker2);
}

TEST(TMatrixConstructor, CopyConstructor) {
	TMatrix<int> mt(42);
	vector<vector<int>> checker(42, vector<int>(42));
	mt[32][5] = 42;
	checker[32][5] = 42;
	
	TMatrix<int> mt_copy(mt);

	EXPECT_EQ(mt_copy.GetSize(), mt.GetSize());
	expectEqSTDVec(mt_copy, checker);
}

TEST(TMatrixConstructor, TVectorConstructor) {
	TVector<TVector<int>> vec(42);
	vector<vector<int>> checker(42, vector<int>(42));
	vec[32][5] = 23;
	checker[32][5] = 23;

	TMatrix<int> mt(vec);

	EXPECT_EQ(mt.GetSize(), vec.GetSize());
	expectEqSTDVec(mt, checker);
}

TEST(TMatrixOperators, Equality) {
	TMatrix<int> mt1(42);
	TMatrix<int> mt2(42);
	TMatrix<int> mt_another_size(23);

	EXPECT_TRUE(mt1 == mt1);
	EXPECT_FALSE(mt1 == mt_another_size);
	EXPECT_TRUE(mt1 == mt2);

	mt1[32][5] = 23;
	EXPECT_FALSE(mt1 == mt2);
}

TEST(TMatrixOperators, NotEquality) {
	TMatrix<int> mt1(42);
	TMatrix<int> mt2(42);
	TMatrix<int> mt_another_size(23);

	EXPECT_FALSE(mt1 != mt1);
	EXPECT_TRUE(mt1 != mt_another_size);
	EXPECT_FALSE(mt1 != mt2);

	mt1[32][5] = 23;
	EXPECT_TRUE(mt1 != mt2);
}

TEST(TMatrixOperators, Assignment) {
	TMatrix<int> mt1(42);
	TMatrix<int> mt2(42);
	TMatrix<int> mt_another_size(23);
	vector<vector<int>> checker(42, vector<int>(42));
	vector<vector<int>> checker_another_size(23, vector<int>(23));


	EXPECT_NO_THROW(mt1 = mt1);
	expectEqSTDVec(mt1, checker);

	mt2[32][5] = 23;
	checker[32][5] = 23;
	expectEqSTDVec(mt1 = mt2, checker);

	mt_another_size[0][5] = 23;
	checker_another_size[0][5] = 23;
	mt1 = mt_another_size;
	EXPECT_EQ(mt1.GetSize(), mt_another_size.GetSize());
	expectEqSTDVec(mt1, checker_another_size);
}

TEST(TMatrixOperators, Addition) {
	TMatrix<int> mt1(42);
	TMatrix<int> mt2(42);
	TMatrix<int> mt_another_size(23);
	vector<vector<int>> checker(42, vector<int>(42));

	EXPECT_NO_THROW(mt1 + mt1);
	EXPECT_THROW(mt1 + mt_another_size, std::invalid_argument);
	expectEqSTDVec(mt1 + mt1, checker);

	mt1[23][5] = 3;
	mt2[23][5] = 4;
	mt2[32][7] = 5;
	checker[23][5] = 3 + 4;
	checker[32][7] = 0 + 5;

	expectEqSTDVec(mt1 + mt2, checker);
}

TEST(TMatrixOperators, Subtraction) {
	TMatrix<int> mt1(42);
	TMatrix<int> mt2(42);
	TMatrix<int> mt_another_size(23);
	vector<vector<int>> checker(42, vector<int>(42));

	EXPECT_NO_THROW(mt1 - mt1);
	EXPECT_THROW(mt1 - mt_another_size, std::invalid_argument);
	expectEqSTDVec(mt1 - mt1, checker);

	mt1[23][5] = 3;
	mt2[23][5] = 4;
	mt2[32][7] = 5;
	checker[23][5] = 3 - 4;
	checker[32][7] = 0 - 5;

	expectEqSTDVec(mt1 - mt2, checker);
}