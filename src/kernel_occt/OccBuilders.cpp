#include "cad/kernel_occt/OccBuilders.hpp"

#include <BRepBuilderAPI_MakeEdge.hxx>
#include <BRepBuilderAPI_MakeFace.hxx>
#include <Geom2dAPI_PointsToBSpline.hxx>
#include <Geom2d_BSplineCurve.hxx>
#include <GeomAPI_PointsToBSpline.hxx>
#include <GeomAPI_PointsToBSplineSurface.hxx>
#include <GeomAbs_Shape.hxx>
#include <Geom_BSplineCurve.hxx>
#include <Geom_BSplineSurface.hxx>
#include <Standard_Failure.hxx>
#include <TColStd_Array1OfInteger.hxx>
#include <TColStd_Array1OfReal.hxx>
#include <TColStd_Array2OfReal.hxx>
#include <TColgp_Array1OfPnt.hxx>
#include <TColgp_Array1OfPnt2d.hxx>
#include <TColgp_Array2OfPnt.hxx>
#include <TopoDS_Edge.hxx>
#include <TopoDS_Face.hxx>

#include "cad/core/Exception.hpp"
#include "cad/geometry/Curve2D.hpp"
#include "cad/geometry/Curve3D.hpp"
#include "cad/geometry/Surface.hpp"
#include "cad/topology/Shape.hpp"
#include "src/kernel_occt/CurveData.hpp"
#include "src/kernel_occt/ShapeData.hpp"
#include "src/kernel_occt/SurfaceData.hpp"

namespace cad::kernel_occt
{

    namespace
    {

        TColgp_Array1OfPnt to_occ_points(const std::vector<Point3> &pts)
        {
            TColgp_Array1OfPnt out(1, static_cast<Standard_Integer>(pts.size()));
            for (std::size_t i = 0; i < pts.size(); ++i)
            {
                const auto &p = pts[i];
                out.SetValue(static_cast<Standard_Integer>(i + 1), gp_Pnt(p.x(), p.y(), p.z()));
            }
            return out;
        }

        TColgp_Array1OfPnt2d to_occ_points(const std::vector<Point2> &pts)
        {
            TColgp_Array1OfPnt2d out(1, static_cast<Standard_Integer>(pts.size()));
            for (std::size_t i = 0; i < pts.size(); ++i)
            {
                const auto &p = pts[i];
                out.SetValue(static_cast<Standard_Integer>(i + 1), gp_Pnt2d(p.x(), p.y()));
            }
            return out;
        }

        TColgp_Array2OfPnt to_occ_points(const ControlGrid<Point3> &grid)
        {
            TColgp_Array2OfPnt out(1, static_cast<Standard_Integer>(grid.u_count()), 1, static_cast<Standard_Integer>(grid.v_count()));
            for (std::size_t u = 0; u < grid.u_count(); ++u)
            {
                for (std::size_t v = 0; v < grid.v_count(); ++v)
                {
                    const auto &p = grid(u, v);
                    out.SetValue(static_cast<Standard_Integer>(u + 1), static_cast<Standard_Integer>(v + 1), gp_Pnt(p.x(), p.y(), p.z()));
                }
            }
            return out;
        }

        TColStd_Array1OfReal to_occ_weights(const std::vector<double> &ws)
        {
            TColStd_Array1OfReal out(1, static_cast<Standard_Integer>(ws.size()));
            for (std::size_t i = 0; i < ws.size(); ++i)
            {
                out.SetValue(static_cast<Standard_Integer>(i + 1), ws[i]);
            }
            return out;
        }

        TColStd_Array2OfReal to_occ_weights(const ControlGrid<double> &grid)
        {
            TColStd_Array2OfReal out(1, static_cast<Standard_Integer>(grid.u_count()), 1, static_cast<Standard_Integer>(grid.v_count()));
            for (std::size_t u = 0; u < grid.u_count(); ++u)
            {
                for (std::size_t v = 0; v < grid.v_count(); ++v)
                {
                    out.SetValue(static_cast<Standard_Integer>(u + 1), static_cast<Standard_Integer>(v + 1), grid(u, v));
                }
            }
            return out;
        }

        TColStd_Array1OfReal to_occ_knots(const KnotVector &kv)
        {
            TColStd_Array1OfReal out(1, static_cast<Standard_Integer>(kv.knots.size()));
            for (std::size_t i = 0; i < kv.knots.size(); ++i)
            {
                out.SetValue(static_cast<Standard_Integer>(i + 1), kv.knots[i]);
            }
            return out;
        }

        TColStd_Array1OfInteger to_occ_mults(const KnotVector &kv)
        {
            TColStd_Array1OfInteger out(1, static_cast<Standard_Integer>(kv.multiplicities.size()));
            for (std::size_t i = 0; i < kv.multiplicities.size(); ++i)
            {
                out.SetValue(static_cast<Standard_Integer>(i + 1), kv.multiplicities[i]);
            }
            return out;
        }

        std::shared_ptr<const detail::Curve2DData> wrap_curve2d(const Handle(Geom2d_Curve) & c, std::string label)
        {
            return std::make_shared<detail::OcctCurve2DData>(c, std::move(label));
        }

