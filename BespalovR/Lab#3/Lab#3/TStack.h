#pragma once
#include <stdexcept>
#include <vector>

//Шаблонная реализация стека на векторе с всеми необходимыми методами и обработкой исключений
template <class T>
class TStack {
    std::vector<T> data;
public:
    explicit TStack(size_t capacity = 16) { data.reserve(capacity); }
    void Clear() noexcept { data.clear(); }
    bool IsEmpty() const noexcept { return data.empty(); }
    size_t Size() const noexcept { return data.size(); }
    void Push(const T& value) { data.push_back(value); }
    T Pop() {
        if (IsEmpty()) {
            throw std::runtime_error("Stack is empty");
        }
        T value = data.back();
        data.pop_back();
        return value;
    }
    const T& Top() const {
        if (IsEmpty()) {
            throw std::runtime_error("Stack is empty");
        }
        return data.back();
    }
};