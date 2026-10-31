#include <cassert>
#include <cmath>
#include <type_traits>

#include "cad/units/Units.hpp"

int main() {
    using namespace cad::literals;

    const auto a = 10_mm;
    const auto fractional = 2.5_mm;
    const auto b = 2_cm;
    const auto c = 1_in;
    const auto angle = 90_deg;

    static_assert(std::is_same_v<std::remove_cv_t<decltype(fractional)>, cad::units::Length>);
    static_assert(std::is_same_v<std::remove_cv_t<decltype(angle)>, cad::units::Angle>);

    assert(std::abs((a + b).mm() - 30.0) < 1.0e-12);
    assert(std::abs(fractional.mm() - 2.5) < 1.0e-12);
    assert(std::abs(c.mm() - 25.4) < 1.0e-12);
    assert(std::abs(angle.rad() - 1.5707963267948966) < 1.0e-12);
    return 0;
}
