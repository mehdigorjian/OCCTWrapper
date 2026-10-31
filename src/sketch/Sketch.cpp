#include "cad/sketch/Sketch.hpp"
#include "cad/ops/Boolean.hpp"
#include "cad/core/Exception.hpp"
#include "src/kernel_occt/OccBuilders.hpp"
#include "src/kernel_occt/ShapeData.hpp"

#include <TopAbs_ShapeEnum.hxx>
#include <TopExp_Explorer.hxx>
#include <TopoDS.hxx>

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

Sketch& Sketch::add(const Curve2D& closed_profile) {
    additions_.push_back(kernel_occt::make_face_from_curve2d(closed_profile, plane_, 1.0e-6));
    return *this;
}

Sketch& Sketch::subtract(const Curve2D& closed_profile) {
    subtractions_.push_back(kernel_occt::make_face_from_curve2d(closed_profile, plane_, 1.0e-6));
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
    if (current.is_face()) {
        return current.as_face();
    }

    // OCCT can return a one-face compound for a planar cut.
    if (current.kind() == ShapeKind::Compound) {
        const auto& shape = static_cast<const detail::OcctShapeData&>(*current.rep_handle()).shape_;
        TopExp_Explorer faces(shape, TopAbs_FACE);
        if (faces.More()) {
            TopoDS_Shape face = faces.Current();
            faces.Next();
            if (!faces.More()) {
                return Face{std::make_shared<detail::OcctShapeData>(face, "SketchFace")};
            }
        }
    }
    return current.as_face();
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

SketchBuilder& SketchBuilder::add(const Curve2D& closed_profile) {
    curve_additions_.push_back(closed_profile);
    return *this;
}

SketchBuilder& SketchBuilder::subtract(const Curve2D& closed_profile) {
    curve_subtractions_.push_back(closed_profile);
    return *this;
}

Sketch SketchBuilder::build() const {
    Sketch s{plane_};
    for (const auto& f : additions_) s.add(f);
    for (const auto& c : curve_additions_) s.add(c);
    for (const auto& f : subtractions_) s.subtract(f);
    for (const auto& c : curve_subtractions_) s.subtract(c);
    return s;
}

} // namespace cad
