#include "cad/math/Expression.hpp"
#include "cad/core/Exception.hpp"

#include <fmt/format.h>
#include <utility>
#include <type_traits>

namespace cad {

Expression::Expression() : root_(std::make_shared<Node>(Node{LiteralNode{0.0}})) {}
Expression::Expression(double value) : root_(std::make_shared<Node>(Node{LiteralNode{value}})) {}
Expression::Expression(NodePtr root) : root_(std::move(root)) {}

Expression Expression::literal(double value) {
    return Expression{value};
}

Expression Expression::variable(std::string name) {
    return Expression{std::make_shared<Node>(Node{VariableNode{std::move(name)}})};
}

bool Expression::is_valid() const noexcept {
    return static_cast<bool>(root_);
}

double Expression::evaluate(const VariableTable& vars) const {
    if (!root_) {
        throw core::EvaluationError("Attempted to evaluate an empty expression.");
    }
    return evaluate_node(root_, vars);
}

std::string Expression::to_string() const {
    if (!root_) return "<empty>";
    return to_string_node(root_);
}

Expression Expression::make_unary(UnaryOp op, Expression arg) {
    return Expression{std::make_shared<Node>(Node{UnaryNode{op, std::move(arg.root_)}})};
}

Expression Expression::make_binary(BinaryOp op, Expression lhs, Expression rhs) {
    return Expression{std::make_shared<Node>(Node{BinaryNode{op, std::move(lhs.root_), std::move(rhs.root_)}})};
}

double Expression::evaluate_node(const NodePtr& node, const VariableTable& vars) {
    return std::visit(
        [&](const auto& payload) -> double {
            using T = std::decay_t<decltype(payload)>;
            if constexpr (std::is_same_v<T, LiteralNode>) {
                return payload.value;
            } else if constexpr (std::is_same_v<T, VariableNode>) {
                auto it = vars.find(payload.name);
                if (it == vars.end()) {
                    throw core::EvaluationError(fmt::format("Unknown variable '{}'.", payload.name));
                }
                const auto* scalar = std::get_if<double>(&it->second);
                if (!scalar) {
                    throw core::EvaluationError(
                        fmt::format("Variable '{}' is not dimensionless.", payload.name));
                }
                return *scalar;
            } else if constexpr (std::is_same_v<T, UnaryNode>) {
                const double a = evaluate_node(payload.arg, vars);
                switch (payload.op) {
                    case UnaryOp::Negate: return -a;
                }
                throw core::EvaluationError("Unsupported unary expression op.");
            } else if constexpr (std::is_same_v<T, BinaryNode>) {
                const double a = evaluate_node(payload.lhs, vars);
                const double b = evaluate_node(payload.rhs, vars);
                switch (payload.op) {
                    case BinaryOp::Add: return a + b;
                    case BinaryOp::Subtract: return a - b;
                    case BinaryOp::Multiply: return a * b;
                    case BinaryOp::Divide:
                        if (b == 0.0) {
                            throw core::EvaluationError("Division by zero in parametric expression.");
                        }
                        return a / b;
                }
                throw core::EvaluationError("Unsupported binary expression op.");
            }
            throw core::EvaluationError("Unsupported expression node.");
        },
        node->data);
}

std::string Expression::to_string_node(const NodePtr& node) {
    return std::visit(
        [&](const auto& payload) -> std::string {
            using T = std::decay_t<decltype(payload)>;
            if constexpr (std::is_same_v<T, LiteralNode>) {
                return fmt::format("{}", payload.value);
            } else if constexpr (std::is_same_v<T, VariableNode>) {
                return fmt::format("${}", payload.name);
            } else if constexpr (std::is_same_v<T, UnaryNode>) {
                switch (payload.op) {
                    case UnaryOp::Negate:
                        return fmt::format("(-{})", to_string_node(payload.arg));
                }
                return "<unsupported-unary>";
            } else if constexpr (std::is_same_v<T, BinaryNode>) {
                const char* op = "?";
                switch (payload.op) {
                    case BinaryOp::Add: op = "+"; break;
                    case BinaryOp::Subtract: op = "-"; break;
                    case BinaryOp::Multiply: op = "*"; break;
                    case BinaryOp::Divide: op = "/"; break;
                }
                return fmt::format("({} {} {})", to_string_node(payload.lhs), op, to_string_node(payload.rhs));
            }
            return "<unsupported>";
        },
        node->data);
}

Expression operator+(Expression lhs, const Expression& rhs) {
    return Expression::make_binary(Expression::BinaryOp::Add, std::move(lhs), rhs);
}

Expression operator-(Expression lhs, const Expression& rhs) {
    return Expression::make_binary(Expression::BinaryOp::Subtract, std::move(lhs), rhs);
}

Expression operator*(Expression lhs, const Expression& rhs) {
    return Expression::make_binary(Expression::BinaryOp::Multiply, std::move(lhs), rhs);
}

Expression operator/(Expression lhs, const Expression& rhs) {
    return Expression::make_binary(Expression::BinaryOp::Divide, std::move(lhs), rhs);
}

Expression operator-(Expression expr) {
    return Expression::make_unary(Expression::UnaryOp::Negate, std::move(expr));
}

} // namespace cad
