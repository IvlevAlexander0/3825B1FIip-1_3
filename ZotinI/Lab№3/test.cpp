#include "pch.h"

#include <stdexcept>
#include <cstdlib>
#include <cmath>
#include <ctime>
#include <stack>
#include "Post.h"
#include "Stack.h"

TEST(TestStack, SetStack) {
	EXPECT_NO_THROW(TStack<int> a(10));
	EXPECT_ANY_THROW(TStack<double> b(0));
	EXPECT_ANY_THROW(TStack<char> c(-5));
}

TEST(TestStack, StackOperation) {
	srand(time(nullptr));

	TStack<int> a(10);
	std::stack<int> b;
	int v = 0;
	for (size_t i = 0; i < 10; ++i) {
		v = rand() % 900 + 100;
		a.push(v);
		b.push(v);
		EXPECT_EQ(a.top(), v);
	}

	EXPECT_TRUE(a.full());
	EXPECT_NO_THROW(a.push(10));
	a.pop();
	EXPECT_EQ(a.top(), b.top());
}

TEST(TestStack, Resize) {
	TStack<int> st(2);
	for (int i = 0; i < 100; ++i) {
		st.push(i);
	}
	EXPECT_EQ(100, st.size());
	for (int i = 99; i >= 0; --i) {
		EXPECT_EQ(i, st.top());
		st.pop();
	}
	EXPECT_TRUE(st.empty());
}

TEST(TestStack, StackCopy) {
	TStack<double> a(5);
	a.push(10);
	a.push(20);
	EXPECT_FALSE(a.empty());
	TStack<double> b(a);
	b.pop();
	b.push(99);

	EXPECT_EQ(20, a.top());
	EXPECT_EQ(99, b.top());

	TStack<double> c(5);
	c = a;
	c.push(14);
	EXPECT_EQ(20, a.top());
	EXPECT_EQ(14, c.top());

	TStack<double> d(7);
	EXPECT_NO_THROW(d = a);
}

TEST(TestStack, Edgecases) {
	TStack<int> st(3);
	EXPECT_ANY_THROW(st.pop());
	EXPECT_ANY_THROW(st.top());

	st.push(42);
	st = st;
	EXPECT_EQ(42, st.top());
	EXPECT_EQ(1, st.size());
}

TEST(TestTPostfix, TPostfix) {
	TPostfix p("1 + 2 * (3 - 2) - 4");
	EXPECT_EQ("1 + 2 * (3 - 2) - 4", p.getInfix());
	EXPECT_EQ("1 2 3 2 - * + 4 -", p.getPostfix());
	EXPECT_EQ(-1.0, p.calculate({}, {}));

	TPostfix ex("2.5 * 4 + 1.5");
	EXPECT_EQ(11.5, ex.calculate({}, {}));
}

TEST(TestTPostfix, random_variable) {
	srand(time(nullptr));
	TPostfix p("ln(x) + y * 2");

	for (int i = 0; i < 10; ++i) {
		double x = (rand() % 100 + 1) / 10.0;
		double y = (rand() % 200 - 100) / 10.0;
		EXPECT_NEAR(std::log(x) + y * 2.0, p.calculate({ "x", "y" }, { x, y }), 1e-9);
	}
}

TEST(TestTPostfix, with_unary) {
	TPostfix p("-5 + (-3) * 2");
	EXPECT_EQ("5 ~ 3 ~ 2 * +", p.getPostfix());
	EXPECT_EQ(-11.0, p.calculate({}, {}));
}

TEST(TestTPostfix, with_variable) {
	TPostfix p("(x + y) * 2 - x");
	EXPECT_EQ(7.0, p.calculate({ "x", "y" }, { 3.0, 2.0 }));
}

TEST(TestTPostfix, with_logarithm) {
	TPostfix p("2 * ln(x) + 1");
	EXPECT_EQ("2 x ln * 1 +", p.getPostfix());
	EXPECT_NEAR(3.0, p.calculate({ "x" }, { std::exp(1.0) }), 1e-9);
	TPostfix f("ln(ln(x))");
	double val = std::exp(std::exp(2.0));
	EXPECT_NEAR(2.0, f.calculate({ "x" }, { val }), 1e-9);
}

TEST(TestTPostfix, with_multispace) {
	TPostfix p("   (  var1  +   alpha2 )   *   2.0  ");
	EXPECT_EQ("var1 alpha2 + 2.0 *", p.getPostfix());
	EXPECT_EQ(14.0, p.calculate({ "var1", "alpha2" }, { 3.5, 3.5 }));
}

TEST(TestTPostfix, edgecases) {
	TPostfix num("42.5");
	EXPECT_EQ(42.5, num.calculate({}, {}));

	TPostfix single("x");
	EXPECT_EQ(-7.2, single.calculate({ "x" }, { -7.2 }));

	TPostfix p("x * x - 2 * x + 1");
	EXPECT_EQ(0.0, p.calculate({ "x" }, { 1.0 }));
	EXPECT_EQ(9.0, p.calculate({ "x" }, { -2.0 }));

	TPostfix unary("-(2 + 3) * (-ln(x))");
	EXPECT_NEAR(5.0, unary.calculate({ "x" }, { std::exp(1.0) }), 1e-9);
}

TEST(TestTPostfix, Errors) {
	EXPECT_ANY_THROW(TPostfix("(1 + 2"));
	EXPECT_ANY_THROW(TPostfix("1 + 2)"));
	EXPECT_ANY_THROW(TPostfix("((1 + 2) * 3"));
	EXPECT_ANY_THROW(TPostfix("()"));
	EXPECT_ANY_THROW(TPostfix(""));

	EXPECT_ANY_THROW(TPostfix("1 + * 2"));
	EXPECT_ANY_THROW(TPostfix("1 +"));
	EXPECT_ANY_THROW(TPostfix("* 2 + 1"));
	EXPECT_ANY_THROW(TPostfix("2x + 1"));
	EXPECT_ANY_THROW(TPostfix("(1 + 2)(3)"));
	EXPECT_ANY_THROW(TPostfix("1.2.3 + 4"));
	EXPECT_ANY_THROW(TPostfix("1 + $"));

	TPostfix p("10 / (5 - 5)");
	EXPECT_ANY_THROW(p.calculate({}, {}));

	EXPECT_ANY_THROW(TPostfix("ln x"));
	EXPECT_ANY_THROW(TPostfix("ln + 1"));
	TPostfix ex("ln(x - 5)");
	EXPECT_ANY_THROW(ex.calculate({ "x" }, { 5.0 }));
	EXPECT_ANY_THROW(ex.calculate({ "x" }, { 2.0 }));
}