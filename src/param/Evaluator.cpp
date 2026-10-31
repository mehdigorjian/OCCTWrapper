#include "cad/param/Evaluator.hpp"

#include "cad/core/Exception.hpp"
#include "cad/core/Logger.hpp"
#include "cad/ops/Boolean.hpp"
#include "cad/ops/Feature.hpp"
#include "cad/select/Query.hpp"
#include "cad/topology/Primitives.hpp"

#include <fmt/format.h>
#include <utility>
#include <type_traits>

namespace cad::param {
namespace {

cad::Face as_face(const cad::Shape& s) {
    if (s.is_null()) {
        throw cad::core::EvaluationError("Expected face input but found null shape.");
    }
    try {
        return s.as_face();
    } catch (const cad::core::TopologyError&) {
        throw cad::core::EvaluationError("Expected face input but received different topology.");
    }
}

cad::Solid as_solid(const cad::Shape& s) {
    if (s.is_null()) {
        throw cad::core::EvaluationError("Expected solid input but found null shape.");
    }
    try {
        return s.as_solid();
    } catch (const cad::core::TopologyError&) {
        throw cad::core::EvaluationError("Expected solid input but received different topology.");
    }
}

cad::units::Length eval(const cad::LengthExpression& expr, const cad::VariableTable& vars) {
    return expr.evaluate(vars);
}

cad::units::Angle eval(const cad::AngleExpression& expr, const cad::VariableTable& vars) {
    return expr.evaluate(vars);
}

cad::Shape eval_spec(Document& doc, const FeatureNode& node, const std::vector<cad::Shape>& inputs) {
    const auto& vars = doc.variables();

    return std::visit(
        [&](const auto& spec) -> cad::Shape {
            using T = std::decay_t<decltype(spec)>;

            if constexpr (std::is_same_v<T, cad::RectangleSpec>) {
                return cad::rectangle(eval(spec.width, vars), eval(spec.height, vars), spec.plane.moved(spec.center));
            } else if constexpr (std::is_same_v<T, cad::CircleSpec>) {
                return cad::circle(eval(spec.radius, vars), spec.plane.moved(spec.center));
            } else if constexpr (std::is_same_v<T, cad::ExtrudeSpec>) {
                if (inputs.size() != 1) {
                    throw cad::core::EvaluationError("ExtrudeSpec expects exactly one face input.");
                }
                return cad::extrude(as_face(inputs[0]), eval(spec.distance, vars), spec.direction);
            } else if constexpr (std::is_same_v<T, cad::RevolveSpec>) {
                if (inputs.size() != 1) {
                    throw cad::core::EvaluationError("RevolveSpec expects exactly one face input.");
                }
                return cad::revolve(as_face(inputs[0]), spec.axis, eval(spec.angle, vars));
            } else if constexpr (std::is_same_v<T, cad::FilletSpec>) {
                if (inputs.size() != 1) {
                    throw cad::core::EvaluationError("FilletSpec expects exactly one solid input.");
                }
                const cad::Solid solid = as_solid(inputs[0]);
                cad::EdgeList edges;
                switch (spec.selector) {
                    case cad::EdgeSelectorKind::AllEdges:
                        edges = cad::select::edges(solid);
                        break;
                    case cad::EdgeSelectorKind::ParallelToAxis:
                        edges = cad::select::parallel_to(cad::select::edges(solid), spec.axis, spec.angular_tolerance);
                        break;
                }
                return cad::fillet(solid, edges, eval(spec.radius, vars));
            } else if constexpr (std::is_same_v<T, cad::BooleanSpec>) {
                if (inputs.size() != 2) {
                    throw cad::core::EvaluationError("BooleanSpec expects exactly two input shapes.");
                }
                switch (spec.op) {
                    case cad::BooleanOp::Fuse: return cad::fuse(inputs[0], inputs[1]);
                    case cad::BooleanOp::Cut: return cad::cut(inputs[0], inputs[1]);
                    case cad::BooleanOp::Common: return cad::common(inputs[0], inputs[1]);
                }
                throw cad::core::EvaluationError("Unknown BooleanSpec operation.");
            } else if constexpr (std::is_same_v<T, cad::TransformSpec>) {
                if (inputs.size() != 1) {
                    throw cad::core::EvaluationError("TransformSpec expects exactly one input shape.");
                }
                return inputs[0].transformed(spec.transform);
            } else if constexpr (std::is_same_v<T, cad::ChamferSpec>) {
                throw cad::core::NotImplementedError("ChamferSpec is declared in the API but not implemented yet.");
            } else if constexpr (std::is_same_v<T, cad::ShellSpec>) {
                throw cad::core::NotImplementedError("ShellSpec is declared in the API but not implemented yet.");
            } else if constexpr (std::is_same_v<T, cad::LoftSpec>) {
                throw cad::core::NotImplementedError("LoftSpec is declared in the API but not implemented yet.");
            } else {
                throw cad::core::EvaluationError("Unknown feature spec in evaluator.");
            }
        },
        node.spec);
}

} // namespace

cad::Shape Evaluator::evaluate(Document& doc, NodeId id) const {
    std::unordered_set<NodeId> active;
    std::vector<NodeId> stack;
    return evaluate_impl(doc, id, active, stack);
}

cad::Shape Evaluator::evaluate_root(Document& doc) const {
    const auto rid = doc.root();
    if (!rid.has_value()) {
        throw cad::core::EvaluationError("Document has no root node.");
    }
    return evaluate(doc, *rid);
}

cad::Shape Evaluator::evaluate_impl(
    Document& doc,
    NodeId id,
    std::unordered_set<NodeId>& active,
    std::vector<NodeId>& stack
) const {
    auto& n = doc.node(id);
    if (!n.dirty && n.cached_output.has_value()) {
        return *n.cached_output;
    }

    if (!active.insert(id).second) {
        std::string cycle;
        bool recording = false;
        for (const auto node_id : stack) {
            if (node_id == id) recording = true;
            if (recording) {
                if (!cycle.empty()) cycle += " -> ";
                cycle += std::to_string(node_id);
            }
        }
        if (!cycle.empty()) cycle += " -> ";
        cycle += std::to_string(id);
        throw cad::core::EvaluationError(fmt::format("Parametric dependency cycle detected: {}", cycle));
    }

    stack.push_back(id);
    try {
        auto out = evaluate_node(doc, n, active, stack);
        doc.cache_output(id, out);
        stack.pop_back();
        active.erase(id);
        return out;
    } catch (...) {
        stack.pop_back();
        active.erase(id);
        throw;
    }
}

cad::Shape Evaluator::evaluate_node(
    Document& doc,
    FeatureNode& node,
    std::unordered_set<NodeId>& active,
    std::vector<NodeId>& stack
) const {
    auto log = cad::core::Logger::get();
    log->debug("Evaluating node {} ({})", node.id, cad::feature_name(node.spec));

    const auto inputs = evaluate_inputs(doc, node.inputs, active, stack);
    return eval_spec(doc, node, inputs);
}

std::vector<cad::Shape> Evaluator::evaluate_inputs(
    Document& doc,
    const std::vector<NodeId>& ids,
    std::unordered_set<NodeId>& active,
    std::vector<NodeId>& stack
) const {
    std::vector<cad::Shape> out;
    out.reserve(ids.size());
    for (const auto id : ids) {
        out.push_back(evaluate_impl(doc, id, active, stack));
    }
    return out;
}

} // namespace cad::param
