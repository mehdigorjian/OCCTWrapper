#pragma once
#include <vector>
#include "cad/geom/Plane.hpp"
#include "cad/topology/Shape.hpp"

namespace cad {

class Sketch {
public:
    explicit Sketch(Plane plane = Plane::XY());

    Sketch& add(const Face& face);
    Sketch& subtract(const Face& face);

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

    Sketch build() const;

private:
    Plane plane_{Plane::XY()};
    std::vector<Face> additions_;
    std::vector<Face> subtractions_;
};

} // namespace cad
