#pragma once
#include <optional>
#include <string>
#include <vector>
#include "cad/geometry/BSplineCurve2D.hpp"
#include "cad/geometry/BSplineCurve3D.hpp"
#include "cad/geometry/BSplineSurface.hpp"
#include "cad/topology/Shape.hpp"
#include "cad/geom/Plane.hpp"

namespace cad::kernel_occt {

BSplineCurve2D make_bspline_curve2d_from_definition(
    const std::vector<Point2>& poles,
    const KnotVector& kv,
    int degree,
    bool periodic,
    const std::optional<std::vector<double>>& weights
);

BSplineCurve2D interpolate_bspline_curve2d(
    const std::vector<Point2>& points,
    bool periodic,
    double tolerance,
    std::string label
);

BSplineCurve2D approximate_bspline_curve2d(
    const std::vector<Point2>& points,
    int min_degree,
    int max_degree,
    std::string label
);

BSplineCurve3D make_bspline_curve3d_from_definition(
    const std::vector<Point3>& poles,
    const KnotVector& kv,
    int degree,
    bool periodic,
    const std::optional<std::vector<double>>& weights
);

BSplineCurve3D interpolate_bspline_curve3d(
    const std::vector<Point3>& points,
    bool periodic,
    double tolerance,
    std::string label
);

BSplineCurve3D approximate_bspline_curve3d(
    const std::vector<Point3>& points,
    int min_degree,
    int max_degree,
    std::string label
);

Edge make_edge_from_curve(const Curve3D& curve, double tol);
Face make_face_from_curve2d(const Curve2D& curve, const Plane& plane, double tol);

BSplineSurface make_bspline_surface_from_definition(
    const ControlGrid<Point3>& poles,
    const KnotVector& u_knots,
    const KnotVector& v_knots,
    int u_degree,
    int v_degree,
    bool u_periodic,
    bool v_periodic,
    const std::optional<ControlGrid<double>>& weights
);

BSplineSurface interpolate_bspline_surface(const ControlGrid<Point3>& points, bool u_periodic);
BSplineSurface approximate_bspline_surface(const ControlGrid<Point3>& points, int min_degree, int max_degree);

Face make_face_from_surface(const Surface& surface, double tol);

} // namespace cad::kernel_occt
