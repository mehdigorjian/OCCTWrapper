#pragma once

#include <memory>
#include <string>
#include <type_traits>
#include <utility>
#include <variant>

#include "cad/core/Exception.hpp"
#include "cad/math/VariableValue.hpp"
#include "cad/units/Units.hpp"

namespace cad {
namespace detail {

template <class Quantity>
struct QuantityTraits;

template <>
struct QuantityTraits<units::Length> {
    static constexpr const char* name = "length";
    static constexpr const char* symbol = "mm";
    [[nodiscard]] static constexpr double canonical(units::Length value) noexcept { return value.mm(); }
    [[nodiscard]] static constexpr units::Length from_canonical(double value) noexcept {
        return units::Length::from_mm(value);
    }
};

template <>
struct QuantityTraits<units::Angle> {
    static constexpr const char* name = "angle";
    static constexpr const char* symbol = "rad";
    [[nodiscard]] static constexpr double canonical(units::Angle value) noexcept { return value.rad(); }
    [[nodiscard]] static constexpr units::Angle from_canonical(double value) noexcept {
        return units::Angle::from_rad(value);
    }
};

} // namespace detail

/// A dimension-preserving parametric expression.
///
/// Supported operations deliberately preserve dimensions:
///   Length +/- Length -> Length
///   Length * scalar   -> Length
///   Angle  +/- Angle  -> Angle
///   Angle  / scalar   -> Angle
///
/// We intentionally do not provide Length + Angle, Length * Length, etc.
template <class Quantity>
class QuantityExpression {
    static_assert(
        std::is_same_v<Quantity, units::Length> || std::is_same_v<Quantity, units::Angle>,
        "QuantityExpression currently supports Length and Angle only.");

public:
    enum class UnaryOp { Negate };
    enum class BinaryOp { Add, Subtract };

    QuantityExpression()
        : root_(std::make_shared<Node>(Node{LiteralNode{Quantity{}}})) {}

    // Intentionally implicit: aggregate feature specs can say `.width = 80_mm`.
    QuantityExpression(Quantity value)
        : root_(std::make_shared<Node>(Node{LiteralNode{value}})) {}

    [[nodiscard]] static QuantityExpression literal(Quantity value) {
        return QuantityExpression{value};
    }

    [[nodiscard]] static QuantityExpression variable(std::string name) {
        return QuantityExpression{
            std::make_shared<Node>(Node{VariableNode{std::move(name)}})};
    }

    [[nodiscard]] bool is_valid() const noexcept { return static_cast<bool>(root_); }

    [[nodiscard]] Quantity evaluate(const VariableTable& vars) const {
        if (!root_) {
            throw core::EvaluationError("Attempted to evaluate an empty quantity expression.");
        }
        return evaluate_node(root_, vars);
    }

    [[nodiscard]] std::string to_string() const {
        if (!root_) return "<empty>";
        return to_string_node(root_);
    }

    friend QuantityExpression operator+(QuantityExpression lhs, const QuantityExpression& rhs) {
        return make_binary(BinaryOp::Add, std::move(lhs), rhs);
    }

    friend QuantityExpression operator-(QuantityExpression lhs, const QuantityExpression& rhs) {
        return make_binary(BinaryOp::Subtract, std::move(lhs), rhs);
    }

    friend QuantityExpression operator-(QuantityExpression expr) {
        return make_unary(UnaryOp::Negate, std::move(expr));
    }

    friend QuantityExpression operator*(QuantityExpression expr, double scalar) {
        return make_scale(std::move(expr), scalar);
    }

    friend QuantityExpression operator*(double scalar, QuantityExpression expr) {
        return make_scale(std::move(expr), scalar);
    }

    friend QuantityExpression operator/(QuantityExpression expr, double scalar) {
        if (scalar == 0.0) {
            throw core::InvalidArgumentError("Division by zero while constructing a quantity expression.");
        }
        return make_scale(std::move(expr), 1.0 / scalar);
    }

private:
    struct Node;
    using NodePtr = std::shared_ptr<Node>;

    struct LiteralNode { Quantity value{}; };
    struct VariableNode { std::string name; };
    struct UnaryNode { UnaryOp op{}; NodePtr arg; };
    struct BinaryNode { BinaryOp op{}; NodePtr lhs; NodePtr rhs; };
    struct ScaleNode { NodePtr arg; double scalar{1.0}; };

