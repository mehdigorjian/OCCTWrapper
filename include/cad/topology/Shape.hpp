#pragma once
#include <memory>
#include <string>
#include <vector>
#include "cad/geom/Transform.hpp"
#include "cad/math/Types.hpp"

namespace cad {
namespace detail {
struct ShapeData;
}

class Surface;
class Curve3D;

class Shape {
public:
    Shape();
    explicit Shape(std::shared_ptr<detail::ShapeData> rep);
    virtual ~Shape();

    bool is_null() const noexcept;
    std::string debug_label() const;
    Shape transformed(const Transform& t) const;

    const std::shared_ptr<detail::ShapeData>& rep_handle() const noexcept { return rep_; }

protected:
    std::shared_ptr<detail::ShapeData> rep_;
};

class Edge : public Shape {
public:
    Edge();
    explicit Edge(std::shared_ptr<detail::ShapeData> rep);

    static Edge from_curve(const Curve3D& curve, double tol = 1e-6);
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

    static Face from_surface(const Surface& surface, double tol = 1e-6);
    static Face from_surface_and_trims(
        const Surface& surface,
        const std::vector<Wire>& trims,
        double tol = 1e-6
    );

    [[nodiscard]] double area() const;
    Face at(const Point3& p) const;
};

class Solid : public Shape {
public:
    Solid();
    explicit Solid(std::shared_ptr<detail::ShapeData> rep);
};

using EdgeList = std::vector<Edge>;
using FaceList = std::vector<Face>;

} // namespace cad
