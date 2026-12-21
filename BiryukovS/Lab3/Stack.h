#pragma once
#include <stdexcept>

const int maxstacksize = 1000000;

template <class valtype>
class Stack {
private:
    int size;
    int top;
    valtype* pmem;
public:
    Stack(int s = 10) : size(s), top(-1), pmem(nullptr) {
        if (s < 0 || s > maxstacksize) {
            throw std::out_of_range("invalid stack size");
        }
        if (size > 0) {
            pmem = new valtype[size]();
        }
    }

    Stack(const Stack& st) : size(st.size), top(st.top), pmem(nullptr) {
        if (size > 0) {
            pmem = new valtype[size]();
            for (int i = 0; i < size; ++i) {
                pmem[i] = st.pmem[i];
            }
        }
    }

    ~Stack() {
        delete[] pmem;
        pmem = nullptr;
        size = 0;
        top = -1;
    }

    int getsize() const {
        return size;
    }

    bool isempty() const {
        return top < 0;
    }

    void clear() {
        top = -1;
    }

    void push(const valtype& val) {
        if (top + 1 >= size) {
            throw std::out_of_range("stack overflow");
        }
        ++top;
        pmem[top] = val;
    }

    valtype pop() {
        if (top < 0) {
            throw std::out_of_range("stack is empty");
        }
        valtype val = pmem[top];
        --top;
        return val;
    }

    valtype& topelem() {
        if (top < 0) {
            throw std::out_of_range("stack is empty");
        }
        return pmem[top];
    }

    const valtype& topelem() const {
        if (top < 0) {
            throw std::out_of_range("stack is empty");
        }
        return pmem[top];
    }

    Stack& operator=(const Stack& st) {
        if (this == &st) {
            return *this;
        }
        valtype* temp = nullptr;
        if (st.size > 0) {
            temp = new valtype[st.size]();
            for (int i = 0; i < st.size; ++i) {
                temp[i] = st.pmem[i];
            }
        }
        delete[] pmem;
        pmem = temp;
        size = st.size;
        top = st.top;
        return *this;
    }
};