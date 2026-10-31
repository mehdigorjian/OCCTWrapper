#include <cassert>
#include <cmath>

#include "cad/core/Exception.hpp"
#include "cad/math/QuantityExpression.hpp"
#include "cad/param/Document.hpp"
#include "cad/units/Units.hpp"

int main() {
    using namespace cad;
    using namespace cad::literals;

    param::Document doc;
    doc.set_variable("width", 80_mm);
    doc.set_variable("draft", 3_deg);
    doc.set_variable("scale", 2.0);

    auto width = LengthExpression::variable("width") / 2.0 + 5_mm;
    auto draft = AngleExpression::variable("draft") * 2.0;

    assert(std::abs(width.evaluate(doc.variables()).mm() - 45.0) < 1e-12);
    assert(std::abs(draft.evaluate(doc.variables()).deg() - 6.0) < 1e-12);

    bool rejected_wrong_dimension = false;
    try {
        (void)LengthExpression::variable("draft").evaluate(doc.variables());
    } catch (const core::EvaluationError&) {
        rejected_wrong_dimension = true;
    }
    assert(rejected_wrong_dimension);

    return 0;
}
