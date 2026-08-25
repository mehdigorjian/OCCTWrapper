#include "cad/sketch/Sketch.hpp"
#include "cad/ops/Boolean.hpp"
#include "cad/core/Exception.hpp"

namespace cad {

Sketch::Sketch(Plane plane) : plane_(std::move(plane)) {}

Sketch& Sketch::add(const Face& face) {
    additions_.push_back(face);
    return *this;
}

Sketch& Sketch::subtract(const Face& face) {
    subtractions_.push_back(face);
    return *this;
}

Face Sketch::build_face() const {
    if (additions_.empty()) {
        throw core::InvalidArgumentError("Sketch::build_face requires at least one added profile.");
    }

    Shape current = additions_.front();
    for (std::size_t i = 1; i < additions_.size(); ++i) {
        current = fuse(current, additions_[i]);
    }
    for (const auto& hole : subtractions_) {
        current = cut(current, hole);
    }
    return Face{current.rep_handle()};
}

SketchBuilder& SketchBuilder::on(const Plane& plane) {
    plane_ = plane;
    return *this;
}

SketchBuilder& SketchBuilder::add(const Face& face) {
    additions_.push_back(face);
    return *this;
}

SketchBuilder& SketchBuilder::subtract(const Face& face) {
    subtractions_.push_back(face);
    return *this;
}

Sketch SketchBuilder::build() const {
    Sketch s{plane_};
    for (const auto& f : additions_) s.add(f);
    for (const auto& f : subtractions_) s.subtract(f);
    return s;
}

} // namespace cad
