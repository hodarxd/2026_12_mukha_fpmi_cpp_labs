#pragma once
#include <cstddef>
#include <initializer_list>
#include <algorithm>
#include <iostream>
#include <stdexcept>

class Vector {
private:
    size_t capacity_ = 0;
    size_t size_ = 0;
    int* data_ = nullptr;

public:
    Vector() = default;
    Vector(size_t);
    Vector(std::initializer_list<int> list);
    Vector(const Vector&);

    Vector& operator=(const Vector&);
    void Swap(Vector&);
    int& operator[](size_t);
    const int& operator[](size_t) const;

    int& At(size_t);
    const int& At(size_t) const;

    size_t Size() const;
    size_t Capacity() const;

    Vector& PushBack(int);
    void PopBack();
    void Clear();
    Vector& Reserve(size_t);

    ~Vector();

    friend std::ostream& operator<<(std::ostream& out, const Vector& arr);
};
