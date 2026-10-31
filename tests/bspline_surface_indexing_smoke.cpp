#include <cassert>

#include "cad/geometry/BSplineSurface.hpp"

int main() {
    using namespace cad;

    // Deliberately non-square so a U/V row/column swap cannot hide.
    ControlGrid<Point3> poles(3, 5);
    for (std::size_t u = 0; u < poles.u_count(); ++u) {
        for (std::size_t v = 0; v < poles.v_count(); ++v) {
            poles(u, v) = Point3{
                static_cast<double>(u * 100 + v),
                static_cast<double>(u),
                static_cast<double>(v)
            };
        }
    }

    KnotVector u_knots{{0.0, 1.0}, {3, 3}};          // 3 poles, degree 2
    KnotVector v_knots{{0.0, 0.5, 1.0}, {4, 1, 4}}; // 5 poles, degree 3

    auto surface = BSplineSurface::from_definition(
        poles, u_knots, v_knots, 2, 3, false, false
    );

    const auto roundtrip = surface.poles();
    assert(roundtrip.u_count() == 3);
    assert(roundtrip.v_count() == 5);
    for (std::size_t u = 0; u < 3; ++u) {
        for (std::size_t v = 0; v < 5; ++v) {
            assert(roundtrip(u, v).is_approx(poles(u, v), 1.0e-10));
        }
    }
    return 0;
}
