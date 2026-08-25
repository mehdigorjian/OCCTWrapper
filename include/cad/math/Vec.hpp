#pragma once
#include <Eigen/Core>

namespace cad {

template<int Dim, class T = double>
using Vec = Eigen::Matrix<T, Dim, 1>;

using Vec2 = Vec<2, double>;
using Vec3 = Vec<3, double>;

} // namespace cad
