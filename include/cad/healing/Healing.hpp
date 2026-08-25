#pragma once
#include <string>
#include <vector>

#include "cad/diagnostics/ShapeAnalysis.hpp"
#include "cad/topology/Shape.hpp"
#include "cad/units/Units.hpp"

namespace cad::healing {

struct HealOptions {
    bool run_sewing = true;
    bool run_shape_fix = true;
    units::Length sewing_tolerance = units::Length::from_mm(1.0e-3);
    units::Length precision = units::Length::from_mm(1.0e-7);
    units::Length min_tolerance = units::Length::from_mm(1.0e-7);
    units::Length max_tolerance = units::Length::from_mm(1.0e-2);
    diagnostics::AnalysisOptions analysis_options = {};
};

struct HealResult {
    Shape shape;
    diagnostics::ShapeReport before;
    diagnostics::ShapeReport after;
    std::vector<std::string> operations;

    [[nodiscard]] bool valid_after() const noexcept { return after.ok(); }
    [[nodiscard]] bool improved() const noexcept;
};

[[nodiscard]] Shape sew(const Shape& shape, units::Length tolerance = units::Length::from_mm(1.0e-3));
[[nodiscard]] Shape fix_shape(
    const Shape& shape,
    units::Length precision = units::Length::from_mm(1.0e-7),
    units::Length min_tolerance = units::Length::from_mm(1.0e-7),
    units::Length max_tolerance = units::Length::from_mm(1.0e-2)
);

[[nodiscard]] HealResult heal(const Shape& shape, const HealOptions& options = {});

} // namespace cad::healing
