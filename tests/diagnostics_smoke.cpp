#include <cassert>

#include "cad/diagnostics/ShapeAnalysis.hpp"
#include "cad/topology/Primitives.hpp"
#include "cad/units/Units.hpp"

int main() {
    using namespace cad;
    using namespace cad::literals;

    auto solid = box(10_mm, 20_mm, 30_mm);
    auto report = diagnostics::analyze(solid);

    assert(report.valid_brep);
    assert(report.counts.faces >= 6);
    assert(report.volume > 0.0);
    assert(report.bounds.valid);
    return report.ok() ? 0 : 1;
}