        std::shared_ptr<const detail::Curve3DData> wrap_curve3d(const Handle(Geom_Curve) & c, std::string label)
        {
            return std::make_shared<detail::OcctCurve3DData>(c, std::move(label));
        }

        std::shared_ptr<const detail::SurfaceData> wrap_surface(const Handle(Geom_Surface) & s, std::string label)
        {
            return std::make_shared<detail::OcctSurfaceData>(s, std::move(label));
        }

    } // namespace

    BSplineCurve2D make_bspline_curve2d_from_definition(
        const std::vector<Point2> &poles,
        const KnotVector &kv,
        int degree,
        bool periodic,
        const std::optional<std::vector<double>> &weights)
    {
        if (poles.size() < 2)
        {
            throw core::InvalidArgumentError("BSplineCurve2D requires at least two poles");
        }
        if (!kv.valid_for_degree(degree))
        {
            throw core::InvalidArgumentError("Invalid knot vector for requested BSplineCurve2D degree");
        }
        if (weights.has_value() && weights->size() != poles.size())
        {
            throw core::InvalidArgumentError("Weight vector must match pole count");
        }

        try
        {
            const auto occ_poles = to_occ_points(poles);
            const auto occ_knots = to_occ_knots(kv);
            const auto occ_mults = to_occ_mults(kv);
            Handle(Geom2d_BSplineCurve) curve;
            if (weights.has_value())
            {
                const auto occ_weights = to_occ_weights(*weights);
                curve = new Geom2d_BSplineCurve(occ_poles, occ_weights, occ_knots, occ_mults, degree, periodic);
            }
            else
            {
                curve = new Geom2d_BSplineCurve(occ_poles, occ_knots, occ_mults, degree, periodic);
            }
            return BSplineCurve2D{wrap_curve2d(curve, "BSplineCurve2D")};
        }
        catch (const Standard_Failure &e)
        {
            throw core::KernelOperationError(e.GetMessageString());
        }
    }

    BSplineCurve2D fit_bspline_curve2d(
        const std::vector<Point2> &points,
        int min_degree,
        int max_degree,
        bool /*prefer_interpolation*/,
        std::string label)
    {
        if (points.size() < 2)
        {
            throw core::InvalidArgumentError("Fitted BSplineCurve2D requires at least two points");
        }
        if (min_degree < 1 || max_degree < min_degree)
        {
            throw core::InvalidArgumentError("Invalid BSplineCurve2D degree range");
        }
        try
        {
            const auto occ_pts = to_occ_points(points);
            Geom2dAPI_PointsToBSpline fit(occ_pts, min_degree, max_degree, GeomAbs_C2, 1.0e-3);
            return BSplineCurve2D{wrap_curve2d(fit.Curve(), std::move(label))};
        }
        catch (const Standard_Failure &e)
        {
            throw core::KernelOperationError(e.GetMessageString());
        }
    }

    BSplineCurve3D make_bspline_curve3d_from_definition(
        const std::vector<Point3> &poles,
        const KnotVector &kv,
        int degree,
        bool periodic,
        const std::optional<std::vector<double>> &weights)
    {
        if (poles.size() < 2)
        {
            throw core::InvalidArgumentError("BSplineCurve3D requires at least two poles");
        }
        if (!kv.valid_for_degree(degree))
        {
            throw core::InvalidArgumentError("Invalid knot vector for requested BSplineCurve3D degree");
        }
        if (weights.has_value() && weights->size() != poles.size())
        {
            throw core::InvalidArgumentError("Weight vector must match pole count");
        }

        try
        {
            const auto occ_poles = to_occ_points(poles);
            const auto occ_knots = to_occ_knots(kv);
            const auto occ_mults = to_occ_mults(kv);
            Handle(Geom_BSplineCurve) curve;
            if (weights.has_value())
            {
                const auto occ_weights = to_occ_weights(*weights);
                curve = new Geom_BSplineCurve(occ_poles, occ_weights, occ_knots, occ_mults, degree, periodic);
            }
            else
            {
                curve = new Geom_BSplineCurve(occ_poles, occ_knots, occ_mults, degree, periodic);
            }
            return BSplineCurve3D{wrap_curve3d(curve, "BSplineCurve3D")};
        }
        catch (const Standard_Failure &e)
        {
            throw core::KernelOperationError(e.GetMessageString());
        }
    }

    BSplineCurve3D fit_bspline_curve3d(
        const std::vector<Point3> &points,
        int min_degree,
        int max_degree,
        bool /*prefer_interpolation*/,
        std::string label)
    {
        if (points.size() < 2)
        {
            throw core::InvalidArgumentError("Fitted BSplineCurve3D requires at least two points");
        }
        if (min_degree < 1 || max_degree < min_degree)
        {
            throw core::InvalidArgumentError("Invalid BSplineCurve3D degree range");
        }
        try
        {
            const auto occ_pts = to_occ_points(points);
            GeomAPI_PointsToBSpline fit(occ_pts, min_degree, max_degree, GeomAbs_C2, 1.0e-3);
            return BSplineCurve3D{wrap_curve3d(fit.Curve(), std::move(label))};
        }
        catch (const Standard_Failure &e)
        {
            throw core::KernelOperationError(e.GetMessageString());
        }
    }

