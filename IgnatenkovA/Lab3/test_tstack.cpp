#include <gtest/gtest.h>
#include "tstack.h"
#include <string>

TEST(TStackTest, EmptyStack) {
    TStack<int> s(3);
    EXPECT_TRUE(s.IsEmpty());
    EXPECT_FALSE(s.IsFull());
    EXPECT_EQ(0, s.GetSize());
}

TEST(TStackTest, WrongCapacity) {
    EXPECT_THROW(TStack<int>(0), std::invalid_argument);
    EXPECT_THROW(TStack<int>(-2), std::invalid_argument);
}

TEST(TStackTest, LastInFirstOut) {
    TStack<int> s(2);
    s.Push(4);
    s.Push(9);
    EXPECT_TRUE(s.IsFull());
    EXPECT_EQ(9, s.Top());
    EXPECT_EQ(2, s.GetSize());
    EXPECT_EQ(9, s.Pop());
    EXPECT_EQ(4, s.Pop());
    EXPECT_TRUE(s.IsEmpty());
}

TEST(TStackTest, EmptyAccess) {
    TStack<int> s(1);
    EXPECT_THROW(s.Top(), std::underflow_error);
    EXPECT_THROW(s.Pop(), std::underflow_error);
    EXPECT_TRUE(s.IsEmpty());
}

TEST(TStackTest, OverflowAndReuse) {
    TStack<int> s(1);
    s.Push(3);
    EXPECT_THROW(s.Push(7), std::overflow_error);
    EXPECT_EQ(3, s.Pop());
    s.Push(8);
    EXPECT_EQ(8, s.Top());
}

TEST(TStackTest, CopyConstructor) {
    TStack<std::string> s(2);
    s.Push("one");
    TStack<std::string> copy(s);
    copy.Pop();
    copy.Push("two");
    EXPECT_EQ("one", s.Top());
    EXPECT_EQ("two", copy.Top());
}

TEST(TStackTest, Assignment) {
    TStack<double> a(2), b(1);
    a.Push(1.5);
    b.Push(3);
    b = a;
    b.Push(2.5);
    b = b;
    EXPECT_TRUE(b.IsFull());
    EXPECT_EQ(2.5, b.Pop());
    EXPECT_EQ(1.5, b.Pop());
    EXPECT_EQ(1.5, a.Top());
}
