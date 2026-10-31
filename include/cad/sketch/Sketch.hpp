#pragma once
#include <vector>
#include "cad/geom/Plane.hpp"
#include "cad/geometry/Curve2D.hpp"
#include "cad/topology/Shape.hpp"

namespace cad {

/// Lightweight planar sketch/profile collector.
///
/// Face-based profiles remain supported for backwards compatibility, while
/// closed Curve2D objects can now be added directly and are lifted onto the
/// sketch Plane only when they enter BREP topology.
class Sketch {
public:
    explicit Sketch(Plane plane = Plane::XY());

    Sketch& add(const Face& face);
    Sketch& subtract(const Face& face);
    Sketch& add(const Curve2D& closed_profile);
    Sketch& subtract(const Curve2D& closed_profile);

    const Plane& plane() const noexcept { return plane_; }
    const std::vector<Face>& additions() const noexcept { return additions_; }
    const std::vector<Face>& subtractions() const noexcept { return subtractions_; }

    Face build_face() const;

private:
    Plane plane_;
    std::vector<Face> additions_;
    std::vector<Face> subtractions_;
};

class SketchBuilder {
public:
    SketchBuilder& on(const Plane& plane);
    SketchBuilder& add(const Face& face);
    SketchBuilder& subtract(const Face& face);
    SketchBuilder& add(const Curve2D& closed_profile);
    SketchBuilder& subtract(const Curve2D& closed_profile);

    Sketch build() const;

private:
    Plane plane_{Plane::XY()};
    std::vector<Face> additions_;
    std::vector<Face> subtractions_;
    std::vector<Curve2D> curve_additions_;
    std::vector<Curve2D> curve_subtractions_;
};

} // namespace cad
