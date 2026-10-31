#include "cad/geometry/BSplineSurface.hpp"

#include <Geom_BSplineSurface.hxx>
#include <Standard_Failure.hxx>
#include <TColStd_Array1OfInteger.hxx>
#include <TColStd_Array1OfReal.hxx>
#include <TColStd_Array2OfReal.hxx>
#include <TColgp_Array2OfPnt.hxx>

#include "cad/core/Exception.hpp"
#include "src/kernel_occt/OccBuilders.hpp"
#include "src/kernel_occt/SurfaceData.hpp"

namespace cad {

namespace {

Handle(Geom_BSplineSurface) checked_bspline(const BSplineSurface& s) {
    if (!s.rep_handle()) {
        throw core::GeometryError("BSplineSurface is null");
    }
    auto h = Handle(Geom_BSplineSurface)::DownCast(s.rep_handle()->surface());
    if (h.IsNull()) {
        throw core::GeometryError("Surface is not an OCCT Geom_BSplineSurface");
    }
    return h;
}

ControlGrid<Point3> read_points(const TColgp_Array2OfPnt& pts) {
    // OCCT Array2 indexing is (row, column).  For Geom_BSplineSurface the
    // first index is U and the second is V, so rows map to U and columns to V.
    const std::size_t nu = static_cast<std::size_t>(pts.ColLength()); // number of rows/U values
    const std::size_t nv = static_cast<std::size_t>(pts.RowLength()); // number of columns/V values
    ControlGrid<Point3> out(nu, nv);
    for (Standard_Integer u = pts.LowerRow(); u <= pts.UpperRow(); ++u) {
        for (Standard_Integer v = pts.LowerCol(); v <= pts.UpperCol(); ++v) {
            const gp_Pnt& p = pts.Value(u, v);
            out(static_cast<std::size_t>(u - pts.LowerRow()), static_cast<std::size_t>(v - pts.LowerCol())) = Point3{p.X(), p.Y(), p.Z()};
        }
    }
    return out;
}

ControlGrid<double> read_weights(const TColStd_Array2OfReal& ws) {
    const std::size_t nu = static_cast<std::size_t>(ws.ColLength());
    const std::size_t nv = static_cast<std::size_t>(ws.RowLength());
    ControlGrid<double> out(nu, nv);
    for (Standard_Integer u = ws.LowerRow(); u <= ws.UpperRow(); ++u) {
        for (Standard_Integer v = ws.LowerCol(); v <= ws.UpperCol(); ++v) {
            out(static_cast<std::size_t>(u - ws.LowerRow()), static_cast<std::size_t>(v - ws.LowerCol())) = ws.Value(u, v);
        }
    }
    return out;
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

BSplineSurface::BSplineSurface(std::shared_ptr<const detail::SurfaceData> rep)
    : Surface(std::move(rep)) {}

BSplineSurface BSplineSurface::from_definition(
    const ControlGrid<Point3>& poles,
    const KnotVector& u_knots,
    const KnotVector& v_knots,
    int u_degree,
    int v_degree,
    bool u_periodic,
    bool v_periodic,
    const std::optional<ControlGrid<double>>& weights
) {
    return kernel_occt::make_bspline_surface_from_definition(
        poles, u_knots, v_knots, u_degree, v_degree, u_periodic, v_periodic, weights
    );
}

BSplineSurface BSplineSurface::interpolate(const ControlGrid<Point3>& points, bool u_periodic) {
    return kernel_occt::interpolate_bspline_surface(points, u_periodic);
}

BSplineSurface BSplineSurface::approximate(const ControlGrid<Point3>& points, int min_degree, int max_degree) {
    return kernel_occt::approximate_bspline_surface(points, min_degree, max_degree);
}

int BSplineSurface::u_degree() const {
    return checked_bspline(*this)->UDegree();
}

int BSplineSurface::v_degree() const {
    return checked_bspline(*this)->VDegree();
}

bool BSplineSurface::is_rational() const {
    return checked_bspline(*this)->IsURational() || checked_bspline(*this)->IsVRational();
}

std::size_t BSplineSurface::u_pole_count() const {
    return static_cast<std::size_t>(checked_bspline(*this)->NbUPoles());
}

std::size_t BSplineSurface::v_pole_count() const {
    return static_cast<std::size_t>(checked_bspline(*this)->NbVPoles());
}

ControlGrid<Point3> BSplineSurface::poles() const {
    TColgp_Array2OfPnt pts(1, checked_bspline(*this)->NbUPoles(), 1, checked_bspline(*this)->NbVPoles());
    checked_bspline(*this)->Poles(pts);
    return read_points(pts);
}

ControlGrid<double> BSplineSurface::weights() const {
    TColStd_Array2OfReal ws(1, checked_bspline(*this)->NbUPoles(), 1, checked_bspline(*this)->NbVPoles());
    checked_bspline(*this)->Weights(ws);
    return read_weights(ws);
}

KnotVector BSplineSurface::u_knot_vector() const {
    TColStd_Array1OfReal knots(1, checked_bspline(*this)->NbUKnots());
    TColStd_Array1OfInteger mults(1, checked_bspline(*this)->NbUKnots());
    checked_bspline(*this)->UKnots(knots);
    checked_bspline(*this)->UMultiplicities(mults);
    return read_knots(knots, mults);
}

KnotVector BSplineSurface::v_knot_vector() const {
    TColStd_Array1OfReal knots(1, checked_bspline(*this)->NbVKnots());
    TColStd_Array1OfInteger mults(1, checked_bspline(*this)->NbVKnots());
    checked_bspline(*this)->VKnots(knots);
    checked_bspline(*this)->VMultiplicities(mults);
    return read_knots(knots, mults);
}

} // namespace cad
