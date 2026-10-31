#include <cassert>

#include "cad/core/Exception.hpp"
#include "cad/topology/Primitives.hpp"
#include "cad/units/Units.hpp"

int main() {
    using namespace cad;
    using namespace cad::literals;

    Solid s = box(10_mm, 10_mm, 10_mm);
    Shape generic = s;
    assert(generic.is_solid());
    assert(generic.as_solid().is_solid());

    bool rejected = false;
    try {
        (void)generic.as_face();
    } catch (const core::TopologyError&) {
        rejected = true;
    }
    assert(rejected);
    return 0;
}
