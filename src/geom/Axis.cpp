#include "cad/geom/Axis.hpp"

namespace cad {

Axis::Axis(Point3 origin, Vec3 direction)
    : origin_(std::move(origin)), direction_(normalized_or(direction, Vec3{1.0, 0.0, 0.0})) {}

Axis Axis::X() { return Axis{Point3{0.0, 0.0, 0.0}, Vec3{1.0, 0.0, 0.0}}; }
Axis Axis::Y() { return Axis{Point3{0.0, 0.0, 0.0}, Vec3{0.0, 1.0, 0.0}}; }
Axis Axis::Z() { return Axis{Point3{0.0, 0.0, 0.0}, Vec3{0.0, 0.0, 1.0}}; }

} // namespace cad
