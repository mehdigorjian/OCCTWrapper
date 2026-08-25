#pragma once
#include <optional>
#include <string>
#include <unordered_map>

#include "cad/core/Exception.hpp"
#include "cad/math/Expression.hpp"
#include "cad/param/FeatureNode.hpp"

namespace cad::param {

class Document {
public:
    NodeId add_node(FeatureNode node);

    bool has_node(NodeId id) const;
    FeatureNode& node(NodeId id);
    const FeatureNode& node(NodeId id) const;

    void update_spec(NodeId id, cad::FeatureSpec spec);
    void set_inputs(NodeId id, std::vector<NodeId> inputs);

    void bind_name(std::string name, NodeId id);
    std::optional<NodeId> find_by_name(const std::string& name) const;

    void set_variable(std::string name, double value);
    bool has_variable(const std::string& name) const;
    double variable(const std::string& name) const;
    const cad::VariableTable& variables() const noexcept;

    void set_root(NodeId id);
    std::optional<NodeId> root() const noexcept;

    void cache_output(NodeId id, cad::Shape shape);
    std::optional<cad::Shape> cached_output(NodeId id) const;
    void mark_dirty(NodeId id);
    void mark_all_dirty();
    void clear_caches();

private:
    NodeId next_id_{1};
    std::unordered_map<NodeId, FeatureNode> nodes_;
    std::unordered_map<std::string, NodeId> name_to_id_;
    cad::VariableTable variables_;
    std::optional<NodeId> root_id_;
};

} // namespace cad::param
