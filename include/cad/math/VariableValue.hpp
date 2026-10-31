#pragma once

#include <string>
#include <unordered_map>
#include <variant>

#include "cad/units/Units.hpp"

namespace cad {

/// Runtime value stored by the parametric document.
///
/// Unlike the previous double-only table, dimensions survive all the way
/// through the feature graph.  A length variable cannot be consumed by an
/// angle expression (and vice versa) without an explicit conversion at an
/// application boundary.
using VariableValue = std::variant<double, units::Length, units::Angle>;
using VariableTable = std::unordered_map<std::string, VariableValue>;

} // namespace cad
