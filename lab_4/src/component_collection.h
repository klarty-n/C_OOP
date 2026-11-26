#pragma once

#include "component.h"
#include <cstddef>

class ComponentCollection {
public:
    ComponentCollection() noexcept;
    ComponentCollection(const ComponentCollection& other);
    ComponentCollection(ComponentCollection&& other) noexcept;
    ComponentCollection& operator=(const ComponentCollection& other);
    ComponentCollection& operator=(ComponentCollection&& other) noexcept;
    ~ComponentCollection();

    void add(std::unique_ptr<Component> component);
    void remove(std::size_t index);
    void clear() noexcept;

    Component& operator[](std::size_t index);
    const Component& operator[](std::size_t index) const;
    std::size_t size() const noexcept;
    bool empty() const noexcept;
    double totalMetric() const;

private:
    Component** data_;
    std::size_t size_;
    std::size_t capacity_;

    void grow();
    void swap(ComponentCollection& other) noexcept;
};
