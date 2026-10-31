#include "cad/core/Logger.hpp"
#include "cad/geom/Plane.hpp"
#include "cad/io/StepIO.hpp"
#include "cad/ops/Parameters.hpp"
#include "cad/param/Document.hpp"
#include "cad/param/Evaluator.hpp"
#include "cad/units/Units.hpp"

int main() {
    using namespace cad;
    using namespace cad::literals;

    core::Logger::set_level_info();

    param::Document doc;
    doc.set_variable("width", 80_mm);
    doc.set_variable("height", 50_mm);
    doc.set_variable("thickness", 10_mm);

    const auto profile = doc.add_node(param::FeatureNode{
        .name = "profile",
        .spec = RectangleSpec{
            .width = LengthExpression::variable("width"),
            .height = LengthExpression::variable("height"),
            .plane = Plane::XY(),
            .center = {0.0, 0.0, 0.0}
        }
    });

    const auto solid = doc.add_node(param::FeatureNode{
        .name = "solid",
        .inputs = {profile},
        .spec = ExtrudeSpec{
            .distance = LengthExpression::variable("thickness"),
            .direction = {0.0, 0.0, 1.0}
        }
    });

    doc.set_root(solid);

    param::Evaluator evaluator;
    Shape out = evaluator.evaluate_root(doc);

    io::write_step(out, "parametric_bracket.step");
    core::Logger::get()->info("Generated parametric_bracket.step");
    return 0;
}
