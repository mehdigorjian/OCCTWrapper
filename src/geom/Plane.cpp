#include "cad/geom/Plane.hpp"

namespace cad {

Plane::Plane() = default;

Plane::Plane(Point3 origin, Vec3 x_dir, Vec3 normal)
    : origin_(std::move(origin)),
      x_dir_(normalized_or(x_dir, Vec3{1.0, 0.0, 0.0})),
      normal_(normalized_or(normal, Vec3{0.0, 0.0, 1.0})) {}

Plane Plane::XY() { return Plane{{0.0, 0.0, 0.0}, {1.0, 0.0, 0.0}, {0.0, 0.0, 1.0}}; }
Plane Plane::YZ() { return Plane{{0.0, 0.0, 0.0}, {0.0, 1.0, 0.0}, {1.0, 0.0, 0.0}}; }
Plane Plane::ZX() { return Plane{{0.0, 0.0, 0.0}, {0.0, 0.0, 1.0}, {0.0, 1.0, 0.0}}; }

Plane Plane::moved(const Vec3& t) const {
    Plane p = *this;
    p.origin_ += t;
    return p;
}

Plane Plane::transformed(const Transform& t) const {
    Plane p = *this;
    p.origin_ = t.eigen() * origin_;
    p.x_dir_ = (t.eigen().linear() * x_dir_).normalized();
    p.normal_ = (t.eigen().linear() * normal_).normalized();
    return p;
}

Vec3 Plane::y_dir() const noexcept {
    return normal_.cross(x_dir_).normalized();
}

} // namespace cad