    Edge make_edge_from_curve(const Curve3D &curve, double)
    {
        if (curve.rep_handle() == nullptr)
        {
            throw core::TopologyError("Cannot build an edge from a null curve");
        }
        try
        {
            BRepBuilderAPI_MakeEdge mk(curve.rep_handle()->curve());
            return Edge{std::make_shared<detail::OcctShapeData>(mk.Edge(), "CurveEdge")};
        }
        catch (const Standard_Failure &e)
        {
            throw core::KernelOperationError(e.GetMessageString());
        }
    }

    BSplineSurface make_bspline_surface_from_definition(
        const ControlGrid<Point3> &poles,
        const KnotVector &u_knots,
        const KnotVector &v_knots,
        int u_degree,
        int v_degree,
        bool u_periodic,
        bool v_periodic,
        const std::optional<ControlGrid<double>> &weights)
    {
        if (poles.u_count() < 2 || poles.v_count() < 2)
        {
            throw core::InvalidArgumentError("BSpline surface requires at least a 2x2 control grid");
        }
        if (!u_knots.valid_for_degree(u_degree) || !v_knots.valid_for_degree(v_degree))
        {
            throw core::InvalidArgumentError("Invalid knot vector for requested BSpline surface degree");
        }
        if (weights.has_value())
        {
            if (weights->u_count() != poles.u_count() || weights->v_count() != poles.v_count())
            {
                throw core::InvalidArgumentError("Weight grid must match pole grid dimensions");
            }
        }

        try
        {
            const auto occ_poles = to_occ_points(poles);
            const auto occ_u_knots = to_occ_knots(u_knots);
            const auto occ_v_knots = to_occ_knots(v_knots);
            const auto occ_u_mults = to_occ_mults(u_knots);
            const auto occ_v_mults = to_occ_mults(v_knots);

            Handle(Geom_BSplineSurface) surf;
            if (weights.has_value())
            {
                const auto occ_weights = to_occ_weights(*weights);
                surf = new Geom_BSplineSurface(
                    occ_poles,
                    occ_weights,
                    occ_u_knots,
                    occ_v_knots,
                    occ_u_mults,
                    occ_v_mults,
                    u_degree,
                    v_degree,
                    u_periodic,
                    v_periodic);
            }
            else
            {
                surf = new Geom_BSplineSurface(
                    occ_poles,
                    occ_u_knots,
                    occ_v_knots,
                    occ_u_mults,
                    occ_v_mults,
                    u_degree,
                    v_degree,
                    u_periodic,
                    v_periodic);
            }
            return BSplineSurface{wrap_surface(surf, "BSplineSurface")};
        }
        catch (const Standard_Failure &e)
        {
            throw core::KernelOperationError(e.GetMessageString());
        }
    }

    BSplineSurface interpolate_bspline_surface(const ControlGrid<Point3> &points, int degree)
    {
        if (points.u_count() < 2 || points.v_count() < 2)
        {
            throw core::InvalidArgumentError("Interpolated BSpline surface requires at least a 2x2 point grid");
        }
        try
        {
            const auto occ_pts = to_occ_points(points);
            GeomAPI_PointsToBSplineSurface approx(occ_pts, 3, degree, GeomAbs_C2, 1.0e-3);
            return BSplineSurface{wrap_surface(approx.Surface(), "InterpolatedBSplineSurface")};
        }
        catch (const Standard_Failure &e)
        {
            throw core::KernelOperationError(e.GetMessageString());
        }
    }

    BSplineSurface approximate_bspline_surface(const ControlGrid<Point3> &points, int min_degree, int max_degree)
    {
        if (points.u_count() < 2 || points.v_count() < 2)
        {
            throw core::InvalidArgumentError("Approximated BSpline surface requires at least a 2x2 point grid");
        }
        if (min_degree < 1 || max_degree < min_degree)
        {
            throw core::InvalidArgumentError("Invalid BSpline approximation degree range");
        }
        try
        {
            const auto occ_pts = to_occ_points(points);
            GeomAPI_PointsToBSplineSurface approx(occ_pts, min_degree, max_degree, GeomAbs_C2, 1.0e-3);
            return BSplineSurface{wrap_surface(approx.Surface(), "ApproximatedBSplineSurface")};
        }
        catch (const Standard_Failure &e)
        {
            throw core::KernelOperationError(e.GetMessageString());
        }
    }

    Face make_face_from_surface(const Surface &surface, double tol)
    {
        if (surface.rep_handle() == nullptr)
        {
            throw core::TopologyError("Cannot build a face from a null surface");
        }
        try
        {
            BRepBuilderAPI_MakeFace mk(surface.rep_handle()->surface(), tol);
            return Face{std::make_shared<detail::OcctShapeData>(mk.Face(), "SurfaceFace")};
        }
        catch (const Standard_Failure &e)
        {
            throw core::KernelOperationError(e.GetMessageString());
        }
    }

} // namespace cad::kernel_occt
