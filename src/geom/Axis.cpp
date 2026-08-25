#include "cad/geom/Axis.hpp"

namespace cad {

Axis::Axis(Point3 origin, Vec3 direction)
    : origin_(std::move(origin)), direction_(normalized_or(direction, Vec3{1.0, 0.0, 0.0})) {}

Axis Axis::X() { return Axis{{0.0, 0.0, 0.0}, {1.0, 0.0, 0.0}}; }
Axis Axis::Y() { return Axis{{0.0, 0.0, 0.0}, {0.0, 1.0, 0.0}}; }
Axis Axis::Z() { return Axis{{0.0, 0.0, 0.0}, {0.0, 0.0, 1.0}}; }

} // namespace cad
