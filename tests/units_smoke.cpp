#include <cassert>
#include <cmath>

#include "cad/units/Units.hpp"

int main() {
    using namespace cad::literals;

    auto a = 10_mm;
    auto b = 2_cm;
    auto c = 1_in;
    auto angle = 90_deg;

    assert(std::abs((a + b).mm() - 30.0) < 1.0e-12);
    assert(std::abs(c.mm() - 25.4) < 1.0e-12);
    assert(std::abs(angle.rad() - 1.5707963267948966) < 1.0e-12);
    return 0;
}
