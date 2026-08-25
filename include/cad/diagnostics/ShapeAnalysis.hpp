#pragma once
#include <cstddef>
#include <string>
#include <vector>

#include "cad/math/Types.hpp"
#include "cad/topology/Shape.hpp"
#include "cad/units/Units.hpp"

namespace cad::diagnostics {

enum class IssueSeverity {
    Info,
    Warning,
    Error
};

enum class IssueCode {
    NullShape,
    InvalidBRep,
    EmptyTopology,
    DegenerateEdge,
    DegenerateFace,
    ExcessiveTolerance,
    ZeroArea,
    ZeroVolume
};

struct ShapeIssue {
    IssueSeverity severity = IssueSeverity::Info;
    IssueCode code = IssueCode::EmptyTopology;
    std::string message;
    int subshape_index = -1;
};

struct ShapeCounts {
    std::size_t vertices = 0;
    std::size_t edges = 0;
    std::size_t wires = 0;
    std::size_t faces = 0;
    std::size_t shells = 0;
    std::size_t solids = 0;
    std::size_t compounds = 0;

    [[nodiscard]] std::size_t total_topology() const noexcept {
        return vertices + edges + wires + faces + shells + solids + compounds;
    }
};

struct BoundingBox {
    bool valid = false;
    Point3 min = Point3{0.0, 0.0, 0.0};
    Point3 max = Point3{0.0, 0.0, 0.0};

    [[nodiscard]] Vec3 diagonal() const { return max - min; }
};

struct ToleranceStats {
    double max = 0.0;
    double mean = 0.0;
    std::size_t samples = 0;
};

struct AnalysisOptions {
    units::Length max_allowed_tolerance = units::Length::from_mm(1.0e-3);
    double min_area = 1.0e-12;
    double min_volume = 1.0e-12;
    bool check_degenerate_edges = true;
    bool compute_global_properties = true;
};

struct ShapeReport {
    std::string label;
    bool valid_brep = false;
    ShapeCounts counts;
    BoundingBox bounds;
    ToleranceStats tolerances;
    double surface_area = 0.0;
    double volume = 0.0;
    std::vector<ShapeIssue> issues;

    [[nodiscard]] bool ok() const noexcept;
    [[nodiscard]] std::string summary() const;
};

[[nodiscard]] ShapeReport analyze(const Shape& shape, const AnalysisOptions& options = {});
[[nodiscard]] bool is_valid(const Shape& shape);
void throw_if_invalid(const Shape& shape, const AnalysisOptions& options = {});

[[nodiscard]] const char* to_string(IssueSeverity severity) noexcept;
[[nodiscard]] const char* to_string(IssueCode code) noexcept;

} // namespace cad::diagnostics
