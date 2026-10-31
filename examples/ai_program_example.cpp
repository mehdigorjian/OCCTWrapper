#include "cad/ai/Interpreter.hpp"
#include "cad/core/Logger.hpp"
#include "cad/io/StepIO.hpp"
#include "cad/param/Evaluator.hpp"

int main() {
    using namespace cad;

    ai::DesignProgram program;
    program.user_prompt = "Make a rectangular plate and extrude it.";
    program.variables = {
        {"width", {"80 mm"}},
        {"height", {"5 cm"}},
        {"thickness", {"10 mm"}}
    };
    program.commands = {
        ai::MakeRectangle{
            .id = "profile",
            .width = {"$width"},
            .height = {"$height"},
            .center = {0.0, 0.0, 0.0},
            .plane = "XY"
        },
        ai::Extrude{
            .id = "solid",
            .profile_ref = "profile",
            .distance = {"$thickness"},
            .direction = {0.0, 0.0, 1.0}
        }
    };

    core::Logger::set_level_info();
    core::Logger::get()->info("AI program:\n{}", ai::to_debug_json(program));

    ai::Interpreter interpreter;
    auto doc = interpreter.to_document(program);

    param::Evaluator evaluator;
    auto shape = evaluator.evaluate_root(doc);

    io::write_step(shape, "ai_program.step");
    core::Logger::get()->info("Generated ai_program.step");
    return 0;
}
