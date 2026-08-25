#pragma once
#include <Eigen/Core>

namespace cad {

template<int Dim, class T = double>
using Point = Eigen::Matrix<T, Dim, 1>;

using Point2 = Point<2, double>;
using Point3 = Point<3, double>;

} // namespace cad
