#pragma once

#include "vector3D.h"
#include <cstddef>

class Vector3DSet final{
public:
    Vector3DSet() noexcept;
    Vector3DSet(const Vector3DSet& other);
    Vector3DSet(Vector3DSet&& other) noexcept;
    Vector3DSet& operator=(const Vector3DSet& other);
    Vector3DSet& operator=(Vector3DSet&& other) noexcept;
    ~Vector3DSet();

    bool add(const Vector3D& value);
    bool remove(const Vector3D& value) noexcept;
    bool contains(const Vector3D& value) const noexcept;
    bool operator()(const Vector3D& value) const noexcept;

    std::size_t size() const noexcept;
    bool empty() const noexcept;
    std::size_t capacity() const noexcept;

    Vector3DSet& operator+=(const Vector3D& value);
    Vector3DSet& operator-=(const Vector3D& value) noexcept;

    Vector3DSet operator|(const Vector3DSet& other) const;
    Vector3DSet operator&(const Vector3DSet& other) const;
    Vector3DSet operator-(const Vector3DSet& other) const;

    bool operator==(const Vector3DSet& other) const noexcept;
    bool operator!=(const Vector3DSet& other) const noexcept;

    friend std::ostream& operator<<(std::ostream& os, const Vector3DSet& set);

private:
    Vector3D* data_;
    std::size_t size_;
    std::size_t capacity_;

    void grow();
    void swap(Vector3DSet& other) noexcept;
};
