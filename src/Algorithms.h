#pragma once

#include <cstddef>
#include <iostream>
#include <type_traits>
#include <utility>
#include "Catalog.h"

// 1. Пошук першого елемента в контейнері, що задовольняє предикат.
// Повертає вказівник на знайдений елемент або nullptr, якщо такого немає.
template <typename Container, typename Predicate>
auto findIf(Container& container, Predicate pred) -> decltype(&(*container.begin())) {
    for (auto& item : container) {
        if (pred(item)) {
            return &item;
        }
    }
    return nullptr;
}

// Зворотна сумісність із попереднім ім'ям з Кроку 1
template <typename Container, typename Predicate>
auto findFirstIf(Container& container, Predicate pred) -> decltype(&(*container.begin())) {
    return findIf(container, std::move(pred));
}

// 2. Підрахунок кількості елементів у контейнері, що задовольняють предикат.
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

// 3. Виведення всіх елементів контейнера в потік.
template <typename Container>
void printAll(const Container& container, std::ostream& os = std::cout, const char* sep = "\n") {
    bool first = true;
    for (const auto& item : container) {
        if (!first) {
            os << sep;
        }
        os << item;
        first = false;
    }
    os << '\n';
}

// 4. Перетворення елементів контейнера в новий Catalog<ResultType>.
template <typename Container, typename Transform>
auto transformTo(const Container& container, Transform func) {
    using InputElem  = decltype(*container.begin());
    using ResultElem = std::decay_t<decltype(func(std::declval<InputElem>()))>;

    Catalog<ResultElem> result;
    for (const auto& item : container) {
        result.add(func(item));
    }
    return result;
}

// 5. Згортка (reduce) контейнера до одного значення з початковим акумулятором init.
template <typename Container, typename T, typename BinaryOp>
T reduce(const Container& container, T init, BinaryOp op) {
    T acc = std::move(init);
    for (const auto& item : container) {
        acc = op(std::move(acc), item);
    }
    return acc;
}