#include "vector3D_set.h"

#include <utility>

Vector3DSet::Vector3DSet() noexcept : data_(nullptr), size_(0), capacity_(0) {}

Vector3DSet::Vector3DSet(const Vector3DSet& other): data_(other.capacity_ == 0 ? nullptr : new Vector3D[other.capacity_]), size_(other.size_), capacity_(other.capacity_) {
    for (std::size_t i = 0; i < size_; ++i) {
        data_[i] = other.data_[i];
    }
}

Vector3DSet::Vector3DSet(Vector3DSet&& other) noexcept: data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
}

Vector3DSet& Vector3DSet::operator=(const Vector3DSet& other) {
    if (this != &other) {
        Vector3DSet temporary(other);
        swap(temporary);
    }

    return *this;
}

Vector3DSet& Vector3DSet::operator=(Vector3DSet&& other) noexcept {
    if (this != &other) {
        delete[] data_;

        data_ = other.data_;
        size_ = other.size_;
        capacity_ = other.capacity_;

        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }

    return *this;
}

Vector3DSet::~Vector3DSet() {
    delete[] data_;
}

void Vector3DSet::swap(Vector3DSet& other) noexcept {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
}

void Vector3DSet::grow() {
    const std::size_t new_capacity = capacity_ == 0 ? 1 : capacity_ * 2;
    Vector3D* new_data = new Vector3D[new_capacity];

    for (std::size_t i = 0; i < size_; ++i) {
        new_data[i] = data_[i];
    }

    delete[] data_;
    data_ = new_data;
    capacity_ = new_capacity;
}

bool Vector3DSet::add(const Vector3D& value) {
    if (contains(value)) {
        return false;
    }

    if (size_ == capacity_) {
        grow();
    }

    data_[size_] = value;
    ++size_;
    return true;
}

bool Vector3DSet::remove(const Vector3D& value) noexcept {
    for (std::size_t i = 0; i < size_; ++i) {
        if (data_[i] == value) {
            for (std::size_t j = i; j + 1 < size_; ++j) {
                data_[j] = data_[j + 1];
            }

            --size_;
            return true;
        }
    }

    return false;
}

bool Vector3DSet::contains(const Vector3D& value) const noexcept {
    for (std::size_t i = 0; i < size_; ++i) {
        if (data_[i] == value) {
            return true;
        }
    }

    return false;
}

bool Vector3DSet::operator()(const Vector3D& value) const noexcept {
    return contains(value);
}

std::size_t Vector3DSet::size() const noexcept {
    return size_;
}

bool Vector3DSet::empty() const noexcept {
    return size_ == 0;
}

std::size_t Vector3DSet::capacity() const noexcept {
    return capacity_;
}

Vector3DSet& Vector3DSet::operator+=(const Vector3D& value) {
    add(value);
    return *this;
}

Vector3DSet& Vector3DSet::operator-=(const Vector3D& value) noexcept {
    remove(value);
    return *this;
}

Vector3DSet Vector3DSet::operator|(const Vector3DSet& other) const {
    Vector3DSet result(*this);

    for (std::size_t i = 0; i < other.size_; ++i) {
        result.add(other.data_[i]);
    }

    return result;
}

Vector3DSet Vector3DSet::operator&(const Vector3DSet& other) const {
    Vector3DSet result;

    for (std::size_t i = 0; i < size_; ++i) {
        for (std::size_t j = 0; j < other.size_; ++j) {
            if (data_[i] == other.data_[j]) {
                result.add(data_[i]);
                break;
            }
        }
    }

    return result;
}

Vector3DSet Vector3DSet::operator-(const Vector3DSet& other) const {
    Vector3DSet result;

    for (std::size_t i = 0; i < size_; ++i) {
        if (!other.contains(data_[i])) {
            result.add(data_[i]);
        }
    }

    return result;
}

bool Vector3DSet::operator==(const Vector3DSet& other) const noexcept {
    if (size_ != other.size_) {
        return false;
    }

    for (std::size_t i = 0; i < size_; ++i) {
        if (!other.contains(data_[i])) {
            return false;
        }
    }

    return true;
}

bool Vector3DSet::operator!=(const Vector3DSet& other) const noexcept {
    return !(*this == other);
}

std::ostream& operator<<(std::ostream& os, const Vector3DSet& set) {
    if (set.empty()) {
        return os << "{}";
    }

    os << "{ ";
    for (std::size_t i = 0; i < set.size_; ++i) {
        if (i != 0) {
            os << ", ";
        }
        os << set.data_[i];
    }

    return os << " }";
}
