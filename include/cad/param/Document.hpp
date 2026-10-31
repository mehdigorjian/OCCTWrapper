#pragma once
#include <optional>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "cad/core/Exception.hpp"
#include "cad/math/Expression.hpp"
#include "cad/math/VariableValue.hpp"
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

    /// Variables preserve their dimensions throughout parametric evaluation.
    void set_variable(std::string name, double value);
    void set_variable(std::string name, cad::units::Length value);
    void set_variable(std::string name, cad::units::Angle value);
    void set_variable(std::string name, cad::VariableValue value);

    bool has_variable(const std::string& name) const;
    const cad::VariableValue& variable(const std::string& name) const;
    double scalar_variable(const std::string& name) const;
    cad::units::Length length_variable(const std::string& name) const;
    cad::units::Angle angle_variable(const std::string& name) const;
    const cad::VariableTable& variables() const noexcept;

    void set_root(NodeId id);
    std::optional<NodeId> root() const noexcept;

    void cache_output(NodeId id, cad::Shape shape);
    std::optional<cad::Shape> cached_output(NodeId id) const;

    /// Invalidates this node and every downstream dependent node.
    void mark_dirty(NodeId id);
    void mark_all_dirty();
    void clear_caches();

    /// Direct downstream dependents, useful for diagnostics/UI feature trees.
    [[nodiscard]] std::vector<NodeId> dependents(NodeId id) const;

private:
    void validate_inputs(NodeId owner, const std::vector<NodeId>& inputs) const;
    void unlink_inputs(NodeId owner, const std::vector<NodeId>& inputs);
    void link_inputs(NodeId owner, const std::vector<NodeId>& inputs);
    void mark_dirty_recursive(NodeId id, std::unordered_set<NodeId>& visited);

    NodeId next_id_{1};
    std::unordered_map<NodeId, FeatureNode> nodes_;
    std::unordered_map<std::string, NodeId> name_to_id_;
    std::unordered_map<NodeId, std::unordered_set<NodeId>> dependents_;
    cad::VariableTable variables_;
    std::optional<NodeId> root_id_;
};

} // namespace cad::param