    struct Node {
        std::variant<LiteralNode, VariableNode, UnaryNode, BinaryNode, ScaleNode> data;
    };

    explicit QuantityExpression(NodePtr root) : root_(std::move(root)) {}

    [[nodiscard]] static QuantityExpression make_unary(UnaryOp op, QuantityExpression arg) {
        return QuantityExpression{
            std::make_shared<Node>(Node{UnaryNode{op, std::move(arg.root_)}})};
    }

    [[nodiscard]] static QuantityExpression make_binary(
        BinaryOp op,
        QuantityExpression lhs,
        QuantityExpression rhs
    ) {
        return QuantityExpression{
            std::make_shared<Node>(Node{BinaryNode{
                op, std::move(lhs.root_), std::move(rhs.root_)}})};
    }

    [[nodiscard]] static QuantityExpression make_scale(QuantityExpression arg, double scalar) {
        return QuantityExpression{
            std::make_shared<Node>(Node{ScaleNode{std::move(arg.root_), scalar}})};
    }

    [[nodiscard]] static Quantity evaluate_node(const NodePtr& node, const VariableTable& vars) {
        return std::visit(
            [&](const auto& payload) -> Quantity {
                using T = std::decay_t<decltype(payload)>;
                if constexpr (std::is_same_v<T, LiteralNode>) {
                    return payload.value;
                } else if constexpr (std::is_same_v<T, VariableNode>) {
                    const auto it = vars.find(payload.name);
                    if (it == vars.end()) {
                        throw core::EvaluationError(
                            "Unknown variable '" + payload.name + "'.");
                    }
                    const auto* typed = std::get_if<Quantity>(&it->second);
                    if (!typed) {
                        throw core::EvaluationError(
                            "Variable '" + payload.name + "' is not a " +
                            std::string(detail::QuantityTraits<Quantity>::name) + ".");
                    }
                    return *typed;
                } else if constexpr (std::is_same_v<T, UnaryNode>) {
                    const Quantity a = evaluate_node(payload.arg, vars);
                    switch (payload.op) {
                        case UnaryOp::Negate: return -a;
                    }
                } else if constexpr (std::is_same_v<T, BinaryNode>) {
                    const Quantity a = evaluate_node(payload.lhs, vars);
                    const Quantity b = evaluate_node(payload.rhs, vars);
                    switch (payload.op) {
                        case BinaryOp::Add: return a + b;
                        case BinaryOp::Subtract: return a - b;
                    }
                } else if constexpr (std::is_same_v<T, ScaleNode>) {
                    return evaluate_node(payload.arg, vars) * payload.scalar;
                }
                throw core::EvaluationError("Unsupported quantity expression node.");
            },
            node->data);
    }

    [[nodiscard]] static std::string to_string_node(const NodePtr& node) {
        return std::visit(
            [&](const auto& payload) -> std::string {
                using T = std::decay_t<decltype(payload)>;
                if constexpr (std::is_same_v<T, LiteralNode>) {
                    return std::to_string(detail::QuantityTraits<Quantity>::canonical(payload.value)) +
                           " " + detail::QuantityTraits<Quantity>::symbol;
                } else if constexpr (std::is_same_v<T, VariableNode>) {
                    return "$" + payload.name;
                } else if constexpr (std::is_same_v<T, UnaryNode>) {
                    return "(-" + to_string_node(payload.arg) + ")";
                } else if constexpr (std::is_same_v<T, BinaryNode>) {
                    const char* op = payload.op == BinaryOp::Add ? "+" : "-";
                    return "(" + to_string_node(payload.lhs) + " " + op + " " +
                           to_string_node(payload.rhs) + ")";
                } else if constexpr (std::is_same_v<T, ScaleNode>) {
                    return "(" + to_string_node(payload.arg) + " * " +
                           std::to_string(payload.scalar) + ")";
                }
                return "<unsupported>";
            },
            node->data);
    }

    NodePtr root_;
};

using LengthExpression = QuantityExpression<units::Length>;
using AngleExpression = QuantityExpression<units::Angle>;

} // namespace cad
