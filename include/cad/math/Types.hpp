#pragma once
#include <Eigen/Core>
#include <Eigen/Geometry>
#include "cad/math/Point.hpp"
#include "cad/math/Vec.hpp"

namespace cad {

using Scalar = double;
using Mat3 = Eigen::Matrix3d;
using Mat4 = Eigen::Matrix4d;
using Affine3 = Eigen::Affine3d;

inline Vec3 normalized_or(const Vec3& v, const Vec3& fallback = Vec3{1.0, 0.0, 0.0}) {
    const auto n = v.norm();
    return (n > 1e-12) ? (v / n) : fallback;
}

} // namespace cad
