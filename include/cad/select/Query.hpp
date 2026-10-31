#pragma once
#include <cstddef>

#include "cad/geom/Axis.hpp"
#include "cad/topology/Shape.hpp"
#include "cad/units/Units.hpp"

namespace cad::select {

EdgeList edges(const Shape& shape);
FaceList faces(const Shape& shape);
EdgeList parallel_to(
    const EdgeList& edges,
    const Axis& axis,
    units::Angle angular_tolerance = units::Angle::from_rad(1e-6)
);
FaceList max_area(const FaceList& faces, std::size_t n = 1);

} // namespace cad::select
