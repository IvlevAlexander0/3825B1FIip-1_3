#include "pch.h"
#include "../lab2/utmatrix.h"
#include <vector>

using std::vector;

template <typename T>
void expectEqSTDVec(const TVector<T>& vec, const vector<int>& test_value) {
	for (size_t i = 0; i < vec.GetSize(); ++i) {
		ASSERT_EQ(vec[i], test_value[i]);
	}
}

TEST(TVectorConstructor, BaseConstructor) {
	TVector<int> vec1;
	TVector<int> vec2(42, 32);
	vector<int> checker1(10);
	vector<int> checker2(42);

	EXPECT_EQ(vec1.GetSize(), 10);
	EXPECT_EQ(vec1.GetStartIndex(), 0);
	expectEqSTDVec(vec1, checker1);

	EXPECT_EQ(vec2.GetSize(), 42);
	EXPECT_EQ(vec2.GetStartIndex(), 32);
	expectEqSTDVec(vec2, checker2);

	EXPECT_THROW(TVector<int> vec3(-1, 0), std::length_error);
	EXPECT_THROW(TVector<int> vec3(MAX_VECTOR_SIZE + 1, 0), std::length_error);
	EXPECT_THROW(TVector<int> vec3(42, -1), std::out_of_range);
	EXPECT_THROW(TVector<int> vec3(42, MAX_VECTOR_SIZE - 42 + 1), std::out_of_range);
}

TEST(TVectorConstructor, CopyConstructor) {
	TVector<int> vec1(42, 32);
	vector<int> cheker(42);
	vec1[32] = 42;
	cheker[32] = 42;
	TVector<int> vec_copy(vec1);

	EXPECT_EQ(vec_copy.GetSize(), vec1.GetSize());
	EXPECT_EQ(vec_copy.GetStartIndex(), vec1.GetStartIndex());
	expectEqSTDVec(vec_copy, cheker);
}

TEST(TVectorOperators, ElementAccess) {
	TVector<int> vec(42, 32);
	vector<int> cheker(42);
	vec[32] = 42;
	cheker[32] = 42;

	expectEqSTDVec(vec, cheker);
}

TEST(TVectorOperators, Equality) {
	TVector<int> vec1(42, 32);
	TVector<int> vec2(42, 32);
	TVector<int> vec_another_size(43, 32);
	TVector<int> vec_another_startindex(42, 31);

	EXPECT_TRUE(vec1 == vec1);
	EXPECT_FALSE(vec1 == vec_another_size);
	EXPECT_FALSE(vec1 == vec_another_startindex);
	EXPECT_TRUE(vec1 == vec2);

	vec1[32] = 23;
	EXPECT_FALSE(vec1 == vec2);
}

TEST(TVectorOperators, NotEquality) {
	TVector<int> vec1(42, 32);
	TVector<int> vec2(42, 32);
	TVector<int> vec_another_size(43, 32);
	TVector<int> vec_another_startindex(42, 31);

	EXPECT_FALSE(vec1 != vec1);
	EXPECT_TRUE(vec1 != vec_another_size);
	EXPECT_TRUE(vec1 != vec_another_startindex);
	EXPECT_FALSE(vec1 != vec2);

	vec1[32] = 23;
	EXPECT_TRUE(vec1 != vec2);
}

TEST(TVectorOperators, Assignment) {
	TVector<int> vec1(42, 32);
	TVector<int> vec2(42, 32);
	TVector<int> vec_another_parameters(50, 20);
	vector<int> cheker(42);
	vector<int> cheker_another_size(50);
	
	EXPECT_NO_THROW(vec1 = vec1);
	expectEqSTDVec(vec1, cheker);

	vec2[32] = 23;
	cheker[32] = 23;
	expectEqSTDVec(vec1 = vec2, cheker);

	vec_another_parameters[23] = 23;
	cheker_another_size[23] = 23;
	vec1 = vec_another_parameters;
	EXPECT_EQ(vec1.GetSize(), vec_another_parameters.GetSize());
	EXPECT_EQ(vec1.GetStartIndex(), vec_another_parameters.GetStartIndex());
	expectEqSTDVec(vec1, cheker_another_size);
}

TEST(TVectorScalarOperators, Addition) {
	TVector<int> vec(42, 32);
	vector<int> cheker(42, 5);

	expectEqSTDVec(vec + 5, cheker);
}

TEST(TVectorScalarOperators, Subtraction) {
	TVector<int> vec(42, 32);
	vector<int> cheker(42, -5);

	expectEqSTDVec(vec - 5, cheker);
}

TEST(TVectorScalarOperators, Multiply) {
	TVector<int> vec(42, 32);
	vector<int> cheker(42);

	expectEqSTDVec(vec * 5, cheker);

	for (size_t i = 0; i < cheker.size(); ++i) {
		cheker[i] = 5;
	}

	vec[32] = 7;
	cheker[32] = 40;

	expectEqSTDVec((vec + 1) * 5, cheker);
}

TEST(TVectorVectorOperators, Addition) {
	TVector<int> vec1(42, 32);
	TVector<int> vec2(42, 32);
	TVector<int> vec_another_size(43, 32);
	TVector<int> vec_another_startindex(42, 31);
	vector<int> cheker(42);

	EXPECT_NO_THROW(vec1 + vec1);
	EXPECT_THROW(vec1 + vec_another_size, std::invalid_argument);
	EXPECT_THROW(vec1 + vec_another_startindex, std::invalid_argument);

	expectEqSTDVec(vec1 + vec1, cheker);

	vec1[23] = 3;
	vec2[23] = 4;
	vec2[32] = 5;
	cheker[23] = 3 + 4;
	cheker[32] = 0 + 5;

	expectEqSTDVec(vec1 + vec2, cheker);
}

TEST(TVectorVectorOperators, Subtraction) {
	TVector<int> vec1(42, 32);
	TVector<int> vec2(42, 32);
	TVector<int> vec_another_size(43, 32);
	TVector<int> vec_another_startindex(42, 31);
	vector<int> cheker(42);

	EXPECT_NO_THROW(vec1 - vec1);
	EXPECT_THROW(vec1 - vec_another_size, std::invalid_argument);
	EXPECT_THROW(vec1 - vec_another_startindex, std::invalid_argument);

	expectEqSTDVec(vec1 - vec1, cheker);

	vec1[23] = 3;
	vec2[23] = 4;
	vec2[32] = 5;
	cheker[23] = 3 - 4;
	cheker[32] = 0 - 5;

	expectEqSTDVec(vec1 - vec2, cheker);
}

TEST(TVectorVectorOperators, DotProduct) {
	TVector<int> vec1(42, 32);
	TVector<int> vec2(42, 32);
	TVector<int> vec_another_size(43, 32);
	TVector<int> vec_another_startindex(42, 31);

	EXPECT_NO_THROW(vec1 * vec1);
	EXPECT_THROW(vec1 * vec_another_size, std::invalid_argument);
	EXPECT_THROW(vec1 * vec_another_startindex, std::invalid_argument);

	EXPECT_EQ(vec1 * vec1, 0);

	vec1[23] = 3;
	vec2[23] = 4;
	vec2[32] = 5;

	EXPECT_EQ(vec1 * vec2, 3 * 4 + 5 * 0);
}