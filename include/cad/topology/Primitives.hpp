#pragma once
#include "cad/geom/Plane.hpp"
#include "cad/geom/Axis.hpp"
#include "cad/topology/Shape.hpp"
#include "cad/units/Units.hpp"

namespace cad {

Face rectangle(double width, double height, const Plane& plane = Plane::XY());
Face circle(double radius, const Plane& plane = Plane::XY());

Solid box(double width, double depth, double height, const Point3& base_corner = Point3{0.0, 0.0, 0.0});
Solid cylinder(double radius, double height, const Axis& axis = Axis::Z());

[[nodiscard]] inline Face rectangle(units::Length width, units::Length height, const Plane& plane = Plane::XY()) {
    return rectangle(width.mm(), height.mm(), plane);
}

[[nodiscard]] inline Face circle(units::Length radius, const Plane& plane = Plane::XY()) {
    return circle(radius.mm(), plane);
}

[[nodiscard]] inline Solid box(
    units::Length width,
    units::Length depth,
    units::Length height,
    const Point3& base_corner = Point3{0.0, 0.0, 0.0}
) {
    return box(width.mm(), depth.mm(), height.mm(), base_corner);
}

[[nodiscard]] inline Solid cylinder(units::Length radius, units::Length height, const Axis& axis = Axis::Z()) {
    return cylinder(radius.mm(), height.mm(), axis);
}

} // namespace cad
