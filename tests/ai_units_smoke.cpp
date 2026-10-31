#include <cassert>
#include <cmath>
#include <variant>

#include "cad/ai/Interpreter.hpp"
#include "cad/ai/PromptSchema.hpp"
#include "cad/ops/Parameters.hpp"

int main() {
    using namespace cad;
    using namespace cad::ai;

    DesignProgram program;
    program.variables = {
        {"w", {"2 cm"}},
        {"draft", {"3 deg"}}
    };
    program.commands.push_back(MakeRectangle{
        .id = "profile",
        .width = ScalarArg{"$w"},
        .height = ScalarArg{"1 in"},
        .plane = "XY"
    });

    Interpreter interpreter;
    auto doc = interpreter.to_document(program);
    const auto root = doc.root();
    assert(root.has_value());

    const auto& spec = std::get<RectangleSpec>(doc.node(*root).spec);
    assert(std::abs(spec.width.evaluate(doc.variables()).mm() - 20.0) < 1.0e-12);
    assert(std::abs(spec.height.evaluate(doc.variables()).mm() - 25.4) < 1.0e-12);
    assert(std::abs(doc.angle_variable("draft").deg() - 3.0) < 1.0e-12);

    // External length fields require explicit units for literals.
    DesignProgram invalid;
    invalid.commands.push_back(MakeCircle{
        .id = "circle",
        .radius = ScalarArg{"10"},
        .plane = "XY"
    });
    bool rejected_unitless_length = false;
    try {
        (void)interpreter.to_document(invalid);
    } catch (const core::InvalidArgumentError&) {
        rejected_unitless_length = true;
    }
    assert(rejected_unitless_length);
    return 0;
}
