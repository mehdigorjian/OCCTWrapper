#include "cad/core/Logger.hpp"
#include "cad/geom/Plane.hpp"
#include "cad/io/StlIO.hpp"
#include "cad/io/StepIO.hpp"
#include "cad/ops/Feature.hpp"
#include "cad/select/Query.hpp"
#include "cad/sketch/Sketch.hpp"
#include "cad/topology/Primitives.hpp"
#include "cad/units/Units.hpp"

int main() {
    using namespace cad;
    using namespace cad::literals;

    core::Logger::set_level_info();
    auto log = core::Logger::get();

    Sketch sketch = SketchBuilder{}
        .on(Plane::XY())
        .add(rectangle(80_mm, 50_mm))
        .subtract(circle(8_mm).at(Point3{-20.0, 0.0, 0.0}))
        .subtract(circle(8_mm).at(Point3{20.0, 0.0, 0.0}))
        .build();

    Solid part = extrude(sketch.build_face(), 10_mm);
    auto z_edges = select::parallel_to(select::edges(part), Axis::Z(), 0.01_deg);
    part = fillet(part, z_edges, 2.5_mm);

    io::write_step(part, "bracket.step");
    io::write_stl(part, "bracket.stl");

    log->info("Generated bracket.step and bracket.stl");
    return 0;
}
