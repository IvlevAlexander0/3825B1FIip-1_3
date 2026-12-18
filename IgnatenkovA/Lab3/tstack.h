#pragma once
#include <utility>
#include <stdexcept>

template <class T>
class TStack {
    int capacity;
    int count;
    T* data;

public:
    explicit TStack(int size) : capacity(size), count(0) {
        if (size <= 0)
            throw std::invalid_argument("Размер стека должен быть положительным");
        data = new T[capacity]{};
    }

    ~TStack() {
        delete[] data;
    }

    TStack(const TStack& other) : TStack(other.capacity) {
        for (int i = 0; i < other.count; i++)
            Push(other.data[i]);
    }

    TStack& operator=(const TStack& other) {
        if (this != &other) {
            TStack copy(other);
            std::swap(data, copy.data);
            std::swap(capacity, copy.capacity);
            std::swap(count, copy.count);
        }
        return *this;
    }

    bool IsEmpty() const {
        return count == 0;
    }

    bool IsFull() const {
        return count == capacity;
    }

    int GetSize() const {
        return count;
    }

    void Push(const T& value) {
        if (IsFull())
            throw std::overflow_error("Стек полон");
        data[count] = value;
        count++;
    }

    const T& Top() const {
        if (IsEmpty())
            throw std::underflow_error("Стек пуст");
        return data[count - 1];
    }

    T Pop() {
        T value = Top();
        count--;
        return value;
    }
};
