#include "TStack.h"
template <class Telem>
int TStack<Telem>::GetNextIndex(int index) {
    return index + 1;
}
template <class Telem>
TStack<Telem>::TStack(int Size) {
    if (Size <= 0) { throw std::invalid_argument("Invalid stack size"); }
    MemSize = Size;
    DataCount = 0;
    Hi = -1;
    pMem = new Telem[MemSize];
}
template <class Telem>
TStack<Telem>::TStack(const TStack& other) {
    MemSize = other.MemSize;
    DataCount = other.DataCount;
    Hi = other.Hi;
    pMem = new Telem[MemSize];
    for (int i = 0; i < DataCount; i++) {
        pMem[i] = other.pMem[i];
    }
}
template <class Telem>
TStack<Telem>& TStack<Telem>::operator=(const TStack& other) {
    if (this != &other) {
        delete[] pMem;
        MemSize = other.MemSize;
        DataCount = other.DataCount;
        Hi = other.Hi;
        pMem = new Telem[MemSize];
        for (int i = 0; i < DataCount; i++) {
            pMem[i] = other.pMem[i];
        }
    }
    return *this;
}
template <class Telem>
TStack<Telem>::~TStack() {
    delete[] pMem;
}
template <class Telem>
bool TStack<Telem>::IsEmpty() const {
    return DataCount == 0;
}
template <class Telem>
bool TStack<Telem>::IsFull() const {
    return DataCount == MemSize;
}
template <class Telem>
void TStack<Telem>::Push(const Telem& Val) {
    if (IsFull()) { throw std::overflow_error("Stack is full"); }
    Hi = GetNextIndex(Hi);
    pMem[Hi] = Val;
    DataCount++;
}
template <class Telem>
Telem TStack<Telem>::Pop() {
    if (IsEmpty()) { throw std::underflow_error("Stack is empty"); }
    Telem result = pMem[Hi];
    Hi--;
    DataCount--;
    return result;
}
template <class Telem>
Telem TStack<Telem>::GetTop() const {
    if (IsEmpty()) { throw std::underflow_error("Stack is empty"); }
    return pMem[Hi];
}
template <class Telem>
int TStack<Telem>::GetSize() const {
    return DataCount;
}
template <class Telem>
Telem TStack<Telem>::Get(int index) const {
    if (index < 0 || index >= DataCount) { throw std::out_of_range("Wrong index"); }
    return pMem[index];
}
template <class Telem>
bool TStack<Telem>::operator==(const TStack& other) const {
    if (DataCount != other.DataCount) { return false; }

    for (int i = 0; i < DataCount; i++) {
        if (pMem[i] != other.pMem[i]) { return false; }
    }
    return true;
}
template <class Telem>
bool TStack<Telem>::operator!=(const TStack& other) const {
    return !(*this == other);
}