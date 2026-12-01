#include "vector_impl.h"

Vector::Vector(size_t n) {
    capacity_ = n;
    size_ = n;
    data_ = (n > 0) ? new int[n] : nullptr;
    for (size_t i = 0; i < capacity_; i++) {
        data_[i] = 0;
    }
}

Vector::Vector(std::initializer_list<int> list)
    : capacity_(list.size()), size_(list.size()), data_(new int[capacity_]) {
    std::copy(list.begin(), list.end(), data_);
}

Vector::Vector(const Vector& other)
    : capacity_(other.capacity_),
      size_(other.size_),
      data_(other.capacity_ > 0 ? new int[other.capacity_] : nullptr) {
    for (size_t i = 0; i < size_; i++) {
        data_[i] = other.data_[i];
    }
}

Vector& Vector::operator=(const Vector& other) {
    if (this == &other) {
        return *this;
    }

    Vector copy = other;
    Swap(copy);

    return *this;
}

void Vector::Swap(Vector& other) {
    std::swap(capacity_, other.capacity_);
    std::swap(size_, other.size_);
    std::swap(data_, other.data_);
}

int& Vector::operator[](size_t index) {
    return data_[index];
}

const int& Vector::operator[](size_t index) const {
    return data_[index];
}

int& Vector::At(size_t index) {
    if (index >= size_) {
        throw std::out_of_range("Index out of range");
    }
    return data_[index];
}

const int& Vector::At(size_t index) const {
    if (index >= size_) {
        throw std::out_of_range("Index out of range");
    }
    return data_[index];
}

size_t Vector::Size() const {
    return size_;
}

size_t Vector::Capacity() const {
    return capacity_;
}

Vector& Vector::PushBack(int a) {
    if (size_ == capacity_) {
        size_t new_cap = (capacity_ == 0) ? 1 : 2 * capacity_;
        int* new_data = new int[new_cap];
        for (size_t i = 0; i < size_; ++i) {
            new_data[i] = data_[i];
        }
        new_data[size_] = a;
        delete[] data_;
        data_ = new_data;
        capacity_ = new_cap;
        size_++;
    } else {
        data_[size_] = a;
        size_++;
    }
    return *this;
}

void Vector::PopBack() {
    if (size_ > 0) {
        --size_;
    } else {
        throw std::out_of_range("Vector is empty");
    }
}

void Vector::Clear() {
    size_ = 0;
}

Vector& Vector::Reserve(size_t new_cap) {
    if (new_cap <= capacity_) {
        return *this;
    }
    int* new_data = new int[new_cap];
    for (size_t i = 0; i < size_; ++i) {
        new_data[i] = data_[i];
    }
    delete[] data_;
    data_ = new_data;
    capacity_ = new_cap;
    return *this;
}

std::ostream& operator<<(std::ostream& out, const Vector& arr) {
    out << '[';
    for (size_t i = 0; i < arr.Size(); i++) {
        out << arr[i];
        if (i != arr.Size() - 1) {
            out << ", ";
        }
    }
    out << ']';

    return out;
}

Vector::~Vector() {
    delete[] data_;
}