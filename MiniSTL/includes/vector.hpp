#pragma once
#include <initializer_list>
#include <algorithm>
#include "iterator.hpp"
#include <memory>
#include <stdexcept>
#include <cstddef>

namespace MiniSTL{
  template <typename T, typename Alloc = std::allocator<T>>
  class vector {
  public:
    using iterator = Iterator<T>;
    using const_iterator = const_iterator<T>;
    using reverse_iterator = std::reverse_iterator<iterator>;
    using const_reverse_iterator = std::reverse_iterator<const_iterator>;

  private:
    T* _data;
    std::size_t _sz;
    std::size_t _cap;
    Alloc _alloc;
  
  public:
    vector() : _data (nullptr), _sz (0), _cap (0) {}

    explicit vector(const std::size_t n, const T& val = T())
      : _data (_alloc.allocate(n)), _sz (n), _cap (n) {
      for (std::size_t i = 0; i < n; ++i) {
        std::allocator_traits<Alloc>::construct(_alloc, _data + i, val);
      }
    }
  
    vector(std::initializer_list<T> l)
      : _data (nullptr), _sz (l.size()), _cap (l.size()) {
      _data = _alloc.allocate(_cap);
      auto it = l.begin();
      for (std::size_t i = 0; i < _sz; ++i, ++it) {
        std::allocator_traits<Alloc>::construct(_alloc, _data + i, *it);
      }
    }

    ~vector() {
      for (std::size_t i = 0; i < _sz; ++i) {
        std::allocator_traits<Alloc>::destroy(_alloc, _data + i);
      }
      if (_data) _alloc.deallocate(_data, _cap);
    }

    vector (const vector& other)
      : _data (nullptr), _sz (other._sz), _cap (other._cap) {
      _data = _alloc.allocate(_cap);
      auto it = other.begin();
      for (std::size_t i = 0; i < _sz; ++i, ++it) {
        std::allocator_traits<Alloc>::construct(_alloc, _data + i, *it);
      }
    }
  
    vector& operator=(const vector& other){
      if (this != &other){
        vector tmp(other);
        swap(tmp);
      }
      return *this;
    }

    vector(vector&& other) noexcept
      : _data(other._data), _sz(other._sz), _cap(other._cap) {
        other._data = nullptr;
        other._sz = 0;
        other._cap = 0;
    }
  
    vector& operator=(vector&& other) noexcept {
      if (this != &other) {
        for (std::size_t i = 0; i < _sz; ++i) {
          std::allocator_traits<Alloc>::destroy(_alloc, _data + i);
        }
        if (_data) _alloc.deallocate(_data, _cap);

        _data = other._data;
        _sz = other._sz;
        _cap = other._cap;

        other._data = nullptr;
        other._sz = 0;
        other._cap = 0;
      }
      return *this;
    }

    //assessors
    [[nodiscard]] std::size_t size() const { return _sz; }
    [[nodiscard]] std::size_t capacity() const { return _cap; }

    T* data() noexcept { return _data; }
    const T* data() const noexcept { return _data; }

    T& front() {
      if (_sz == 0) throw std::out_of_range("Vector is empty");
      return _data[0];
    }
    T& back() {
      if (_sz == 0) throw std::out_of_range("Vector is empty");
      return _data[_sz - 1];
    }

    const T& front() const { return _data[0]; }
    const T& back() const { return _data[_sz - 1]; }

    iterator begin() { return iterator(_data); }
    iterator end() { return iterator(_data + _sz); }

    reverse_iterator rbegin() { return reverse_iterator(end()); }
    reverse_iterator rend() { return reverse_iterator(begin()); }

    const_iterator begin() const{ return const_iterator(_data); }
    const_iterator end() const{ return const_iterator(_data + _sz); }

    const_reverse_iterator rbegin() const {
      return const_reverse_iterator(end());
    }
    const_reverse_iterator rend() const{
      return const_reverse_iterator(begin());
    }

    T& operator[](size_t i) { return _data[i]; }
    const T& operator[](size_t i) const { return _data[i]; }

    [[nodiscard]] bool empty() const {return _sz == 0;}

    void clear() {
      for (std::size_t i = 0; i < _sz; ++i) {
        std::allocator_traits<Alloc>::destroy(_alloc, _data + i);
      }
      _sz = 0;
    }

