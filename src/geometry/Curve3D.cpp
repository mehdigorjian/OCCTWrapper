#include "cad/geometry/Curve3D.hpp"

#include <Geom_Curve.hxx>
#include <Standard_Failure.hxx>
#include <gp_Pnt.hxx>
#include <gp_Vec.hxx>

#include "cad/core/Exception.hpp"
#include "src/kernel_occt/CurveData.hpp"

namespace cad
{

    namespace
    {

        const Handle(Geom_Curve) & checked_curve(const Curve3D &c)
        {
            if (!c.rep_handle())
            {
                throw core::GeometryError("Curve3D is null");
            }
            return c.rep_handle()->curve();
        }

        Point3 to_point(const gp_Pnt &p)
        {
            return Point3{p.X(), p.Y(), p.Z()};
        }

        Vec3 to_vec(const gp_Vec &v)
        {
            return Vec3{v.X(), v.Y(), v.Z()};
        }

    } // namespace

    Curve3D::Curve3D() = default;
    Curve3D::Curve3D(std::shared_ptr<const detail::Curve3DData> rep) : rep_(std::move(rep)) {}
    Curve3D::~Curve3D() = default;

    bool Curve3D::is_null() const noexcept { return !rep_; }

    std::string Curve3D::debug_label() const
    {
        return rep_ ? rep_->label() : "NullCurve3D";
    }

    double Curve3D::first_parameter() const
    {
        try
        {
            return checked_curve(*this)->FirstParameter();
        }
        catch (const Standard_Failure &e)
        {
            throw core::EvaluationError(e.GetMessageString());
        }
    }

    double Curve3D::last_parameter() const
    {
        try
        {
            return checked_curve(*this)->LastParameter();
        }
        catch (const Standard_Failure &e)
        {
            throw core::EvaluationError(e.GetMessageString());
        }
    }

    bool Curve3D::is_periodic() const
    {
        try
        {
            return checked_curve(*this)->IsPeriodic();
        }
        catch (const Standard_Failure &e)
        {
            throw core::EvaluationError(e.GetMessageString());
        }
    }

    bool Curve3D::is_closed() const
    {
        try
        {
            return checked_curve(*this)->IsClosed();
        }
        catch (const Standard_Failure &e)
        {
            throw core::EvaluationError(e.GetMessageString());
        }
    }

    Point3 Curve3D::eval(double u) const
    {
        try
        {
            gp_Pnt p;
            checked_curve(*this)->D0(u, p);
            return to_point(p);
        }
        catch (const Standard_Failure &e)
        {
            throw core::EvaluationError(e.GetMessageString());
        }
    }

    Vec3 Curve3D::d1(double u) const
    {
        try
        {
            gp_Pnt p;
            gp_Vec v;
            checked_curve(*this)->D1(u, p, v);
            return to_vec(v);
        }
        catch (const Standard_Failure &e)
        {
            throw core::EvaluationError(e.GetMessageString());
        }
    }

    Vec3 Curve3D::d2(double u) const
    {
        try
        {
            gp_Pnt p;
            gp_Vec d1v;
            gp_Vec d2v;
            checked_curve(*this)->D2(u, p, d1v, d2v);
            return to_vec(d2v);
        }
        catch (const Standard_Failure &e)
        {
            throw core::EvaluationError(e.GetMessageString());
        }
    }

} // namespace cad
