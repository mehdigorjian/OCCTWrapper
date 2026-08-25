#include "cad/ops/Boolean.hpp"
#include "cad/core/Exception.hpp"
#include "src/kernel_occt/ShapeData.hpp"

#include <BRepAlgoAPI_Common.hxx>
#include <BRepAlgoAPI_Cut.hxx>
#include <BRepAlgoAPI_Fuse.hxx>

namespace cad {
namespace {

Shape wrap_like(const TopoDS_Shape& s, const std::string& label) {
    return Shape{std::make_shared<detail::OcctShapeData>(s, label)};
}

} // namespace

Shape fuse(const Shape& a, const Shape& b) {
    if (a.is_null() || b.is_null()) {
        throw core::InvalidArgumentError("fuse() received a null shape.");
    }
    BRepAlgoAPI_Fuse op(static_cast<const detail::OcctShapeData&>(*a.rep_handle()).shape_, static_cast<const detail::OcctShapeData&>(*b.rep_handle()).shape_);
    op.Build();
    if (!op.IsDone()) throw core::KernelOperationError("OCCT fuse failed.");
    return wrap_like(op.Shape(), "Fuse");
}

Shape cut(const Shape& a, const Shape& b) {
    if (a.is_null() || b.is_null()) {
        throw core::InvalidArgumentError("cut() received a null shape.");
    }
    BRepAlgoAPI_Cut op(static_cast<const detail::OcctShapeData&>(*a.rep_handle()).shape_, static_cast<const detail::OcctShapeData&>(*b.rep_handle()).shape_);
    op.Build();
    if (!op.IsDone()) throw core::KernelOperationError("OCCT cut failed.");
    return wrap_like(op.Shape(), "Cut");
}

Shape common(const Shape& a, const Shape& b) {
    if (a.is_null() || b.is_null()) {
        throw core::InvalidArgumentError("common() received a null shape.");
    }
    BRepAlgoAPI_Common op(static_cast<const detail::OcctShapeData&>(*a.rep_handle()).shape_, static_cast<const detail::OcctShapeData&>(*b.rep_handle()).shape_);
    op.Build();
    if (!op.IsDone()) throw core::KernelOperationError("OCCT common failed.");
    return wrap_like(op.Shape(), "Common");
}

} // namespace cad
