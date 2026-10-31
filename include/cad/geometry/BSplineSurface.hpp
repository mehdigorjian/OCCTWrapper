#pragma once
#include <optional>
#include "cad/geometry/ControlGrid.hpp"
#include "cad/geometry/KnotVector.hpp"
#include "cad/geometry/Surface.hpp"

namespace cad {

class BSplineSurface : public Surface {
public:
    BSplineSurface() = default;
    explicit BSplineSurface(std::shared_ptr<const detail::SurfaceData> rep);

    static BSplineSurface from_definition(
        const ControlGrid<Point3>& poles,
        const KnotVector& u_knots,
        const KnotVector& v_knots,
        int u_degree,
        int v_degree,
        bool u_periodic = false,
        bool v_periodic = false,
        const std::optional<ControlGrid<double>>& weights = std::nullopt
    );

    static BSplineSurface interpolate(
        const ControlGrid<Point3>& points,
        bool u_periodic = false
    );

    static BSplineSurface approximate(
        const ControlGrid<Point3>& points,
        int min_degree = 3,
        int max_degree = 8
    );

    [[nodiscard]] int u_degree() const;
    [[nodiscard]] int v_degree() const;
    [[nodiscard]] bool is_rational() const;
    [[nodiscard]] std::size_t u_pole_count() const;
    [[nodiscard]] std::size_t v_pole_count() const;

    [[nodiscard]] ControlGrid<Point3> poles() const;
    [[nodiscard]] ControlGrid<double> weights() const;
    [[nodiscard]] KnotVector u_knot_vector() const;
    [[nodiscard]] KnotVector v_knot_vector() const;
};

} // namespace cad
