#include "pch.h"
#include "../Sem3/Postfix.h"
#include <stack>
#include <ctime>
#include <stdexcept>
#include <iostream>

namespace {
	template<typename T>
	void pop_test(TStack<T>& st1, std::stack<T>& st2, size_t n) {
		srand(time(nullptr));
		for (size_t i = 0; i < n; ++i) {
			T a = static_cast<T>(rand() % 10000) / static_cast<T>(10) - static_cast<T>(500);
			st1.Push(a);
			st2.push(a);
		}
		EXPECT_EQ(st1.GetElemCount(), st2.size());
		for (size_t i = 0; i < n; ++i) {
			EXPECT_EQ(st1.Top(), st2.top());
			st1.Pop();
			st2.pop();
		}
	}
	void func_test(TPostfix& str) {
		str.Parse();
		auto lexems = str.GetLexems();
		EXPECT_EQ(lexems[0].type, LexemType::Func);
		EXPECT_EQ(lexems[0].val, "cos");
	}
	void reverse_polish(TPostfix& str) {
		str.Parse();
		str.RevPolish();
	}
}
TEST(StackTest, EmptyTest) {
	TStack<int> st;
	EXPECT_TRUE(st.Empty());
	EXPECT_EQ(st.GetElemCount(), 0u);
	EXPECT_THROW(st.Top(), std::out_of_range);
	EXPECT_THROW(st.Pop(), std::out_of_range);
}
TEST(StackTest, PushTestInt) {
	std::stack<int> st;
	TStack<int> st_m;
	st.push(12345);
	st_m.Push(12345);
	EXPECT_EQ(st.top(), st_m.Top());
}
TEST(StackTest, PushTestDouble) {
	std::stack<double> st;
	TStack<double> st_m;
	st.push(-100.123);
	st_m.Push(-100.123);
	EXPECT_EQ(st.top(), st_m.Top());
}
TEST(StackTest, PushTestChar) {
	std::stack<char> st;
	TStack<char> st_m;
	st.push('(');
	st_m.Push('(');
	EXPECT_EQ(st.top(), st_m.Top());
}
TEST(StackTest, PopTestInt) {
	std::stack<int> st;
	TStack<int> st_m;
	pop_test(st_m, st, 20);
}
TEST(StackTest, PopTestDouble) {
	std::stack<double> st;
	TStack<double> st_m;
	pop_test(st_m, st, 14);
}
TEST(StackTest, PopTestChar) {
	std::stack<char> st;
	TStack<char> st_m;
	pop_test(st_m, st, 38);
}
TEST(StackTest, ResizeTest) {
	TStack<int> st;
	size_t InitSize = st.GetSize();
	for (size_t i = 0; i < 40; ++i) {
		st.Push(i);
	}
	st.Push(201);
	size_t ResizeSize = st.GetSize();
	EXPECT_TRUE(ResizeSize > InitSize);
	for (size_t i = 0; i < 20; ++i) {
		st.Pop();
	}
	size_t AfterPopSize = st.GetSize();
	EXPECT_FALSE(AfterPopSize < InitSize);
	EXPECT_EQ(ResizeSize, AfterPopSize);
}


