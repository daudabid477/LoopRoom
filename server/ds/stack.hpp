#pragma once

#include <stdexcept>
#include <vector>

template <typename T>
class Stack {
private:
    std::vector<T> items_;

public:
    bool empty() const {
        return items_.empty();
    }

    int size() const {
        return (int)items_.size();
    }

    void push(const T& val) {
        items_.push_back(val);
    }

    void pop() {
        if (empty()) {
            throw std::out_of_range("Stack::pop on empty stack");
        }
        items_.pop_back();
    }

    T top() const {
        if (empty()) {
            throw std::out_of_range("Stack::top on empty stack");
        }
        return items_.back();
    }

    void clear() {
        items_.clear();
    }
};
