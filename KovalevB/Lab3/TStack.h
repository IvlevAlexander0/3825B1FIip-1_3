#pragma once
#include <utility>
#include <stdexcept>
#include <vector>

template <typename T>
class TStack {
    private: 
    std::vector<T> data_;

    public:
    explicit TStack(size_t capacity = 16) {
        if (capacity <= 0) {
            throw std::invalid_argument("Stack size must be positive");
        }
        data_.reserve(size_t(capacity));
    }

    void Push(const T& value) {
        data_.push_back(value);
    }

    void Push(T&& value) {
        data_.push_back(std::move(value));
    }

    T Pop() {
        if (IsEmpty()) {
            throw std::out_of_range("Can't extract element: stack is empty");
        }
        T value = std::move(data_.back());
        data_.pop_back();
        return value;
    }

    T& Top() {
        if (IsEmpty()) {
            throw std::out_of_range("Stack is empty");
        }
        return data_.back();
    }

    const T& Top() const {
        if (IsEmpty()) {
            throw std::out_of_range("Stack is empty");
        }
        return data_.back();
    }

    bool IsEmpty() const noexcept {
        return data_.empty();
    }

    size_t Size() const noexcept {
        return data_.size();
    }

    size_t Capacity() const noexcept {
        return data_.capacity();
    }

    void Clear() noexcept {
        data_.clear();
    }
};