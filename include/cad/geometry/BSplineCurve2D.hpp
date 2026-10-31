#pragma once
#include <optional>
#include <vector>
#include "cad/geometry/Curve2D.hpp"
#include "cad/geometry/KnotVector.hpp"
#include "cad/units/Units.hpp"

namespace cad {

class BSplineCurve2D : public Curve2D {
public:
    BSplineCurve2D() = default;
    explicit BSplineCurve2D(std::shared_ptr<const detail::Curve2DData> rep);

    static BSplineCurve2D from_definition(
        const std::vector<Point2>& poles,
        const KnotVector& kv,
        int degree,
        bool periodic = false,
        const std::optional<std::vector<double>>& weights = std::nullopt
    );

    static BSplineCurve2D interpolate(const std::vector<Point2>& points, bool periodic = false,
        units::Length tolerance = units::Length::from_mm(1.0e-7)
    );
    static BSplineCurve2D approximate(const std::vector<Point2>& points, int min_degree = 3, int max_degree = 8);

    [[nodiscard]] int degree() const;
    [[nodiscard]] std::size_t pole_count() const;
    [[nodiscard]] bool is_rational() const;
    [[nodiscard]] std::vector<Point2> poles() const;
    [[nodiscard]] std::vector<double> weights() const;
    [[nodiscard]] KnotVector knot_vector() const;
};

} // namespace cad