    void pushBack(const T& val) {
      if (_sz == _cap) {
        const std::size_t new_cap = (_cap == 0) ? 1 : _cap * 2;
        T* new_data = _alloc.allocate(new_cap);
        std::size_t i = 0;

        try {
          for (; i < _sz; ++i) {
            std::allocator_traits<Alloc>::construct(_alloc, new_data + i, _data[i]);
          }
          std::allocator_traits<Alloc>::construct(_alloc, new_data + _sz, val); // new element
        } catch (...) {
          // Rollback
          // ReSharper disable once CppDFAConstantConditions
          // ReSharper disable once CppDFAUnreachableCode
          for (std::size_t j = 0; j < i; ++j)
            // ReSharper disable once CppDFAUnreachableCode
            std::allocator_traits<Alloc>::destroy(_alloc, new_data + j);
          _alloc.deallocate(new_data, new_cap);
          throw;
        }

        // Destroy old data only after success
        for (std::size_t j = 0; j < _sz; ++j)
          std::allocator_traits<Alloc>::destroy(_alloc, _data + j);
        if (_data) _alloc.deallocate(_data, _cap);

        _data = new_data;
        _cap = new_cap;
      } else {
        std::allocator_traits<Alloc>::construct(_alloc, _data + _sz, val);
      }
      ++_sz;
    }


    void popBack() {
      if (_sz == 0) throw std::out_of_range("Vector is empty");
      std::allocator_traits<Alloc>::destroy(_alloc, _data + --_sz);
    }
    
    void reserve(const std::size_t new_cap) {
      if (new_cap > _cap) {
        T* new_data = _alloc.allocate(new_cap);
        auto it = _data;
        for (std::size_t i = 0; i < _sz; ++i, ++it) {
          std::allocator_traits<Alloc>::construct(_alloc, new_data + i, *it);
        }

        for (std::size_t i = 0; i < _sz; ++i) {
          std::allocator_traits<Alloc>::destroy(_alloc, _data + i);
        }
        if (_data) _alloc.deallocate(_data, _cap);

        _data = new_data;
        _cap = new_cap;
      }
    }

    void resize(const std::size_t new_size, const T& val = T()) {
      if (new_size > _cap) reserve(new_size);

      if (new_size > _sz) {
        std::size_t i = 0;
        try {
        for (i = _sz; i < new_size; ++i) std::allocator_traits<Alloc>::construct(_alloc, _data + i, val);
        }catch (...) {
          for (std::size_t j = _sz; j < i; ++j) std::allocator_traits<Alloc>::destroy(_alloc, _data + j);
          throw;
        }
      }else if (new_size < _sz) {
        for (std::size_t i = new_size; i < _sz; ++i) std::allocator_traits<Alloc>::destroy(_alloc, _data + i);
      }

      _sz = new_size;
    }

    void shrinkToFit() {
      if (_sz < _cap) {
        T* new_data = _alloc.allocate(_sz);
        auto it = _data;
        for (std::size_t i = 0; i < _sz; ++i, ++it) {
          std::allocator_traits<Alloc>::construct(_alloc, new_data + i, *it);
        }

        for (std::size_t i = 0; i < _sz; ++i) {
          std::allocator_traits<Alloc>::destroy(_alloc, _data + i);
        }
        if (_data) _alloc.deallocate(_data, _cap);

        _data = new_data;
        _cap = _sz;
      }
    }

    T& at(std::size_t i) {
      if (i >= _sz) throw std::out_of_range ("Index out of range");
      return _data[i];
    }
  
    const T& at(std::size_t i) const {
      if (i >= _sz) throw std::out_of_range ("Index out of range");
      return _data[i];
    }

    void swap(vector& other) noexcept {
      std::swap(_data, other._data);
      std::swap(_sz, other._sz);
      std::swap(_cap, other._cap);
    }

    template <class... Args>
    void emplaceBack(Args&&... args) {
      if (_sz == _cap) reserve(_cap == 0 ? 1 : _cap * 2);
      std::allocator_traits<Alloc>::construct(_alloc, _data + _sz, std::forward<Args>(args)...);
      ++_sz;
    }
  };
}