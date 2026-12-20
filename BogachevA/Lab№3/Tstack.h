#pragma once
#include <stdexcept>
const int MaxMemSize = 1000;
template <class Telem>
class TStack {
protected:
    Telem* pMem;
    int MemSize;
    int DataCount;
    int Hi;
    int GetNextIndex(int index);
public:
    TStack(int Size = MaxMemSize);
    TStack(const TStack& other);
    TStack& operator=(const TStack& other);
    ~TStack();
    bool IsEmpty() const;
    bool IsFull() const;
    void Push(const Telem& Val);
    Telem Pop();
    Telem GetTop() const;
    int GetSize() const;
    Telem Get(int index) const;
    bool operator==(const TStack& other) const;
    bool operator!=(const TStack& other) const;
};
#include "TStack.hpp"