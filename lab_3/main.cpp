#include "vector3D_set.h"
#include <iostream>
#include <utility>

int main() {
    const Vector3D x(1.0, 0.0, 0.0);
    const Vector3D y(0.0, 1.0, 0.0);
    const Vector3D z(0.0, 0.0, 1.0);

    Vector3DSet a;
    (a += x) += y;

    Vector3DSet b;
    (b += y) += z;

    std::cout << std::boolalpha;
    std::cout << "A = " << a << '\n';
    std::cout << "B = " << b << '\n';
    std::cout << "A | B = " << (a | b) << '\n';
    std::cout << "A & B = " << (a & b) << '\n';
    std::cout << "A - B = " << (a - b) << '\n';
    std::cout << "B - A = " << (b - a) << '\n';
    std::cout << "A contains x: " << a(x) << '\n';
    std::cout << "Adding x again changes A: " << a.add(x) << '\n';

    Vector3DSet copy(a);
    copy -= x;
    std::cout << "Copy after removing x = " << copy << '\n';
    std::cout << "Original A = " << a << '\n';

    Vector3DSet reordered;
    (reordered += y) += x;
    std::cout << "A equals the same elements in reverse order: " << (a == reordered) << '\n';

    Vector3DSet moved(std::move(copy));
    std::cout << "Moved set = " << moved << '\n';
    std::cout << "Source after moving = " << copy << '\n';

    Vector3DSet growth;
    std::cout << "Capacity doubling:\n";
    for (int i = 0; i < 9; ++i) {
        growth.add(Vector3D(i, i + 1, i + 2));
        std::cout << "size = " << growth.size() << ", capacity = " << growth.capacity() << '\n';
    }

    return 0;
}
