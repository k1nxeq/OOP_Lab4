#ifndef ARRAY_H
#define ARRAY_H

#include <memory>
#include <stdexcept>
#include <algorithm>
#include <new>

template<typename U>
class Array {
private:
    char* data_bytes = nullptr;
    U* data = nullptr;
    size_t size_ = 0;
    size_t capacity_ = 0;

    void resize() {
        size_t new_capacity = capacity_ == 0 ? 1 : capacity_ * 2;
        char* new_data_bytes = new char[new_capacity * sizeof(U)];
        U* new_data = reinterpret_cast<U*>(new_data_bytes);

        for (size_t i = 0; i < size_; ++i) {
            new (new_data + i) U(std::move(data[i]));
            data[i].~U();
        }

        delete[] data_bytes;

        data_bytes = new_data_bytes;
        data = new_data;
        capacity_ = new_capacity;
    }

public:
    Array() = default;

    explicit Array(size_t initial_capacity) : size_(0), capacity_(initial_capacity) {
        if (capacity_ > 0) {
            data_bytes = new char[capacity_ * sizeof(U)];
            data = reinterpret_cast<U*>(data_bytes);
        }
    }

    ~Array() {
        for (size_t i = 0; i < size_; ++i) {
            data[i].~U();
        }
        delete[] data_bytes;
    }

    Array(const Array& other) : size_(other.size_), capacity_(other.capacity_) {
        if (capacity_ > 0) {
            data_bytes = new char[capacity_ * sizeof(U)];
            data = reinterpret_cast<U*>(data_bytes);
            for (size_t i = 0; i < size_; ++i) {
                new (data + i) U(other.data[i]);
            }
        }
    }

    Array& operator=(const Array& other) {
        if (this == &other) return *this;

        for (size_t i = 0; i < size_; ++i) {
            data[i].~U();
        }
        delete[] data_bytes;

        size_ = other.size_;
        capacity_ = other.capacity_;
        if (capacity_ > 0) {
            data_bytes = new char[capacity_ * sizeof(U)];
            data = reinterpret_cast<U*>(data_bytes);
            for (size_t i = 0; i < size_; ++i) {
                new (data + i) U(other.data[i]);
            }
        } else {
            data_bytes = nullptr;
            data = nullptr;
        }
        return *this;
    }

    Array(Array&& other) noexcept
        : data_bytes(other.data_bytes), data(other.data), size_(other.size_), capacity_(other.capacity_) {
        other.data_bytes = nullptr;
        other.data = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }

    Array& operator=(Array&& other) noexcept {
        if (this == &other) return *this;

        for (size_t i = 0; i < size_; ++i) {
            data[i].~U();
        }
        delete[] data_bytes;

        data_bytes = other.data_bytes;
        data = other.data;
        size_ = other.size_;
        capacity_ = other.capacity_;

        other.data_bytes = nullptr;
        other.data = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;

        return *this;
    }

    void push_back(const U& item) {
        if (size_ >= capacity_) {
            resize();
        }
        new (data + size_) U(item);
        ++size_;
    }

    void push_back(U&& item) {
        if (size_ >= capacity_) {
            resize();
        }
        new (data + size_) U(std::move(item));
        ++size_;
    }

    U& operator[](size_t index) {
        if (index >= size_) throw std::out_of_range("Index out of range");
        return data[index];
    }

    const U& operator[](size_t index) const {
        if (index >= size_) throw std::out_of_range("Index out of range");
        return data[index];
    }

    void erase(size_t index) {
        if (index >= size_) throw std::out_of_range("Index out of range");
        data[index].~U();
        for (size_t i = index; i < size_ - 1; ++i) {
            new (data + i) U(std::move(data[i + 1]));
            data[i + 1].~U();
        }
        --size_;
    }

    size_t size() const { return size_; }
    size_t capacity() const { return capacity_; }
};

#endif // ARRAY_H