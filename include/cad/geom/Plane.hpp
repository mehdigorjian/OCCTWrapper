#pragma once
#include "cad/math/Types.hpp"
#include "cad/geom/Transform.hpp"

namespace cad {

class Plane {
public:
    Plane();
    Plane(Point3 origin, Vec3 x_dir, Vec3 normal);

    static Plane XY();
    static Plane YZ();
    static Plane ZX();

    Plane moved(const Vec3& t) const;
    Plane transformed(const Transform& t) const;

    const Point3& origin() const noexcept { return origin_; }
    const Vec3& x_dir() const noexcept { return x_dir_; }
    const Vec3& normal() const noexcept { return normal_; }
    Vec3 y_dir() const noexcept;

private:
    Point3 origin_{0.0, 0.0, 0.0};
    Vec3 x_dir_{1.0, 0.0, 0.0};
    Vec3 normal_{0.0, 0.0, 1.0};
};

} // namespace cad
