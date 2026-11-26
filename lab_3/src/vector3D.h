#pragma once

#include <iostream>

class Vector3D {
public:
    Vector3D() = default;
    Vector3D(double x, double y, double z) noexcept;

    
    bool operator==(const Vector3D& other) const = default;

    double x() const noexcept { return x_; }
    double y() const noexcept { return y_; }
    double z() const noexcept { return z_; }

private:
    double x_{};
    double y_{};
    double z_{};
};

std::ostream& operator<<(std::ostream& os, const Vector3D& value);
