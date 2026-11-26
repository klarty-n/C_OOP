#pragma once

#include <iostream>
#include <memory>

class Component {
public:
    static constexpr double eps = 1e-6;

    virtual ~Component() = default;

    virtual double metric() const = 0;
    virtual void print(std::ostream& out) const = 0;
    virtual void read(std::istream& in) = 0;
    virtual std::unique_ptr<Component> clone() const = 0;

    explicit operator double() const;
    bool operator==(const Component& other) const;

    static void setFrequency(double frequency);
    static double frequency() noexcept;

private:
    static double frequency_;
};

std::ostream& operator<<(std::ostream& out, const Component& component);
std::istream& operator>>(std::istream& in, Component& component);
