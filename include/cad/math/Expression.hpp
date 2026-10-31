#pragma once
#include <memory>
#include <string>
#include <variant>

#include "cad/math/VariableValue.hpp"

namespace cad {

/// Dimensionless scalar expression.
///
/// Geometry dimensions use LengthExpression / AngleExpression instead.  This
/// prevents a document variable such as `90_deg` from accidentally being used
/// as an extrusion distance.
class Expression {
public:
    enum class UnaryOp { Negate };
    enum class BinaryOp { Add, Subtract, Multiply, Divide };

    Expression();
    explicit Expression(double value);
    static Expression literal(double value);
    static Expression variable(std::string name);

    bool is_valid() const noexcept;
    double evaluate(const VariableTable& vars) const;
    std::string to_string() const;

    friend Expression operator+(Expression lhs, const Expression& rhs);
    friend Expression operator-(Expression lhs, const Expression& rhs);
    friend Expression operator*(Expression lhs, const Expression& rhs);
    friend Expression operator/(Expression lhs, const Expression& rhs);
    friend Expression operator-(Expression expr);

private:
    struct Node;
    using NodePtr = std::shared_ptr<Node>;

    struct LiteralNode { double value{}; };
    struct VariableNode { std::string name; };
    struct UnaryNode { UnaryOp op{}; NodePtr arg; };
    struct BinaryNode { BinaryOp op{}; NodePtr lhs; NodePtr rhs; };

    struct Node {
        std::variant<LiteralNode, VariableNode, UnaryNode, BinaryNode> data;
    };

    explicit Expression(NodePtr root);

    static Expression make_unary(UnaryOp op, Expression arg);
    static Expression make_binary(BinaryOp op, Expression lhs, Expression rhs);
    static double evaluate_node(const NodePtr& node, const VariableTable& vars);
    static std::string to_string_node(const NodePtr& node);

    NodePtr root_;
};

} // namespace cad
