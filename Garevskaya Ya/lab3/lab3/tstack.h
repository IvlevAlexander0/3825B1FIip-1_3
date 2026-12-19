#pragma once

#include <stdexcept>
#include <new>
#include <utility>

const int MAX_STACK_SIZE = 100000000;

template <class ValType>
class TStack {
protected:
    int Size;
    int Capacity;
    ValType* pData;

public:
    TStack(int maxSize = 100);
    TStack(const TStack& st);
    ~TStack();
    TStack& operator=(const TStack& st);

    bool IsEmpty() const { return Size == 0; }
    bool IsFull() const { return Size == Capacity; }
    int GetSize() const { return Size; }
    int GetCapacity() const { return Capacity; }

    void Clear() { Size = 0; }
    void Push(const ValType& val);
    ValType Pop();
    ValType& Top();
    const ValType& Top() const;

    bool operator==(const TStack& st) const;
    bool operator!=(const TStack& st) const;
};

template <class ValType>
TStack<ValType>::TStack(int maxSize) {
    if (maxSize < 0 || maxSize > MAX_STACK_SIZE) {
        throw std::invalid_argument("Invalid stack size");
    }
    Size = 0;
    Capacity = maxSize;
    pData = new (std::nothrow) ValType[Capacity];
    if (Capacity > 0 && pData == nullptr) {
        throw std::bad_alloc();
    }
}

template <class ValType>
TStack<ValType>::TStack(const TStack& st) {
    Size = st.Size;
    Capacity = st.Capacity;
    pData = new (std::nothrow) ValType[Capacity];
    if (Capacity > 0 && pData == nullptr) {
        throw std::bad_alloc();
    }
    for (int i = 0; i < Size; ++i) {
        pData[i] = st.pData[i];
    }
}

template <class ValType>
TStack<ValType>::~TStack() {
    delete[] pData;
}

template <class ValType>
TStack<ValType>& TStack<ValType>::operator=(const TStack& st) {
    if (this == &st) return *this;

    ValType* newPtr = pData;
    if (Capacity != st.Capacity) {
        newPtr = new (std::nothrow) ValType[st.Capacity];
        if (st.Capacity > 0 && newPtr == nullptr) {
            throw std::bad_alloc();
        }
    }

    for (int i = 0; i < st.Size; ++i) {
        newPtr[i] = st.pData[i];
    }

    if (Capacity != st.Capacity) {
        delete[] pData;
        pData = newPtr;
        Capacity = st.Capacity;
    }
    Size = st.Size;
    return *this;
}

template <class ValType>
void TStack<ValType>::Push(const ValType& val) {
    if (IsFull()) {
        throw std::overflow_error("Stack overflow");
    }
    pData[Size++] = val;
}

template <class ValType>
ValType TStack<ValType>::Pop() {
    if (IsEmpty()) {
        throw std::out_of_range("Stack is empty");
    }
    return pData[--Size];
}

template <class ValType>
ValType& TStack<ValType>::Top() {
    if (IsEmpty()) {
        throw std::out_of_range("Stack is empty");
    }
    return pData[Size - 1];
}

template <class ValType>
const ValType& TStack<ValType>::Top() const {
    if (IsEmpty()) {
        throw std::out_of_range("Stack is empty");
    }
    return pData[Size - 1];
}

template <class ValType>
bool TStack<ValType>::operator==(const TStack& st) const {
    if (Size != st.Size || Capacity != st.Capacity) return false;
    for (int i = 0; i < Size; ++i) {
        if (pData[i] != st.pData[i]) return false;
    }
    return true;
}

template <class ValType>
bool TStack<ValType>::operator!=(const TStack& st) const {
    return !(*this == st);
}