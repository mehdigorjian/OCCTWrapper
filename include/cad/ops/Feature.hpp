#pragma once
#include <vector>

#include "cad/geom/Axis.hpp"
#include "cad/ops/Parameters.hpp"
#include "cad/topology/Shape.hpp"
#include "cad/units/Units.hpp"

namespace cad {

/// Public modeling operations are dimension-safe.  Conversion to the raw
/// double values expected by OCCT happens only inside the implementation.
[[nodiscard]] Solid extrude(
    const Face& face,
    units::Length distance,
    const Vec3& direction = Vec3{0.0, 0.0, 1.0}
);

[[nodiscard]] Shape revolve(const Face& face, const Axis& axis, units::Angle angle);
[[nodiscard]] Solid fillet(const Solid& solid, const EdgeList& edges, units::Length radius);

[[nodiscard]] Shape chamfer(const Shape& shape, const EdgeList& edges, units::Length distance);
[[nodiscard]] Shape shell(const Shape& shape, const FaceList& faces_to_remove, units::Length thickness);
[[nodiscard]] Shape loft(const std::vector<Wire>& sections, bool solid = true);

std::string feature_name(const FeatureSpec& spec);

} // namespace cad
