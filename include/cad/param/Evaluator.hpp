#pragma once
#include <vector>

#include "cad/param/Document.hpp"

namespace cad::param {

class Evaluator {
public:
    cad::Shape evaluate(Document& doc, NodeId id) const;
    cad::Shape evaluate_root(Document& doc) const;

private:
    cad::Shape evaluate_node(Document& doc, FeatureNode& node) const;
    std::vector<cad::Shape> evaluate_inputs(Document& doc, const std::vector<NodeId>& ids) const;
};

} // namespace cad::param
