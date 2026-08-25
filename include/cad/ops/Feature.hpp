#pragma once
#include <vector>
#include "cad/geom/Axis.hpp"
#include "cad/ops/Parameters.hpp"
#include "cad/topology/Shape.hpp"
#include "cad/units/Units.hpp"

namespace cad {

Solid extrude(const Face& face, double distance, const Vec3& direction = Vec3{0.0, 0.0, 1.0});
Shape revolve(const Face& face, const Axis& axis, double radians);
Solid fillet(const Solid& solid, const EdgeList& edges, double radius);

Shape chamfer(const Shape& shape, const EdgeList& edges, double distance);
Shape shell(const Shape& shape, const FaceList& faces_to_remove, double thickness);
Shape loft(const std::vector<Wire>& sections, bool solid = true);

[[nodiscard]] inline Solid extrude(
    const Face& face,
    units::Length distance,
    const Vec3& direction = Vec3{0.0, 0.0, 1.0}
) {
    return extrude(face, distance.mm(), direction);
}

[[nodiscard]] inline Shape revolve(const Face& face, const Axis& axis, units::Angle angle) {
    return revolve(face, axis, angle.rad());
}

[[nodiscard]] inline Solid fillet(const Solid& solid, const EdgeList& edges, units::Length radius) {
    return fillet(solid, edges, radius.mm());
}

[[nodiscard]] inline Shape chamfer(const Shape& shape, const EdgeList& edges, units::Length distance) {
    return chamfer(shape, edges, distance.mm());
}

[[nodiscard]] inline Shape shell(const Shape& shape, const FaceList& faces_to_remove, units::Length thickness) {
    return shell(shape, faces_to_remove, thickness.mm());
}

std::string feature_name(const FeatureSpec& spec);

} // namespace cad