TEST(PostfixTestParse, TestConst) {
	TPostfix str("12");
	str.Parse();
	auto lexems = str.GetLexems();
	EXPECT_EQ(lexems[0].type, LexemType::Const);
	EXPECT_EQ(lexems[0].val, "12");
	EXPECT_EQ(lexems[0].num, 12);
}
TEST(PostfixTestParse, TestDoubleConst) {
	TPostfix str("20.12.14");
	EXPECT_THROW(str.Parse(), std::invalid_argument);
}
TEST(PostfixTestParse, TestDoubleConst2) {
	TPostfix str(".29");
	EXPECT_THROW(str.Parse(), std::invalid_argument);
}
TEST(PostfixTestParse, TestDoubleConst3) {
	TPostfix str("923.");
	EXPECT_THROW(str.Parse(), std::invalid_argument);
}
TEST(PostfixTestParse, TestDot) {
	TPostfix str(".");
	EXPECT_THROW(str.Parse(), std::invalid_argument);
}
TEST(PostfixTestParse, TestNegativeConst) {
	TPostfix str("-20.0");
	str.Parse();
	auto lexems = str.GetLexems();
	EXPECT_EQ(lexems[0].type, LexemType::Op);
	EXPECT_EQ(lexems[0].val, "~");
	EXPECT_EQ(lexems[1].type, LexemType::Const);
	EXPECT_EQ(lexems[1].val, "20.0");
	EXPECT_EQ(lexems[1].num, 20.0);
}
TEST(PostfixTestParse, TestVariable) {
	TPostfix str("a");
	str.Parse();
	auto lexems = str.GetLexems();
	EXPECT_EQ(lexems[0].type, LexemType::Var);
	EXPECT_EQ(lexems[0].val, "a");
}
TEST(PostfixTestParse, TestVariable2) {
	TPostfix str(" RandomVAr");
	str.Parse();
	auto lexems = str.GetLexems();
	EXPECT_EQ(lexems[0].type, LexemType::Var);
	EXPECT_EQ(lexems[0].val, "RandomVAr");
}
TEST(PostfixTestParse, TestVariableDot) {
	TPostfix str(".ASK");
	EXPECT_THROW(str.Parse(), std::invalid_argument);
}
TEST(PostfixTestParse, TestVariableDot2) {
	TPostfix str("Delete.");
	EXPECT_THROW(str.Parse(), std::invalid_argument);
}
TEST(PostfixTestParse, ConstFrontVarTest) {
	TPostfix str("2x");
	EXPECT_THROW(str.Parse(), std::invalid_argument);
}
TEST(PostfixTestParse, ConstAfterVarTest) {
	TPostfix str("x2");
	EXPECT_THROW(str.Parse(), std::invalid_argument);
}
TEST(PostfixTestParse, TestPlus) {
	TPostfix str("A+b");
	str.Parse();
	auto lexems = str.GetLexems();
	EXPECT_EQ(lexems[0].type, LexemType::Var);
	EXPECT_EQ(lexems[0].val, "A");
	EXPECT_EQ(lexems[1].type, LexemType::Op);
	EXPECT_EQ(lexems[1].val, "+");
	EXPECT_EQ(lexems[2].type, LexemType::Var);
	EXPECT_EQ(lexems[2].val, "b");
}
TEST(PostfixTestParse, TestMinus) {
	TPostfix str("A-b");
	str.Parse();
	auto lexems = str.GetLexems();
	EXPECT_EQ(lexems[0].type, LexemType::Var);
	EXPECT_EQ(lexems[0].val, "A");
	EXPECT_EQ(lexems[1].type, LexemType::Op);
	EXPECT_EQ(lexems[1].val, "-");
	EXPECT_EQ(lexems[2].type, LexemType::Var);
	EXPECT_EQ(lexems[2].val, "b");
}
TEST(PostfixTestParse, TestMult) {
	TPostfix str("A*b");
	str.Parse();
	auto lexems = str.GetLexems();
	EXPECT_EQ(lexems[0].type, LexemType::Var);
	EXPECT_EQ(lexems[0].val, "A");
	EXPECT_EQ(lexems[1].type, LexemType::Op);
	EXPECT_EQ(lexems[1].val, "*");
	EXPECT_EQ(lexems[2].type, LexemType::Var);
	EXPECT_EQ(lexems[2].val, "b");
}
TEST(PostfixTestParse, TestDiv) {
	TPostfix str("A/  b");
	str.Parse();
	auto lexems = str.GetLexems();
	EXPECT_EQ(lexems[0].type, LexemType::Var);
	EXPECT_EQ(lexems[0].val, "A");
	EXPECT_EQ(lexems[1].type, LexemType::Op);
	EXPECT_EQ(lexems[1].val, "/");
	EXPECT_EQ(lexems[2].type, LexemType::Var);
	EXPECT_EQ(lexems[2].val, "b");
}
TEST(PostfixTestParse, TestTwiceOp) {
	TPostfix str("A+*b");
	EXPECT_THROW(str.Parse(), std::invalid_argument);
}
TEST(PostfixTestParse, TestFunc) {
	TPostfix str1("cos(0)");
	TPostfix str2("cOs(0)");
	TPostfix str3("COS(0)");
	func_test(str1);
	func_test(str2);
	func_test(str3);
}
TEST(PostfixTestParse, TestSpecCh) {
	TPostfix str("(1)");
	str.Parse();
	auto lexems = str.GetLexems();
	EXPECT_EQ(lexems[0].type, LexemType::SpecCh);
	EXPECT_EQ(lexems[0].val, "(");
	EXPECT_EQ(lexems[1].type, LexemType::Const);
	EXPECT_EQ(lexems[2].type, LexemType::SpecCh);
	EXPECT_EQ(lexems[2].val, ")");
}
TEST(PostfixTestParse, TestUnknowCh) {
	TPostfix str("Q@S");
	EXPECT_THROW(str.Parse(), std::invalid_argument);
}
TEST(PostfixTestParse, NOPTest) {
	TPostfix str("x(y)");
	EXPECT_THROW(str.Parse(), std::invalid_argument);
}

