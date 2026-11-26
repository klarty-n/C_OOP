#include "vector3D.h"

Vector3D::Vector3D(double x, double y, double z) noexcept : x_(x), y_(y), z_(z) {}

std::ostream& operator<<(std::ostream& os, const Vector3D& value) {
    return os << '(' << value.x() << ", " << value.y() << ", "<< value.z() << ')';
}
