#include "cad/topology/Shape.hpp"

#include <BRepBuilderAPI_Transform.hxx>
#include <BRepGProp.hxx>
#include <GProp_GProps.hxx>
#include <TopAbs_ShapeEnum.hxx>
#include <TopLoc_Location.hxx>

#include "cad/core/Exception.hpp"
#include "cad/geometry/Curve3D.hpp"
#include "cad/geometry/Surface.hpp"
#include "src/kernel_occt/OccBuilders.hpp"
#include "src/kernel_occt/Conversions.hpp"
#include "src/kernel_occt/ShapeData.hpp"

namespace cad {
namespace {

ShapeKind to_kind(TopAbs_ShapeEnum type) noexcept {
    switch (type) {
        case TopAbs_VERTEX: return ShapeKind::Vertex;
        case TopAbs_EDGE: return ShapeKind::Edge;
        case TopAbs_WIRE: return ShapeKind::Wire;
        case TopAbs_FACE: return ShapeKind::Face;
        case TopAbs_SHELL: return ShapeKind::Shell;
        case TopAbs_SOLID: return ShapeKind::Solid;
        case TopAbs_COMPSOLID: return ShapeKind::CompSolid;
        case TopAbs_COMPOUND: return ShapeKind::Compound;
        case TopAbs_SHAPE: return ShapeKind::Unknown;
    }
    return ShapeKind::Unknown;
}

void require_kind(const std::shared_ptr<detail::ShapeData>& rep, ShapeKind expected, const char* name) {
    if (!rep) return; // typed null values remain valid null handles
    const auto actual = to_kind(rep->shape().ShapeType());
    if (actual != expected) {
        throw core::TopologyError(std::string{name} + " constructed from incompatible topology.");
    }
}

} // namespace

Shape::Shape() = default;
Shape::~Shape() = default;

Shape::Shape(std::shared_ptr<detail::ShapeData> rep) : rep_(std::move(rep)) {}

bool Shape::is_null() const noexcept { return !rep_ || rep_->shape().IsNull(); }

std::string Shape::debug_label() const {
    return rep_ ? rep_->label() : "NullShape";
}

ShapeKind Shape::kind() const noexcept {
    if (!rep_ || rep_->shape().IsNull()) return ShapeKind::Null;
    return to_kind(rep_->shape().ShapeType());
}

Edge Shape::as_edge() const {
    if (!is_edge()) throw core::TopologyError("Shape is not an Edge.");
    return Edge{rep_};
}

Wire Shape::as_wire() const {
    if (!is_wire()) throw core::TopologyError("Shape is not a Wire.");
    return Wire{rep_};
}

Face Shape::as_face() const {
    if (!is_face()) throw core::TopologyError("Shape is not a Face.");
    return Face{rep_};
}

Solid Shape::as_solid() const {
    if (!is_solid()) throw core::TopologyError("Shape is not a Solid.");
    return Solid{rep_};
}

Shape Shape::transformed(const Transform& t) const {
    if (is_null()) return {};
    BRepBuilderAPI_Transform xform(rep_->shape(), detail::to_occt(t), true);
    return Shape{rep_->transformed(xform.Shape())};
}

Edge::Edge() = default;
Edge::Edge(std::shared_ptr<detail::ShapeData> rep) : Shape(std::move(rep)) {
    require_kind(rep_, ShapeKind::Edge, "Edge");
}

Edge Edge::from_curve(const Curve3D& curve, units::Length tolerance) {
    return kernel_occt::make_edge_from_curve(curve, tolerance.mm());
}

Wire::Wire() = default;
Wire::Wire(std::shared_ptr<detail::ShapeData> rep) : Shape(std::move(rep)) {
    require_kind(rep_, ShapeKind::Wire, "Wire");
}

Face::Face() = default;
Face::Face(std::shared_ptr<detail::ShapeData> rep) : Shape(std::move(rep)) {
    require_kind(rep_, ShapeKind::Face, "Face");
}

Face Face::from_surface(const Surface& surface, units::Length tolerance) {
    return kernel_occt::make_face_from_surface(surface, tolerance.mm());
}

Face Face::from_surface_and_trims(
    const Surface& surface,
    const std::vector<Wire>& trims,
    units::Length tolerance
) {
    return surface.make_trimmed_face(trims, tolerance);
}

double Face::area() const {
    if (is_null()) {
        throw core::TopologyError("Cannot compute area of a null face");
    }
    GProp_GProps props;
    BRepGProp::SurfaceProperties(rep_->shape(), props);
    return props.Mass();
}

Face Face::at(const Point3& p) const {
    if (is_null()) {
        throw core::TopologyError("Cannot translate a null face");
    }
    TopoDS_Shape moved = rep_->shape();
    moved.Move(TopLoc_Location(detail::to_occt(Transform::translation(Vec3{p.x(), p.y(), p.z()}))));
    return Face{std::make_shared<detail::OcctShapeData>(moved, debug_label())};
}

Solid::Solid() = default;
Solid::Solid(std::shared_ptr<detail::ShapeData> rep) : Shape(std::move(rep)) {
    require_kind(rep_, ShapeKind::Solid, "Solid");
}

} // namespace cad
