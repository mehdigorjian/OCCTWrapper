#include "cad/geometry/Surface.hpp"

#include <GeomLProp_SLProps.hxx>
#include <Standard_Failure.hxx>

#include "cad/core/Exception.hpp"
#include "src/kernel_occt/OccBuilders.hpp"
#include "src/kernel_occt/SurfaceData.hpp"

namespace cad {

namespace {

const Handle(Geom_Surface)& checked_surface(const Surface& s) {
    if (!s.rep_handle()) {
        throw core::GeometryError("Surface is null");
    }
    return s.rep_handle()->surface();
}

Point3 to_point(const gp_Pnt& p) {
    return Point3{p.X(), p.Y(), p.Z()};
}

Vec3 to_vec(const gp_Vec& v) {
    return Vec3{v.X(), v.Y(), v.Z()};
}

} // namespace

Surface::Surface() = default;
Surface::Surface(std::shared_ptr<const detail::SurfaceData> rep) : rep_(std::move(rep)) {}
Surface::~Surface() = default;

bool Surface::is_null() const noexcept { return !rep_; }

std::string Surface::debug_label() const {
    return rep_ ? rep_->label() : "NullSurface";
}

Point3 Surface::eval(double u, double v) const {
    try {
        gp_Pnt p;
        checked_surface(*this)->D0(u, v, p);
        return to_point(p);
    } catch (const Standard_Failure& e) {
        throw core::EvaluationError(e.GetMessageString());
    }
}

Vec3 Surface::du(double u, double v) const {
    try {
        gp_Pnt p;
        gp_Vec duv;
        gp_Vec dvv;
        checked_surface(*this)->D1(u, v, p, duv, dvv);
        return to_vec(duv);
    } catch (const Standard_Failure& e) {
        throw core::EvaluationError(e.GetMessageString());
    }
}

Vec3 Surface::dv(double u, double v) const {
    try {
        gp_Pnt p;
        gp_Vec duv;
        gp_Vec dvv;
        checked_surface(*this)->D1(u, v, p, duv, dvv);
        return to_vec(dvv);
    } catch (const Standard_Failure& e) {
        throw core::EvaluationError(e.GetMessageString());
    }
}

Vec3 Surface::normal(double u, double v) const {
    try {
        GeomLProp_SLProps props(checked_surface(*this), u, v, 1, 1e-9);
        if (!props.IsNormalDefined()) {
            throw core::EvaluationError("Surface normal is undefined at the requested parameter");
        }
        const gp_Dir n = props.Normal();
        return Vec3{n.X(), n.Y(), n.Z()};
    } catch (const Standard_Failure& e) {
        throw core::EvaluationError(e.GetMessageString());
    }
}

Face Surface::make_face() const {
    return make_face(units::Length::from_mm(1e-6));
}

Face Surface::make_face(units::Length tolerance) const {
    return kernel_occt::make_face_from_surface(*this, tolerance.mm());
}

Face Surface::make_trimmed_face(const std::vector<Wire>&, units::Length) const {
    throw core::NotImplementedError("Trimmed surface faces are not implemented yet in this scaffold");
}

} // namespace cad
