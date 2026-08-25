#include "cad/param/Document.hpp"
#include <utility>

namespace cad::param {

NodeId Document::add_node(FeatureNode node) {
    if (node.id == 0) {
        node.id = next_id_++;
    } else if (node.id >= next_id_) {
        next_id_ = node.id + 1;
    }

    node.dirty = true;
    node.cached_output.reset();

    const auto id = node.id;
    if (!node.name.empty()) {
        name_to_id_[node.name] = id;
    }
    nodes_[id] = std::move(node);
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
    n.inputs = std::move(inputs);
    mark_dirty(id);
}

void Document::bind_name(std::string name, NodeId id) {
    auto& n = node(id);
    n.name = name;
    name_to_id_[n.name] = id;
}

std::optional<NodeId> Document::find_by_name(const std::string& name) const {
    auto it = name_to_id_.find(name);
    if (it == name_to_id_.end()) return std::nullopt;
    return it->second;
}

void Document::set_variable(std::string name, double value) {
    variables_[std::move(name)] = value;
    mark_all_dirty();
}

bool Document::has_variable(const std::string& name) const {
    return variables_.find(name) != variables_.end();
}

double Document::variable(const std::string& name) const {
    auto it = variables_.find(name);
    if (it == variables_.end()) {
        throw cad::core::InvalidArgumentError("Unknown document variable.");
    }
    return it->second;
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
    auto& n = node(id);
    n.cached_output.reset();
    n.dirty = true;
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
    }
}

} // namespace cad::param
