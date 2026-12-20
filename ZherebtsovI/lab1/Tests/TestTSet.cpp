#include "pch.h"
#include <vector>
#include "../../../includes/Lab1/tset.h"

using std::vector;

void expectEqVec(const TSet& set, const vector<int>& test_value) {
	for (size_t i = 0; i < set.GetMaxPower(); ++i) {
		ASSERT_EQ(set.IsMember(i), test_value[i]);
	}
}

TEST(SetConstructors, BaseConstructor) {
	TSet set(42);
	vector<int> vec(42);

	EXPECT_EQ(set.GetMaxPower(), 42);
	expectEqVec(set, vec);

	EXPECT_THROW(TSet set(0), std::invalid_argument);
	EXPECT_THROW(TSet set(-1), std::invalid_argument);
}

TEST(SetConstructors, CopyConstructor) {
	TSet set(42);
	vector<int> checker(42);

	set.InsElem(32);
	checker[32] = 1;
	TSet set_copy(set);

	EXPECT_EQ(set_copy.GetMaxPower(), set.GetMaxPower());
	expectEqVec(set_copy, checker);
}

TEST(SetConstructors, BitFieldConstructor) {
	size_t len = 42;
	TBitField bf(len);
	bf.SetBit(32);
	TSet set(bf);

	EXPECT_EQ(set.GetMaxPower(), bf.GetLength());

	for (size_t i = 0; i < len; ++i) {
		ASSERT_EQ(set.IsMember(i), bf.GetBit(i));
	}
}

TEST(SetElemAccess, IsMember) {
	TSet set(42);

	EXPECT_EQ(set.IsMember(32), 0);
	set.InsElem(32);
	EXPECT_EQ(set.IsMember(32), 1);
}

TEST(SetElemAccess, InsElem) {
	TSet set(42);
	vector<int> checker(42);

	set.InsElem(32);
	checker[32] = 1;
	expectEqVec(set, checker);
}

TEST(SetElemAccess, DelElem) {
	TSet set(42);
	vector<int> checker(42);

	EXPECT_NO_THROW(set.DelElem(32));
	expectEqVec(set, checker);

	set.InsElem(32);
	set.DelElem(32);
	expectEqVec(set, checker);
}

TEST(SetOperators, CastToBitfield) {
	TSet set(42);
	TBitField bf(42);

	set.InsElem(32);
	bf.SetBit(32);

	EXPECT_EQ(static_cast<TBitField>(set), bf);
}

TEST(SetOperators, Equality) {
	TSet set1(42);
	TSet set2(42);
	TSet another_size_set(12);

	EXPECT_TRUE(set1 == set1);
	EXPECT_FALSE(set1 == another_size_set);

	set2.InsElem(32);
	EXPECT_FALSE(set1 == set2);
}

TEST(SetOperators, NotEquality) {
	TSet set1(42);
	TSet set2(42);
	TSet another_size_set(12);

	EXPECT_FALSE(set1 != set1);
	EXPECT_TRUE(set1 != another_size_set);

	set2.InsElem(32);
	EXPECT_TRUE(set1 != set2);
}

TEST(SetOperators, Assignment) {
	TSet set1(42);
	TSet set2(42);
	TSet another_size_set(12);
	vector<int> checker(42);
	vector<int> checker_another_size(12);


	EXPECT_NO_THROW(set1 = set1);
	expectEqVec(set1, checker);

	set2.InsElem(32);
	set1 = set2;
	checker[32] = 1;
	expectEqVec(set1, checker);

	another_size_set.InsElem(10);
	checker_another_size[10] = 1;
	set1 = another_size_set;
	EXPECT_EQ(set1.GetMaxPower(), another_size_set.GetMaxPower());
	expectEqVec(set1, checker_another_size);
}

TEST(SetOperators, AdditionElem) {
	TSet set(42);
	vector<int> checker(42);

	checker[32] = 1;
	expectEqVec(set + 32, checker);
}

TEST(SetOperators, SubtractionElem) {
	TSet set(42);
	vector<int> checker(42);

	EXPECT_NO_THROW(set - 32);
	expectEqVec(set - 32, checker);

	set.InsElem(32);
	expectEqVec(set - 32, checker);
}

TEST(SetOperators, Union) {
	TSet set1(42);
	TSet set2(42);
	TSet another_size_set(12);
	vector<int> checker(42);


	EXPECT_NO_THROW(set1 + set1);
	expectEqVec(set1 + set1, checker);
	EXPECT_THROW(set1 + another_size_set, std::invalid_argument);

	set1.InsElem(23);
	set1.InsElem(32);
	set2.InsElem(32);
	checker[23] = 1;
	checker[32] = 1;
	expectEqVec(set1 + set2, checker);
}

TEST(SetOperators, Intersection) {
	TSet set1(42);
	TSet set2(42);
	TSet another_size_set(12);
	vector<int> checker(42);


	EXPECT_NO_THROW(set1 * set1);
	expectEqVec(set1 * set1, checker);
	EXPECT_THROW(set1 * another_size_set, std::invalid_argument);

	set1.InsElem(23);
	set1.InsElem(32);
	set2.InsElem(32);
	checker[32] = 1;
	expectEqVec(set1 * set2, checker);
}

TEST(SetOperators, Complement) {
	TSet set(42);
	vector<int> checker(42, 1);

	expectEqVec(~set, checker);

	for (size_t i = 0; i < 42; ++i) {
		checker[i] = 0;
	}
	expectEqVec(~(~set), checker);
}