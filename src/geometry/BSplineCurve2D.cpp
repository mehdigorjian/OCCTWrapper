#include "cad/geometry/BSplineCurve2D.hpp"

#include <Geom2d_BSplineCurve.hxx>
#include <Standard_Failure.hxx>
#include <TColStd_Array1OfInteger.hxx>
#include <TColStd_Array1OfReal.hxx>
#include <TColgp_Array1OfPnt2d.hxx>

#include "cad/core/Exception.hpp"
#include "src/kernel_occt/OccBuilders.hpp"
#include "src/kernel_occt/CurveData.hpp"

namespace cad {

namespace {

Handle(Geom2d_BSplineCurve) checked_bspline(const BSplineCurve2D& c) {
    if (!c.rep_handle()) {
        throw core::GeometryError("BSplineCurve2D is null");
    }
    auto h = Handle(Geom2d_BSplineCurve)::DownCast(c.rep_handle()->curve());
    if (h.IsNull()) {
        throw core::GeometryError("Curve is not an OCCT Geom2d_BSplineCurve");
    }
    return h;
}

KnotVector read_knots(const TColStd_Array1OfReal& knots, const TColStd_Array1OfInteger& mults) {
    KnotVector out;
    out.knots.reserve(static_cast<std::size_t>(knots.Length()));
    out.multiplicities.reserve(static_cast<std::size_t>(mults.Length()));
    for (Standard_Integer i = knots.Lower(); i <= knots.Upper(); ++i) {
        out.knots.push_back(knots.Value(i));
        out.multiplicities.push_back(mults.Value(i));
    }
    return out;
}

} // namespace

BSplineCurve2D::BSplineCurve2D(std::shared_ptr<const detail::Curve2DData> rep)
    : Curve2D(std::move(rep)) {}

BSplineCurve2D BSplineCurve2D::from_definition(
    const std::vector<Point2>& poles,
    const KnotVector& kv,
    int degree,
    bool periodic,
    const std::optional<std::vector<double>>& weights
) {
    return kernel_occt::make_bspline_curve2d_from_definition(poles, kv, degree, periodic, weights);
}

BSplineCurve2D BSplineCurve2D::interpolate(
    const std::vector<Point2>& points,
    bool periodic,
    units::Length tolerance
) {
    return kernel_occt::interpolate_bspline_curve2d(points, periodic, tolerance.mm(), "InterpolatedBSplineCurve2D");
}

BSplineCurve2D BSplineCurve2D::approximate(const std::vector<Point2>& points, int min_degree, int max_degree) {
    return kernel_occt::approximate_bspline_curve2d(points, min_degree, max_degree, "ApproximatedBSplineCurve2D");
}

int BSplineCurve2D::degree() const {
    return checked_bspline(*this)->Degree();
}

std::size_t BSplineCurve2D::pole_count() const {
    return static_cast<std::size_t>(checked_bspline(*this)->NbPoles());
}

bool BSplineCurve2D::is_rational() const {
    return checked_bspline(*this)->IsRational();
}

std::vector<Point2> BSplineCurve2D::poles() const {
    std::vector<Point2> out;
    out.reserve(static_cast<std::size_t>(checked_bspline(*this)->NbPoles()));
    TColgp_Array1OfPnt2d pts(1, checked_bspline(*this)->NbPoles());
    checked_bspline(*this)->Poles(pts);
    for (Standard_Integer i = pts.Lower(); i <= pts.Upper(); ++i) {
        const auto& p = pts.Value(i);
        out.emplace_back(Point2{p.X(), p.Y()});
    }
    return out;
}

std::vector<double> BSplineCurve2D::weights() const {
    std::vector<double> out;
    out.reserve(static_cast<std::size_t>(checked_bspline(*this)->NbPoles()));
    TColStd_Array1OfReal ws(1, checked_bspline(*this)->NbPoles());
    checked_bspline(*this)->Weights(ws);
    for (Standard_Integer i = ws.Lower(); i <= ws.Upper(); ++i) {
        out.push_back(ws.Value(i));
    }
    return out;
}

KnotVector BSplineCurve2D::knot_vector() const {
    TColStd_Array1OfReal knots(1, checked_bspline(*this)->NbKnots());
    TColStd_Array1OfInteger mults(1, checked_bspline(*this)->NbKnots());
    checked_bspline(*this)->Knots(knots);
    checked_bspline(*this)->Multiplicities(mults);
    return read_knots(knots, mults);
}

} // namespace cad
