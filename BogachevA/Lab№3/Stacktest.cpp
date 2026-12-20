#include "pch.h"
TEST(TStackTest, EmptyStackAfterCreation) {
    TStack<int> stack;
    EXPECT_TRUE(stack.IsEmpty());
    EXPECT_FALSE(stack.IsFull());
}
TEST(TStackTest, PushOneElement) {
    TStack<int> stack;

    stack.Push(10);

    EXPECT_FALSE(stack.IsEmpty());
    EXPECT_EQ(stack.GetTop(), 10);
}
TEST(TStackTest, PushSeveralElements) {
    TStack<int> stack;
    stack.Push(1);
    stack.Push(2);
    stack.Push(3);
    EXPECT_EQ(stack.GetTop(), 3);
    EXPECT_EQ(stack.GetSize(), 3);
}
TEST(TStackTest, PopReturnsLastElement) {
    TStack<int> stack;
    stack.Push(5);
    stack.Push(10);
    EXPECT_EQ(stack.Pop(), 10);
    EXPECT_EQ(stack.GetTop(), 5);
}
TEST(TStackTest, StackBecomesEmptyAfterPop) {
    TStack<int> stack;
    stack.Push(100);
    stack.Pop();
    EXPECT_TRUE(stack.IsEmpty());
}
TEST(TStackTest, GetElementByIndex) {
    TStack<int> stack;
    stack.Push(10);
    stack.Push(20);
    EXPECT_EQ(stack.Get(0), 10);
    EXPECT_EQ(stack.Get(1), 20);
}
TEST(TStackTest, GetSizeWorks) {
    TStack<int> stack;
    stack.Push(1);
    stack.Push(2);
    EXPECT_EQ(stack.GetSize(), 2);
}
TEST(TStackTest, PopEmptyStackThrows) {
    TStack<int> stack;
    EXPECT_THROW(stack.Pop(), std::underflow_error);
}
TEST(TStackTest, GetTopEmptyStackThrows) {
    TStack<int> stack;
    EXPECT_THROW(stack.GetTop(), std::underflow_error);
}
TEST(TStackTest, PushOverflowThrows) {
    TStack<int> stack(2);
    stack.Push(1);
    stack.Push(2);
    EXPECT_THROW(stack.Push(3), std::overflow_error);
}
TEST(TStackTest, CopyConstructorWorks) {
    TStack<int> stack;
    stack.Push(1);
    stack.Push(2);
    TStack<int> copy(stack);
    EXPECT_EQ(copy.GetSize(), 2);
    EXPECT_EQ(copy.GetTop(), 2);
}
TEST(TStackTest, AssignmentOperatorWorks) {
    TStack<int> first;
    TStack<int> second;
    first.Push(5);
    second = first;
    EXPECT_EQ(second.GetTop(), 5);
}
TEST(TPostfixTest, UnknownSymbolThrows) {
    TPostfix formula("2@3");
    EXPECT_THROW(formula.ToPostfix(), FormulaException);
}