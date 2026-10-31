#pragma once
#include <string>
#include <variant>

#include "cad/geom/Axis.hpp"
#include "cad/geom/Plane.hpp"
#include "cad/geom/Transform.hpp"
#include "cad/math/Expression.hpp"
#include "cad/math/QuantityExpression.hpp"
#include "cad/math/Types.hpp"
#include "cad/units/Units.hpp"

namespace cad {

struct RectangleSpec {
    LengthExpression width{units::Length::from_mm(0.0)};
    LengthExpression height{units::Length::from_mm(0.0)};
    Plane plane{Plane::XY()};
    Vec3 center{0.0, 0.0, 0.0};
};

struct CircleSpec {
    LengthExpression radius{units::Length::from_mm(0.0)};
    Plane plane{Plane::XY()};
    Vec3 center{0.0, 0.0, 0.0};
};

struct ExtrudeSpec {
    LengthExpression distance{units::Length::from_mm(0.0)};
    Vec3 direction{0.0, 0.0, 1.0};
};

struct RevolveSpec {
    Axis axis{Axis::Z()};
    AngleExpression angle{units::Angle::from_rad(0.0)};
};

enum class EdgeSelectorKind {
    AllEdges,
    ParallelToAxis
};

struct FilletSpec {
    LengthExpression radius{units::Length::from_mm(0.0)};
    EdgeSelectorKind selector{EdgeSelectorKind::AllEdges};
    Axis axis{Axis::Z()};
    units::Angle angular_tolerance{units::Angle::from_rad(1e-6)};
};

enum class BooleanOp {
    Fuse,
    Cut,
    Common
};

struct BooleanSpec {
    BooleanOp op{BooleanOp::Fuse};
};

struct TransformSpec {
    Transform transform{Transform::identity()};
};

struct ChamferSpec {
    LengthExpression distance{units::Length::from_mm(0.0)};
};

struct ShellSpec {
    LengthExpression thickness{units::Length::from_mm(0.0)};
};

struct LoftSpec {
    bool solid{true};
};

using FeatureSpec = std::variant<
    RectangleSpec,
    CircleSpec,
    ExtrudeSpec,
    RevolveSpec,
    FilletSpec,
    BooleanSpec,
    TransformSpec,
    ChamferSpec,
    ShellSpec,
    LoftSpec
>;

std::string feature_name(const FeatureSpec& spec);

} // namespace cad
