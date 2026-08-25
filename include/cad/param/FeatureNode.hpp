#pragma once
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "cad/ops/Parameters.hpp"
#include "cad/topology/Shape.hpp"

namespace cad::param {

using NodeId = std::uint64_t;

struct FeatureNode {
    NodeId id{};
    std::string name;
    std::vector<NodeId> inputs;
    cad::FeatureSpec spec;
    std::optional<cad::Shape> cached_output;
    bool dirty{true};
};

} // namespace cad::param
