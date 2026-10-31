#pragma once
#include <unordered_set>
#include <vector>

#include "cad/param/Document.hpp"

namespace cad::param {

class Evaluator {
public:
    cad::Shape evaluate(Document& doc, NodeId id) const;
    cad::Shape evaluate_root(Document& doc) const;

private:
    cad::Shape evaluate_impl(
        Document& doc,
        NodeId id,
        std::unordered_set<NodeId>& active,
        std::vector<NodeId>& stack
    ) const;

    cad::Shape evaluate_node(
        Document& doc,
        FeatureNode& node,
        std::unordered_set<NodeId>& active,
        std::vector<NodeId>& stack
    ) const;

    std::vector<cad::Shape> evaluate_inputs(
        Document& doc,
        const std::vector<NodeId>& ids,
        std::unordered_set<NodeId>& active,
        std::vector<NodeId>& stack
    ) const;
};

} // namespace cad::param
