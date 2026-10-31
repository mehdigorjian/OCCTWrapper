#include "cad/topology/Shape.hpp"

#include <BRepBuilderAPI_Transform.hxx>
#include <BRepGProp.hxx>
#include <GProp_GProps.hxx>

#include "cad/core/Exception.hpp"
#include "cad/geometry/Curve3D.hpp"
#include "cad/geometry/Surface.hpp"
#include "cad/kernel_occt/OccBuilders.hpp"
#include "src/kernel_occt/Conversions.hpp"
#include "src/kernel_occt/ShapeData.hpp"

namespace cad
{

    Shape::Shape() = default;
    Shape::~Shape() = default;

    Shape::Shape(std::shared_ptr<detail::ShapeData> rep) : rep_(std::move(rep)) {}

    bool Shape::is_null() const noexcept { return !rep_; }

    std::string Shape::debug_label() const
    {
        return rep_ ? rep_->label() : "NullShape";
    }

    Shape Shape::transformed(const Transform &t) const
    {
        if (!rep_)
            return {};
        BRepBuilderAPI_Transform xform(rep_->shape(), detail::to_occt(t), true);
        return Shape{rep_->transformed(xform.Shape())};
    }

    Edge::Edge() = default;
    Edge::Edge(std::shared_ptr<detail::ShapeData> rep) : Shape(std::move(rep)) {}

    Edge Edge::from_curve(const Curve3D &curve, double tol)
    {
        return kernel_occt::make_edge_from_curve(curve, tol);
    }

    Wire::Wire() = default;
    Wire::Wire(std::shared_ptr<detail::ShapeData> rep) : Shape(std::move(rep)) {}

    Face::Face() = default;
    Face::Face(std::shared_ptr<detail::ShapeData> rep) : Shape(std::move(rep)) {}

    Face Face::from_surface(const Surface &surface, double tol)
    {
        return kernel_occt::make_face_from_surface(surface, tol);
    }

    Face Face::from_surface_and_trims(const Surface &surface, const std::vector<Wire> &trims, double tol)
    {
        return surface.make_trimmed_face(trims, tol);
    }

    double Face::area() const
    {
        if (!rep_)
        {
            throw core::TopologyError("Cannot compute area of a null face");
        }
        GProp_GProps props;
        BRepGProp::SurfaceProperties(rep_->shape(), props);
        return props.Mass();
    }

    Face Face::at(const Point3 &p) const
    {
        Shape moved = this->transformed(Transform::translation(p));
        return Face{moved.rep_handle()};
    }

    Solid::Solid() = default;
    Solid::Solid(std::shared_ptr<detail::ShapeData> rep) : Shape(std::move(rep)) {}

} // namespace cad
