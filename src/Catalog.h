#pragma once

#include <cstddef>
#include <new>
#include <stdexcept>
#include <type_traits>
#include <utility>

template <typename T>
class Catalog {
    static_assert(std::is_copy_constructible_v<T> ||
                  std::is_move_constructible_v<T>,
                  "Catalog<T>: T має бути копійовним або переміщуваним");

public:
    // ── Вкладені псевдоніми типів для сумісності зі стандартною бібліотекою ──
    using value_type     = T;
    using iterator       = T*;
    using const_iterator = const T*;

    // ── Конструктор за замовчуванням ──
    Catalog() noexcept = default;

    // ── Деструктор (Rule of Five) ──
    ~Catalog() {
        destroyElements();
        ::operator delete(data_);
    }

    // ── Копіювальний конструктор (Rule of Five) ──
    Catalog(const Catalog& other)
        : data_(other.capacity_ > 0
                    ? static_cast<T*>(::operator new(sizeof(T) * other.capacity_))
                    : nullptr),
          size_(0),
          capacity_(other.capacity_)
    {
        try {
            for (std::size_t i = 0; i < other.size_; ++i) {
                new (data_ + i) T(other.data_[i]);
                ++size_;
            }
        } catch (...) {
            destroyElements();
            ::operator delete(data_);
            data_ = nullptr;
            size_ = 0;
            capacity_ = 0;
            throw;
        }
    }

    // ── Оператор присвоєння копіюванням (Rule of Five) ──
    Catalog& operator=(const Catalog& other) {
        if (this == &other) {
            return *this;
        }
        Catalog temp(other);
        swap(*this, temp);
        return *this;
    }

    // ── Переміщувальний конструктор (Rule of Five) ──
    Catalog(Catalog&& other) noexcept
        : data_(other.data_),
          size_(other.size_),
          capacity_(other.capacity_)
    {
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }

    // ── Оператор присвоєння переміщенням (Rule of Five) ──
    Catalog& operator=(Catalog&& other) noexcept {
        if (this != &other) {
            destroyElements();
            ::operator delete(data_);

            data_ = other.data_;
            size_ = other.size_;
            capacity_ = other.capacity_;

            other.data_ = nullptr;
            other.size_ = 0;
            other.capacity_ = 0;
        }
        return *this;
    }

    friend void swap(Catalog& lhs, Catalog& rhs) noexcept {
        using std::swap;
        swap(lhs.data_, rhs.data_);
        swap(lhs.size_, rhs.size_);
        swap(lhs.capacity_, rhs.capacity_);
    }

    // ── Ітератори для діапазонного циклу та стандартних алгоритмів ──
    iterator begin() noexcept { return data_; }
    iterator end() noexcept   { return data_ + size_; }

    const_iterator begin() const noexcept  { return data_; }
    const_iterator end() const noexcept    { return data_ + size_; }
    const_iterator cbegin() const noexcept { return data_; }
    const_iterator cend() const noexcept   { return data_ + size_; }

    // ── Додавання елементів (з подвоєнням місткості починаючи з 4) ──
    void add(const T& item) {
        ensureCapacity();
        new (data_ + size_) T(item);
        ++size_;
    }

    void add(T&& item) {
        ensureCapacity();
        new (data_ + size_) T(std::move(item));
        ++size_;
    }

    // ── Інформаційні методи та доступ за індексом ──
    std::size_t size() const noexcept {
        return size_;
    }

    std::size_t capacity() const noexcept {
        return capacity_;
    }

    bool empty() const noexcept {
        return size_ == 0;
    }

    T& at(std::size_t index) {
        if (index >= size_) {
            throw std::out_of_range("Catalog::at: index out of range");
        }
        return data_[index];
    }

    const T& at(std::size_t index) const {
        if (index >= size_) {
            throw std::out_of_range("Catalog::at: index out of range");
        }
        return data_[index];
    }

private:
    T* data_ = nullptr;
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;

    void destroyElements() noexcept {
        for (std::size_t i = 0; i < size_; ++i) {
            data_[i].~T();
        }
        size_ = 0;
    }

    void ensureCapacity() {
        if (size_ < capacity_) {
            return;
        }
        const std::size_t newCapacity = (capacity_ == 0) ? 4 : capacity_ * 2;
        T* newData = static_cast<T*>(::operator new(sizeof(T) * newCapacity));

        std::size_t constructed = 0;
        try {
            for (; constructed < size_; ++constructed) {
                if constexpr (std::is_nothrow_move_constructible_v<T>) {
                    new (newData + constructed) T(std::move(data_[constructed]));
                } else {
                    new (newData + constructed) T(data_[constructed]);
                }
            }
        } catch (...) {
            for (std::size_t i = 0; i < constructed; ++i) {
                newData[i].~T();
            }
            ::operator delete(newData);
            throw;
        }

        destroyElements();
        ::operator delete(data_);

        data_ = newData;
        size_ = constructed;
        capacity_ = newCapacity;
    }
};