#include <cassert>
#include <vector>

#include "cad/geometry/BSplineCurve2D.hpp"
#include "cad/geometry/BSplineCurve3D.hpp"
#include "cad/units/Units.hpp"

int main() {
    using namespace cad;
    using namespace cad::literals;

    const std::vector<Point3> p3{
        Point3{0.0, 0.0, 0.0},
        Point3{10.0, 5.0, 1.0},
        Point3{20.0, -2.0, 3.0},
        Point3{30.0, 0.0, 0.0}
    };
    const auto c3 = BSplineCurve3D::interpolate(p3, false, 1.0e-8_mm);
    assert(c3.eval(c3.first_parameter()).is_approx(p3.front(), 1.0e-7));
    assert(c3.eval(c3.last_parameter()).is_approx(p3.back(), 1.0e-7));

    const std::vector<Point2> p2{
        Point2{0.0, 0.0},
        Point2{4.0, 2.0},
        Point2{8.0, -1.0},
        Point2{12.0, 0.0}
    };
    const auto c2 = BSplineCurve2D::interpolate(p2, false, 1.0e-8_mm);
    assert(c2.eval(c2.first_parameter()).is_approx(p2.front(), 1.0e-7));
    assert(c2.eval(c2.last_parameter()).is_approx(p2.back(), 1.0e-7));

    return 0;
}
