#include "pch.h"
#include "../../../includes/Lab1/tbitfield.h"
#include <vector>

using std::vector;

void expectEqVec(const TBitField& bf, const vector<int>& test_value) {
	for (size_t i = 0; i < bf.GetLength(); ++i) {
		ASSERT_EQ(bf.GetBit(i), test_value[i]);
	}
}

TEST(BitFieldConstructors, BaseConstructor) {
	TBitField bf(42);
	vector<int> vec(42);

	EXPECT_EQ(bf.GetLength(), 42);
	expectEqVec(bf, vec);

	EXPECT_THROW(TBitField bf(0), std::invalid_argument);
	EXPECT_THROW(TBitField bf(-1), std::invalid_argument);
}

TEST(BitFieldConstructors, CopyConstructor) {
	TBitField bf(42);
	vector<int> checker(42);

	bf.SetBit(32);
	checker[32] = 1;
	TBitField bf_copy(bf);

	EXPECT_EQ(bf_copy.GetLength(), bf.GetLength());
	expectEqVec(bf_copy, checker);
}

TEST(BitFieldBitAccess, GetBit) {
	TBitField bf(42);

	EXPECT_EQ(bf.GetBit(32), 0);
	bf.SetBit(32);
	EXPECT_EQ(bf.GetBit(32), 1);
}

TEST(BitFieldBitAccess, SetBit) {
	TBitField bf(42);
	vector<int> checker(42);

	bf.SetBit(32);
	checker[32] = 1;
	expectEqVec(bf, checker);
}

TEST(BitFieldBitAccess, ClrBit) {
	TBitField bf(42);
	vector<int> checker(42);

	EXPECT_NO_THROW(bf.ClrBit(32));
	expectEqVec(bf, checker);

	bf.SetBit(32);
	bf.ClrBit(32);
	expectEqVec(bf, checker);
}

TEST(BitFieldOperators, Equality) {
	TBitField bf1(42);
	TBitField bf2(42);
	TBitField another_size_bf(12);

	EXPECT_TRUE(bf1 == bf1);
	EXPECT_FALSE(bf1 == another_size_bf);

	bf2.SetBit(32);
	EXPECT_FALSE(bf1 == bf2);
}

TEST(BitFieldOperators, NotEquality) {
	TBitField bf1(42);
	TBitField bf2(42);
	TBitField another_size_bf(12);

	EXPECT_FALSE(bf1 != bf1);
	EXPECT_TRUE(bf1 != another_size_bf);

	bf2.SetBit(32);
	EXPECT_TRUE(bf1 != bf2);
}

TEST(BitFieldOperators, Assignment) {
	TBitField bf1(42);
	TBitField bf2(42);
	TBitField another_size_bf(12);
	vector<int> checker(42);
	vector<int> checker_another_size(12);


	EXPECT_NO_THROW(bf1 = bf1);
	expectEqVec(bf1, checker);

	bf2.SetBit(32);
	bf1 = bf2;
	checker[32] = 1;
	expectEqVec(bf1, checker);

	another_size_bf.SetBit(10);
	checker_another_size[10] = 1;
	bf1 = another_size_bf;
	EXPECT_EQ(bf1.GetLength(), another_size_bf.GetLength());
	expectEqVec(bf1, checker_another_size);
}

TEST(BitFieldOperators, BitwiseOr) {
	TBitField bf1(42);
	TBitField bf2(42);
	TBitField another_size_bf(12);
	vector<int> checker(42);


	EXPECT_NO_THROW(bf1 | bf1);
	expectEqVec(bf1 | bf1, checker);
	EXPECT_THROW(bf1 | another_size_bf, std::invalid_argument);

	bf1.SetBit(23);
	bf1.SetBit(32);
	bf2.SetBit(32);
	checker[23] = 1;
	checker[32] = 1;
	expectEqVec(bf1 | bf2, checker);
}

TEST(BitFieldOperators, BitwiseAnd) {
	TBitField bf1(42);
	TBitField bf2(42);
	TBitField another_size_bf(12);
	vector<int> checker(42);


	EXPECT_NO_THROW(bf1 & bf1);
	expectEqVec(bf1 & bf1, checker);
	EXPECT_THROW(bf1 & another_size_bf, std::invalid_argument);

	bf1.SetBit(23);
	bf1.SetBit(32);
	bf2.SetBit(32);
	checker[32] = 1;
	expectEqVec(bf1 & bf2, checker);
}

TEST(BitFieldOperators, BitwiseNot) {
	TBitField bf(42);
	vector<int> checker(42, 1);

	expectEqVec(~bf, checker);

	for (size_t i = 0; i < 42; ++i) {
		checker[i] = 0;
	}
	expectEqVec(~(~bf), checker);
}