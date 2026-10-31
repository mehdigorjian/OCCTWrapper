#include "cad/ops/Feature.hpp"
#include "cad/core/Exception.hpp"
#include "src/kernel_occt/Conversions.hpp"
#include "src/kernel_occt/ShapeData.hpp"

#include <BRepFilletAPI_MakeFillet.hxx>
#include <BRepPrimAPI_MakePrism.hxx>
#include <BRepPrimAPI_MakeRevol.hxx>
#include <TopoDS.hxx>
#include <type_traits>

namespace cad {

Solid extrude(const Face& face, units::Length distance, const Vec3& direction) {
    if (face.is_null()) {
        throw core::InvalidArgumentError("extrude() received a null face.");
    }
    const double distance_mm = distance.mm();
    gp_Vec vec(direction.x() * distance_mm, direction.y() * distance_mm, direction.z() * distance_mm);
    const auto& s = static_cast<const detail::OcctShapeData&>(*face.rep_handle()).shape_;
    BRepPrimAPI_MakePrism op(s, vec, true, true);
    op.Build();
    if (!op.IsDone()) throw core::KernelOperationError("OCCT prism/extrude failed.");
    return Solid{std::make_shared<detail::OcctShapeData>(op.Shape(), "Extrude")};
}

Shape revolve(const Face& face, const Axis& axis, units::Angle angle) {
    if (face.is_null()) {
        throw core::InvalidArgumentError("revolve() received a null face.");
    }
    const auto& s = static_cast<const detail::OcctShapeData&>(*face.rep_handle()).shape_;
    BRepPrimAPI_MakeRevol op(s, detail::to_occt(axis), angle.rad(), true);
    op.Build();
    if (!op.IsDone()) throw core::KernelOperationError("OCCT revolve failed.");
    return Shape{std::make_shared<detail::OcctShapeData>(op.Shape(), "Revolve")};
}

Solid fillet(const Solid& solid, const EdgeList& edges, units::Length radius) {
    if (solid.is_null()) {
        throw core::InvalidArgumentError("fillet() received a null solid.");
    }
    auto mk = BRepFilletAPI_MakeFillet(TopoDS::Solid(static_cast<const detail::OcctShapeData&>(*solid.rep_handle()).shape_));
    for (const auto& e : edges) {
        if (e.is_null()) continue;
        mk.Add(radius.mm(), TopoDS::Edge(static_cast<const detail::OcctShapeData&>(*e.rep_handle()).shape_));
    }
    mk.Build();
    if (!mk.IsDone()) throw core::KernelOperationError("OCCT fillet failed.");
    return Solid{std::make_shared<detail::OcctShapeData>(mk.Shape(), "Fillet")};
}

Shape chamfer(const Shape&, const EdgeList&, units::Length) {
    throw core::NotImplementedError("chamfer() is declared for API completeness but not implemented yet.");
}

Shape shell(const Shape&, const FaceList&, units::Length) {
    throw core::NotImplementedError("shell() is declared for API completeness but not implemented yet.");
}

Shape loft(const std::vector<Wire>&, bool) {
    throw core::NotImplementedError("loft() is declared for API completeness but not implemented yet.");
}

std::string feature_name(const FeatureSpec& spec) {
    return std::visit(
        [](const auto& s) -> std::string {
            using T = std::decay_t<decltype(s)>;
            if constexpr (std::is_same_v<T, RectangleSpec>) return "Rectangle";
            if constexpr (std::is_same_v<T, CircleSpec>) return "Circle";
            if constexpr (std::is_same_v<T, ExtrudeSpec>) return "Extrude";
            if constexpr (std::is_same_v<T, RevolveSpec>) return "Revolve";
            if constexpr (std::is_same_v<T, FilletSpec>) return "Fillet";
            if constexpr (std::is_same_v<T, BooleanSpec>) return "Boolean";
            if constexpr (std::is_same_v<T, TransformSpec>) return "Transform";
            if constexpr (std::is_same_v<T, ChamferSpec>) return "Chamfer";
            if constexpr (std::is_same_v<T, ShellSpec>) return "Shell";
            if constexpr (std::is_same_v<T, LoftSpec>) return "Loft";
            return "Unknown";
        },
        spec);
}

} // namespace cad
