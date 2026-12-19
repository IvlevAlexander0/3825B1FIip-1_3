#pragma once
#include <stdexcept>

template <class T>
class TStack {
private:
    T* pMem;
    int top;
    int capacity;

    void resize() {
        capacity *= 2;
        T* newMem = new T[capacity];
        for (int i = 0; i <= top; ++i) {
            newMem[i] = pMem[i];
        }
        delete[] pMem;
        pMem = newMem;
    }

public:
    TStack(int size = 10) : top(-1), capacity(size) {
        if (size <= 0) capacity = 10;
        pMem = new T[capacity];
    }

    TStack(const TStack& other) : top(other.top), capacity(other.capacity) {
        pMem = new T[capacity];
        for (int i = 0; i <= top; ++i) {
            pMem[i] = other.pMem[i];
        }
    }

    TStack& operator=(const TStack& other) {
        if (this == &other) return *this;
        delete[] pMem;
        top = other.top;
        capacity = other.capacity;
        pMem = new T[capacity];
        for (int i = 0; i <= top; ++i) {
            pMem[i] = other.pMem[i];
        }
        return *this;
    }

    ~TStack() {
        delete[] pMem;
    }

    void Push(const T& val) {
        if (top + 1 >= capacity) {
            resize();
        }
        pMem[++top] = val;
    }

    T Pop() {
        if (IsEmpty()) {
            throw std::underflow_error("Stack is empty");
        }
        return pMem[top--];
    }

    const T& Top() const {
        if (IsEmpty()) {
            throw std::underflow_error("Stack is empty");
        }
        return pMem[top];
    }

    bool IsEmpty() const {
        return top == -1;
    }

    int GetSize() const {
        return top + 1;
    }

    void Clear() {
        top = -1;
    }
};