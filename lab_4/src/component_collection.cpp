#include "component_collection.h"
#include <stdexcept>
#include <utility>

ComponentCollection::ComponentCollection() noexcept : data_(nullptr), size_(0), capacity_(0) {
}

ComponentCollection::ComponentCollection(const ComponentCollection& other): ComponentCollection() {
    ComponentCollection copy;
    for (std::size_t i = 0; i < other.size_; ++i) {
        copy.add(other.data_[i]->clone());
    }
    swap(copy);
}

ComponentCollection::ComponentCollection(ComponentCollection&& other) noexcept: ComponentCollection() {
    swap(other);
}

ComponentCollection& ComponentCollection::operator=(const ComponentCollection& other) {
    if (this != &other) {
        ComponentCollection copy(other);
        swap(copy);
    }
    return *this;
}

ComponentCollection& ComponentCollection::operator=(ComponentCollection&& other) noexcept {
    if (this != &other) {
        ComponentCollection moved(std::move(other));
        swap(moved);
    }
    return *this;
}

ComponentCollection::~ComponentCollection() {
    clear();
    delete[] data_;
}

void ComponentCollection::swap(ComponentCollection& other) noexcept {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
}

void ComponentCollection::grow() {
    const std::size_t new_capacity = capacity_ == 0 ? 1 : capacity_ * 2;
    if (new_capacity <= capacity_) {
        throw std::length_error("Collection is too large");
    }
    Component** new_data = new Component*[new_capacity]{};
    for (std::size_t i = 0; i < size_; ++i) {
        new_data[i] = data_[i];
    }
    delete[] data_;
    data_ = new_data;
    capacity_ = new_capacity;
}

void ComponentCollection::add(std::unique_ptr<Component> component) {
    if (!component) {
        throw std::invalid_argument("Cannot add a null component");
    }
    if (size_ == capacity_) {
        grow();
    }
    data_[size_++] = component.release();
}

void ComponentCollection::remove(std::size_t index) {
    if (index >= size_) {
        throw std::out_of_range("Component index is out of range");
    }
    delete data_[index];
    for (std::size_t i = index; i + 1 < size_; ++i) {
        data_[i] = data_[i + 1];
    }
    data_[--size_] = nullptr;
}

void ComponentCollection::clear() noexcept {
    for (std::size_t i = 0; i < size_; ++i) {
        delete data_[i];
        data_[i] = nullptr;
    }
    size_ = 0;
}

Component& ComponentCollection::operator[](std::size_t index) {
    if (index >= size_) {
        throw std::out_of_range("Component index is out of range");
    }
    return *data_[index];
}

const Component& ComponentCollection::operator[](std::size_t index) const {
    if (index >= size_) {
        throw std::out_of_range("Component index is out of range");
    }
    return *data_[index];
}

std::size_t ComponentCollection::size() const noexcept {
    return size_;
}

bool ComponentCollection::empty() const noexcept {
    return size_ == 0;
}

double ComponentCollection::totalMetric() const {
    double total = 0.0;
    for (std::size_t i = 0; i < size_; ++i) {
        total += data_[i]->metric();
    }
    return total;
}
