#pragma once

#include <cstddef>

// Пошук першого елемента в контейнері, що задовольняє предикат.
// Повертає вказівник на знайдений елемент або nullptr, якщо такого немає.
template <typename Container, typename Predicate>
auto findFirstIf(Container& container, Predicate pred) -> decltype(&(*container.begin())) {
    for (auto& item : container) {
        if (pred(item)) {
            return &item;
        }
    }
    return nullptr;
}

// Підрахунок кількості елементів у контейнері, що задовольняють предикат.
template <typename Container, typename Predicate>
std::size_t countIf(const Container& container, Predicate pred) {
    std::size_t count = 0;
    for (const auto& item : container) {
        if (pred(item)) {
            ++count;
        }
    }
    return count;
}