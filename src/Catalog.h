#pragma once

#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

template <typename T>
class Catalog {
public:
    Catalog() = default;

    void add(const T& item) {
        items_.push_back(item);
    }

    void add(T&& item) {
        items_.push_back(std::move(item));
    }

    std::size_t size() const noexcept {
        return items_.size();
    }

    bool empty() const noexcept {
        return items_.empty();
    }

    T& at(std::size_t index) {
        if (index >= items_.size()) {
            throw std::out_of_range("Catalog::at: index out of range");
        }
        return items_[index];
    }

    const T& at(std::size_t index) const {
        if (index >= items_.size()) {
            throw std::out_of_range("Catalog::at: index out of range");
        }
        return items_[index];
    }

private:
    std::vector<T> items_;
};