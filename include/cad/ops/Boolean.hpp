#pragma once
#include "cad/topology/Shape.hpp"

namespace cad {

Shape fuse(const Shape& a, const Shape& b);
Shape cut(const Shape& a, const Shape& b);
Shape common(const Shape& a, const Shape& b);

} // namespace cad
