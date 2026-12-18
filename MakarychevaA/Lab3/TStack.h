#pragma once
#include <vector>
#include <stdexcept>

template <typename T>
class TStack {
public:
    TStack() = default;
    explicit TStack(size_t capacity) { data_.reserve(capacity); }

    void Push(const T& value) { data_.push_back(value); }

    void Pop() {
        if (data_.empty()) throw std::underflow_error("Stack is empty");
        data_.pop_back();
    }

    T& Top() {
        if (data_.empty()) throw std::underflow_error("Stack is empty");
        return data_.back();
    }

    const T& Top() const {
        if (data_.empty()) throw std::underflow_error("Stack is empty");
        return data_.back();
    }

    bool IsEmpty() const { return data_.empty(); }
    size_t Size() const { return data_.size(); }
    void Clear() { data_.clear(); }

private:
    std::vector<T> data_;
};
