#include <vector>
#include "cad/geometry/BSplineCurve3D.hpp"
#include "cad/io/StepIO.hpp"
#include "cad/topology/Shape.hpp"

int main() {
    using namespace cad;

    std::vector<Point3> poles{
        Point3{0.0, 0.0, 0.0},
        Point3{10.0, 5.0, 0.0},
        Point3{20.0, -5.0, 2.0},
        Point3{30.0, 0.0, 0.0}
    };

    KnotVector kv;
    kv.knots = {0.0, 1.0};
    kv.multiplicities = {4, 4};

    auto curve = BSplineCurve3D::from_definition(poles, kv, 3);
    auto edge = Edge::from_curve(curve);
    io::write_step(edge, "bspline_curve.step");
    return 0;
}
