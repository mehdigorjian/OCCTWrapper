#pragma once
#include <memory>
#include <string>
#include <vector>
#include "cad/geom/Transform.hpp"
#include "cad/math/Types.hpp"
#include "cad/units/Units.hpp"

namespace cad {
namespace detail {
struct ShapeData;
}

class Surface;
class Curve3D;
class Edge;
class Wire;
class Face;
class Solid;

enum class ShapeKind {
    Null,
    Vertex,
    Edge,
    Wire,
    Face,
    Shell,
    Solid,
    CompSolid,
    Compound,
    Unknown
};

class Shape {
public:
    Shape();
    explicit Shape(std::shared_ptr<detail::ShapeData> rep);
    virtual ~Shape();

    [[nodiscard]] bool is_null() const noexcept;
    [[nodiscard]] std::string debug_label() const;
    [[nodiscard]] ShapeKind kind() const noexcept;

    [[nodiscard]] bool is_edge() const noexcept { return kind() == ShapeKind::Edge; }
    [[nodiscard]] bool is_wire() const noexcept { return kind() == ShapeKind::Wire; }
    [[nodiscard]] bool is_face() const noexcept { return kind() == ShapeKind::Face; }
    [[nodiscard]] bool is_solid() const noexcept { return kind() == ShapeKind::Solid; }

    /// Checked topology casts. They throw TopologyError on type mismatch.
    [[nodiscard]] Edge as_edge() const;
    [[nodiscard]] Wire as_wire() const;
    [[nodiscard]] Face as_face() const;
    [[nodiscard]] Solid as_solid() const;

    [[nodiscard]] Shape transformed(const Transform& t) const;

    // Advanced escape hatch used by cadpp implementation modules. Applications
    // should prefer the typed public API instead of depending on this handle.
    [[nodiscard]] const std::shared_ptr<detail::ShapeData>& rep_handle() const noexcept { return rep_; }

protected:
    std::shared_ptr<detail::ShapeData> rep_;
};

class Edge : public Shape {
public:
    Edge();
    explicit Edge(std::shared_ptr<detail::ShapeData> rep);

    static Edge from_curve(
        const Curve3D& curve,
        units::Length tolerance = units::Length::from_mm(1e-6)
    );
};

class Wire : public Shape {
public:
    Wire();
    explicit Wire(std::shared_ptr<detail::ShapeData> rep);
};

class Face : public Shape {
public:
    Face();
    explicit Face(std::shared_ptr<detail::ShapeData> rep);

    static Face from_surface(
        const Surface& surface,
        units::Length tolerance = units::Length::from_mm(1e-6)
    );
    static Face from_surface_and_trims(
        const Surface& surface,
        const std::vector<Wire>& trims,
        units::Length tolerance = units::Length::from_mm(1e-6)
    );

    [[nodiscard]] double area() const;
    [[nodiscard]] Face at(const Point3& p) const;
};

class Solid : public Shape {
public:
    Solid();
    explicit Solid(std::shared_ptr<detail::ShapeData> rep);
};

using EdgeList = std::vector<Edge>;
using FaceList = std::vector<Face>;

} // namespace cad
