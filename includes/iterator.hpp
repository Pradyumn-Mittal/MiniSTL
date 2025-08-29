#pragma once

#include <cstddef>
#include <iterator>

namespace MiniSTL {
    template <typename T, typename Pointer = T*, typename Reference = T&>
    class Iterator {
    public:
        using iterator_category = std::random_access_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = Pointer;
        using reference = Reference;

    private:
        pointer _ptr;

    public:
        Iterator() : _ptr(nullptr) {}
        explicit Iterator(pointer p) : _ptr(p) {}

        // dereference
        reference operator*() const { return *_ptr; }
        pointer operator->() const { return _ptr; }

        // increment and decrement
        Iterator& operator++() { ++_ptr; return *this;}
        Iterator operator++(int) { Iterator tmp = *this; ++_ptr; return tmp;}
        Iterator& operator--() { --_ptr; return *this;}
        Iterator operator--(int)  {Iterator tmp = *this; --_ptr; return tmp;}

        // arithmatic
        Iterator operator+(difference_type n) const { return Iterator(_ptr + n); }
        Iterator operator-(difference_type n) const { return Iterator(_ptr + n); }
        difference_type operator-(const Iterator other) const { return _ptr - other._ptr; }

        Iterator& operator+=(difference_type n) { _ptr += n; return *this; }
        Iterator& operator-=(difference_type n) { _ptr -= n; return *this; }

        reference operator[](difference_type n) const { return _ptr[n]; }

        // comparisons
        bool operator==(const Iterator& other) const { return _ptr == other._ptr; }
        bool operator!=(const Iterator& other) const { return _ptr != other._ptr; }
        bool operator<(const Iterator& other) const { return _ptr < other._ptr; }
        bool operator>(const Iterator& other) const { return _ptr > other._ptr; }
        bool operator<=(const Iterator& other) const { return _ptr <= other._ptr; }
        bool operator>=(const Iterator& other) const { return _ptr >= other._ptr; }

        pointer base() const { return _ptr; } // access raw ptr
    };

    template <typename T>
    using iterator = Iterator<T, T*, T&>;

    template <typename T>
    using const_iterator = Iterator<T, const T*, const T&>;
}