TEST(PostfixTestRevPolish, BasicTest) {
	TPostfix str("11.2 + A * var");
	reverse_polish(str);
	EXPECT_EQ(str.GetPostfix(), "11.2 A var * +");
}
TEST(PostfixTestRevPolish, UnaryMinusTest) {
	TPostfix str("x*(-10)");
	reverse_polish(str);
	EXPECT_EQ(str.GetPostfix(), "x 10 ~ *");
}
TEST(PostfixTestRevPolish, UnaryMinusTest2) {
	TPostfix str("x*-10");
	reverse_polish(str);
	EXPECT_EQ(str.GetPostfix(), "x 10 ~ *");
}
TEST(PostfixTestRevPolish, OpenParTest) {
	TPostfix str("a*(b-(c/2)");
	EXPECT_THROW(reverse_polish(str), std::invalid_argument);
}
TEST(PostfixTestRevPolish, CloseParTest) {
	TPostfix str("ABC + d*(10-2.4))");
	EXPECT_THROW(reverse_polish(str), std::invalid_argument);
}
TEST(PostfixTestRevPolish, FuncTest) {
	TPostfix str("cos(x)");
	reverse_polish(str);
	EXPECT_EQ(str.GetPostfix(), "x cos");
}
TEST(PostfixTestRevPolish, TestTwiceOp) {
	TPostfix str("A+*b");
	EXPECT_THROW(reverse_polish(str), std::invalid_argument);
}
TEST(PostfixTestRevPolish, EmptyTest) {
	TPostfix str("");
	EXPECT_THROW(reverse_polish(str), std::invalid_argument);
}

TEST(PostfixTestCalculate, ConstTest) {
	TPostfix str("(12 + 2.5 *4)/2");
	reverse_polish(str);
	EXPECT_EQ(str.Calculate(), 11);
}
TEST(PostfixTestCalculate, UnaryTest) {
	TPostfix str("-5.2*10--52");
	reverse_polish(str);
	EXPECT_EQ(str.Calculate(), 0);
}
TEST(PostfixTestCalculate, FuncTest) {
	TPostfix str("cos(0)");
	reverse_polish(str);
	EXPECT_EQ(str.Calculate(), 1);
}
TEST(PostfixTestCalculate, ZeroDivisionTest) {
	TPostfix str("12.12/0");
	reverse_polish(str);
	EXPECT_THROW(str.Calculate(), std::invalid_argument);
}