#include "cad/healing/Healing.hpp"

#include <utility>
#include <memory>
#include <BRepBuilderAPI_Sewing.hxx>
#include <ShapeFix_Shape.hxx>
#include <Standard_Failure.hxx>
#include <TopoDS_Shape.hxx>

#include "cad/core/Exception.hpp"
#include "src/kernel_occt/ShapeData.hpp"

namespace cad::healing {
namespace {

const TopoDS_Shape& occ_shape(const Shape& shape) {
    if (shape.is_null()) {
        throw core::InvalidArgumentError("Healing operation received a null shape.");
    }
    return shape.rep_handle()->shape();
}

Shape wrap(TopoDS_Shape shape, std::string label) {
    if (shape.IsNull()) {
        throw core::KernelOperationError("OCCT returned a null shape during healing.");
    }
    return Shape{std::make_shared<detail::OcctShapeData>(std::move(shape), std::move(label))};
}

} // namespace

bool HealResult::improved() const noexcept {
    if (!before.ok() && after.ok()) {
        return true;
    }
    if (after.issues.size() < before.issues.size()) {
        return true;
    }
    if (after.tolerances.max < before.tolerances.max) {
        return true;
    }
    return false;
}

Shape sew(const Shape& shape, units::Length tolerance) {
    try {
        BRepBuilderAPI_Sewing sewing(tolerance.mm());
        sewing.Add(occ_shape(shape));
        sewing.Perform();
        return wrap(sewing.SewedShape(), "SewnShape");
    } catch (const Standard_Failure& e) {
        throw core::KernelOperationError(e.GetMessageString());
    }
}

Shape fix_shape(const Shape& shape, units::Length precision, units::Length min_tolerance, units::Length max_tolerance) {
    try {
        ShapeFix_Shape fixer(occ_shape(shape));
        fixer.SetPrecision(precision.mm());
        fixer.SetMinTolerance(min_tolerance.mm());
        fixer.SetMaxTolerance(max_tolerance.mm());
        fixer.Perform();
        return wrap(fixer.Shape(), "FixedShape");
    } catch (const Standard_Failure& e) {
        throw core::KernelOperationError(e.GetMessageString());
    }
}

HealResult heal(const Shape& shape, const HealOptions& options) {
    HealResult result;
    result.before = diagnostics::analyze(shape, options.analysis_options);

    Shape current = shape;

    if (options.run_sewing) {
        current = sew(current, options.sewing_tolerance);
        result.operations.push_back("sew");
    }

    if (options.run_shape_fix) {
        current = fix_shape(current, options.precision, options.min_tolerance, options.max_tolerance);
        result.operations.push_back("shape_fix");
    }

    result.shape = current;
    result.after = diagnostics::analyze(current, options.analysis_options);
    return result;
}

} // namespace cad::healing
