#include "cad/geom/Axis.hpp"
#include "cad/geom/Plane.hpp"
#include "cad/geom/Transform.hpp"

int main() {
    auto ax = cad::Axis::Z();
    auto p = cad::Plane::XY();
    auto t = cad::Transform::translation({1.0, 2.0, 3.0});
    auto moved = p.transformed(t);
    (void)ax;
    (void)moved;
    return 0;
}
