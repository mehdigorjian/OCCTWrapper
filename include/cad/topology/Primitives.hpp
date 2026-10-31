#pragma once
#include "cad/geom/Plane.hpp"
#include "cad/geom/Axis.hpp"
#include "cad/topology/Shape.hpp"
#include "cad/units/Units.hpp"

namespace cad {

/// CAD primitive dimensions are strongly typed.  Use cad::literals for an
/// ergonomic API: rectangle(80_mm, 50_mm), box(1_in, 2_in, 3_mm), ...
[[nodiscard]] Face rectangle(
    units::Length width,
    units::Length height,
    const Plane& plane = Plane::XY()
);

[[nodiscard]] Face circle(units::Length radius, const Plane& plane = Plane::XY());

[[nodiscard]] Solid box(
    units::Length width,
    units::Length depth,
    units::Length height,
    const Point3& base_corner = Point3{0.0, 0.0, 0.0}
);

[[nodiscard]] Solid cylinder(
    units::Length radius,
    units::Length height,
    const Axis& axis = Axis::Z()
);

} // namespace cad
