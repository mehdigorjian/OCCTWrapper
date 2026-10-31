#include "cad/geometry/Curve2D.hpp"

#include <Geom2d_Curve.hxx>
#include <Standard_Failure.hxx>
#include <gp_Pnt2d.hxx>
#include <gp_Vec2d.hxx>

#include "cad/core/Exception.hpp"
#include "src/kernel_occt/CurveData.hpp"

namespace cad
{

    namespace
    {

        const Handle(Geom2d_Curve) & checked_curve(const Curve2D &c)
        {
            if (!c.rep_handle())
            {
                throw core::GeometryError("Curve2D is null");
            }
            return c.rep_handle()->curve();
        }

        Point2 to_point(const gp_Pnt2d &p)
        {
            return Point2{p.X(), p.Y()};
        }

        Vec2 to_vec(const gp_Vec2d &v)
        {
            return Vec2{v.X(), v.Y()};
        }

    } // namespace

    Curve2D::Curve2D() = default;
    Curve2D::Curve2D(std::shared_ptr<const detail::Curve2DData> rep) : rep_(std::move(rep)) {}
    Curve2D::~Curve2D() = default;

    bool Curve2D::is_null() const noexcept { return !rep_; }

    std::string Curve2D::debug_label() const
    {
        return rep_ ? rep_->label() : "NullCurve2D";
    }

    double Curve2D::first_parameter() const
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

    double Curve2D::last_parameter() const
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

    bool Curve2D::is_periodic() const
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

    bool Curve2D::is_closed() const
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

    Point2 Curve2D::eval(double u) const
    {
        try
        {
            gp_Pnt2d p;
            checked_curve(*this)->D0(u, p);
            return to_point(p);
        }
        catch (const Standard_Failure &e)
        {
            throw core::EvaluationError(e.GetMessageString());
        }
    }

    Vec2 Curve2D::d1(double u) const
    {
        try
        {
            gp_Pnt2d p;
            gp_Vec2d v;
            checked_curve(*this)->D1(u, p, v);
            return to_vec(v);
        }
        catch (const Standard_Failure &e)
        {
            throw core::EvaluationError(e.GetMessageString());
        }
    }

} // namespace cad
