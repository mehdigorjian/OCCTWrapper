#include <cassert>

#include "cad/core/Exception.hpp"
#include "cad/ops/Parameters.hpp"
#include "cad/param/Document.hpp"
#include "cad/param/Evaluator.hpp"

int main() {
    using namespace cad;
    using namespace cad::param;

    Document doc;
    const auto a = doc.add_node(FeatureNode{.name = "a", .spec = TransformSpec{}});
    const auto b = doc.add_node(FeatureNode{.name = "b", .inputs = {a}, .spec = TransformSpec{}});
    const auto c = doc.add_node(FeatureNode{.name = "c", .inputs = {b}, .spec = TransformSpec{}});

    // Simulate cached nodes, then verify upstream edits invalidate all descendants.
    doc.cache_output(a, Shape{});
    doc.cache_output(b, Shape{});
    doc.cache_output(c, Shape{});
    assert(!doc.node(a).dirty && !doc.node(b).dirty && !doc.node(c).dirty);

    doc.update_spec(a, TransformSpec{});
    assert(doc.node(a).dirty);
    assert(doc.node(b).dirty);
    assert(doc.node(c).dirty);
    assert(!doc.node(a).cached_output.has_value());
    assert(!doc.node(b).cached_output.has_value());
    assert(!doc.node(c).cached_output.has_value());

    // Build A <- B <- C <- A and ensure the evaluator diagnoses it rather
    // than recursing indefinitely.
    doc.set_inputs(a, {c});
    Evaluator evaluator;
    bool caught_cycle = false;
    try {
        (void)evaluator.evaluate(doc, a);
    } catch (const core::EvaluationError&) {
        caught_cycle = true;
    }
    assert(caught_cycle);
    return 0;
}
