#include "component.h"

#include <cmath>
#include <iostream>
#include <stdexcept>

double Component::frequency_ = 1000.0;

Component::operator double() const {
    return metric();
}

bool Component::operator==(const Component& other) const {
    return std::abs(metric() - other.metric()) <= eps;
}

void Component::setFrequency(double frequency) {
    if (!std::isfinite(frequency) || frequency <= 0.0) {
        throw std::invalid_argument("Frequency must be finite and positive");
    }
    frequency_ = frequency;
}

double Component::frequency() noexcept {
    return frequency_;
}

std::ostream& operator<<(std::ostream& out, const Component& component) {
    component.print(out);
    return out;
}

std::istream& operator>>(std::istream& in, Component& component) {
    component.read(in);
    return in;
}
