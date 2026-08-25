#include "cad/core/Logger.hpp"
#include "cad/geom/Plane.hpp"
#include "cad/io/StlIO.hpp"
#include "cad/io/StepIO.hpp"
#include "cad/ops/Feature.hpp"
#include "cad/select/Query.hpp"
#include "cad/sketch/Sketch.hpp"
#include "cad/topology/Primitives.hpp"

int main() {
    using namespace cad;

    core::Logger::set_level_info();
    auto log = core::Logger::get();

    Sketch sketch = SketchBuilder{}
        .on(Plane::XY())
        .add(rectangle(80.0, 50.0))
        .subtract(circle(8.0).at({-20.0, 0.0, 0.0}))
        .subtract(circle(8.0).at({ 20.0, 0.0, 0.0}))
        .build();

    Solid part = extrude(sketch.build_face(), 10.0);
    auto z_edges = select::parallel_to(select::edges(part), Axis::Z());
    part = fillet(part, z_edges, 2.0);

    io::write_step(part, "bracket.step");
    io::write_stl(part, "bracket.stl");

    log->info("Generated bracket.step and bracket.stl");
    return 0;
}
