#pragma once
#include "cad/math/Types.hpp"

namespace cad {

class Axis {
public:
    Axis() = default;
    Axis(Point3 origin, Vec3 direction);

    static Axis X();
    static Axis Y();
    static Axis Z();

    const Point3& origin() const noexcept { return origin_; }
    const Vec3& direction() const noexcept { return direction_; }

private:
    Point3 origin_{0.0, 0.0, 0.0};
    Vec3 direction_{1.0, 0.0, 0.0};
};

} // namespace cad
