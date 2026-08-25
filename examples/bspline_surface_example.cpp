#include <iostream>

#include "cad/geometry/BSplineSurface.hpp"
#include "cad/geometry/ControlGrid.hpp"
#include "cad/geometry/KnotVector.hpp"
#include "cad/io/StepIO.hpp"
#include "cad/topology/Shape.hpp"

int main() {
    using namespace cad;

    ControlGrid<Point3> poles(4, 4, Point3::Zero());
    for (std::size_t u = 0; u < 4; ++u) {
        for (std::size_t v = 0; v < 4; ++v) {
            const double x = static_cast<double>(u);
            const double y = static_cast<double>(v);
            const double z = (u == 1 || u == 2) && (v == 1 || v == 2) ? 0.6 : 0.0;
            poles(u, v) = Point3{x, y, z};
        }
    }

    KnotVector u_knots{{0.0, 1.0}, {4, 4}};
    KnotVector v_knots{{0.0, 1.0}, {4, 4}};

    BSplineSurface surf = BSplineSurface::from_definition(
        poles,
        u_knots,
        v_knots,
        3,
        3
    );

    Face face = surf.make_face();
    std::cout << "Created face from " << surf.debug_label() << " with area ~ " << face.area() << "\n";

    cad::io::write_step(face, "bspline_patch.step");
    return 0;
}
