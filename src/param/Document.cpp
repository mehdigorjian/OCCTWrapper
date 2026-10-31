#include "cad/param/Document.hpp"

#include <algorithm>
#include <ranges>
#include <utility>

namespace cad::param {

NodeId Document::add_node(FeatureNode node) {
    if (node.id == 0) {
        node.id = next_id_++;
    } else if (node.id >= next_id_) {
        next_id_ = node.id + 1;
    }

    if (nodes_.contains(node.id)) {
        throw cad::core::InvalidArgumentError("Document::add_node duplicate node id.");
    }

    validate_inputs(node.id, node.inputs);

    node.dirty = true;
    node.cached_output.reset();

    const auto id = node.id;
    if (!node.name.empty()) {
        const auto existing = name_to_id_.find(node.name);
        if (existing != name_to_id_.end() && existing->second != id) {
            throw cad::core::InvalidArgumentError("Document::add_node duplicate node name.");
        }
        name_to_id_[node.name] = id;
    }

    const auto inputs = node.inputs;
    nodes_.emplace(id, std::move(node));
    link_inputs(id, inputs);
    return id;
}

bool Document::has_node(NodeId id) const {
    return nodes_.find(id) != nodes_.end();
}

FeatureNode& Document::node(NodeId id) {
    auto it = nodes_.find(id);
    if (it == nodes_.end()) {
        throw cad::core::InvalidArgumentError("Document::node invalid node id.");
    }
    return it->second;
}

const FeatureNode& Document::node(NodeId id) const {
    auto it = nodes_.find(id);
    if (it == nodes_.end()) {
        throw cad::core::InvalidArgumentError("Document::node invalid node id.");
    }
    return it->second;
}

void Document::update_spec(NodeId id, cad::FeatureSpec spec) {
    auto& n = node(id);
    n.spec = std::move(spec);
    mark_dirty(id);
}

void Document::set_inputs(NodeId id, std::vector<NodeId> inputs) {
    auto& n = node(id);
    validate_inputs(id, inputs);
    unlink_inputs(id, n.inputs);
    n.inputs = std::move(inputs);
    link_inputs(id, n.inputs);
    mark_dirty(id);
}

void Document::bind_name(std::string name, NodeId id) {
    auto& n = node(id);

    if (!n.name.empty()) {
        auto old = name_to_id_.find(n.name);
        if (old != name_to_id_.end() && old->second == id) {
            name_to_id_.erase(old);
        }
    }

    const auto existing = name_to_id_.find(name);
    if (existing != name_to_id_.end() && existing->second != id) {
        throw cad::core::InvalidArgumentError("Document::bind_name duplicate node name.");
    }

    n.name = std::move(name);
    name_to_id_[n.name] = id;
}

std::optional<NodeId> Document::find_by_name(const std::string& name) const {
    auto it = name_to_id_.find(name);
    if (it == name_to_id_.end()) return std::nullopt;
    return it->second;
}

void Document::set_variable(std::string name, double value) {
    set_variable(std::move(name), cad::VariableValue{value});
}

void Document::set_variable(std::string name, cad::units::Length value) {
    set_variable(std::move(name), cad::VariableValue{value});
}

void Document::set_variable(std::string name, cad::units::Angle value) {
    set_variable(std::move(name), cad::VariableValue{value});
}

void Document::set_variable(std::string name, cad::VariableValue value) {
    variables_[std::move(name)] = std::move(value);
    mark_all_dirty();
}

bool Document::has_variable(const std::string& name) const {
    return variables_.find(name) != variables_.end();
}

const cad::VariableValue& Document::variable(const std::string& name) const {
    auto it = variables_.find(name);
    if (it == variables_.end()) {
        throw cad::core::InvalidArgumentError("Unknown document variable.");
    }
    return it->second;
}

double Document::scalar_variable(const std::string& name) const {
    const auto& value = variable(name);
    const auto* out = std::get_if<double>(&value);
    if (!out) throw cad::core::InvalidArgumentError("Document variable is not dimensionless.");
    return *out;
}

cad::units::Length Document::length_variable(const std::string& name) const {
    const auto& value = variable(name);
    const auto* out = std::get_if<cad::units::Length>(&value);
    if (!out) throw cad::core::InvalidArgumentError("Document variable is not a length.");
    return *out;
}

cad::units::Angle Document::angle_variable(const std::string& name) const {
    const auto& value = variable(name);
    const auto* out = std::get_if<cad::units::Angle>(&value);
    if (!out) throw cad::core::InvalidArgumentError("Document variable is not an angle.");
    return *out;
}

const cad::VariableTable& Document::variables() const noexcept {
    return variables_;
}

void Document::set_root(NodeId id) {
    if (!has_node(id)) {
        throw cad::core::InvalidArgumentError("Document::set_root invalid node id.");
    }
    root_id_ = id;
}

std::optional<NodeId> Document::root() const noexcept {
    return root_id_;
}

void Document::cache_output(NodeId id, cad::Shape shape) {
    auto& n = node(id);
    n.cached_output = std::move(shape);
    n.dirty = false;
}

std::optional<cad::Shape> Document::cached_output(NodeId id) const {
    return node(id).cached_output;
}

void Document::mark_dirty(NodeId id) {
    if (!has_node(id)) {
        throw cad::core::InvalidArgumentError("Document::mark_dirty invalid node id.");
    }
    std::unordered_set<NodeId> visited;
    mark_dirty_recursive(id, visited);
}

void Document::mark_all_dirty() {
    for (auto& [_, n] : nodes_) {
        n.cached_output.reset();
        n.dirty = true;
    }
}

void Document::clear_caches() {
    for (auto& [_, n] : nodes_) {
        n.cached_output.reset();
        n.dirty = true;
    }
}

std::vector<NodeId> Document::dependents(NodeId id) const {
    if (!has_node(id)) {
        throw cad::core::InvalidArgumentError("Document::dependents invalid node id.");
    }
    std::vector<NodeId> out;
    const auto it = dependents_.find(id);
    if (it == dependents_.end()) return out;
    out.assign(it->second.begin(), it->second.end());
    std::ranges::sort(out);
    return out;
}

void Document::validate_inputs(NodeId owner, const std::vector<NodeId>& inputs) const {
    for (const auto input : inputs) {
        if (input == owner) {
            throw cad::core::InvalidArgumentError("A feature node cannot directly depend on itself.");
        }
        if (!has_node(input)) {
            throw cad::core::InvalidArgumentError("Document feature input references an unknown node id.");
        }
    }
}

void Document::unlink_inputs(NodeId owner, const std::vector<NodeId>& inputs) {
    for (const auto input : inputs) {
        auto it = dependents_.find(input);
        if (it == dependents_.end()) continue;
        it->second.erase(owner);
        if (it->second.empty()) dependents_.erase(it);
    }
}

void Document::link_inputs(NodeId owner, const std::vector<NodeId>& inputs) {
    for (const auto input : inputs) {
        dependents_[input].insert(owner);
    }
}

void Document::mark_dirty_recursive(NodeId id, std::unordered_set<NodeId>& visited) {
    if (!visited.insert(id).second) return;

    auto& n = node(id);
    n.cached_output.reset();
    n.dirty = true;

    const auto it = dependents_.find(id);
    if (it == dependents_.end()) return;
    for (const auto dependent : it->second) {
        mark_dirty_recursive(dependent, visited);
    }
}

} // namespace cad::param
