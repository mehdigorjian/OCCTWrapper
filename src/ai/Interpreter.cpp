#include "cad/ai/Interpreter.hpp"

#include "cad/core/Exception.hpp"
#include "cad/ops/Parameters.hpp"

#include <fmt/format.h>
#include <sstream>
#include <string_view>
#include <cctype>
#include <type_traits>

namespace cad::ai {
namespace {

std::string_view trim(std::string_view s) {
    while (!s.empty() && std::isspace(static_cast<unsigned char>(s.front()))) s.remove_prefix(1);
    while (!s.empty() && std::isspace(static_cast<unsigned char>(s.back()))) s.remove_suffix(1);
    return s;
}

struct ParsedNumber {
    double value{};
    std::string_view unit;
};

ParsedNumber parse_number_and_unit(const ScalarArg& arg) {
    const auto text = trim(arg.expr);
    if (text.empty()) {
        throw cad::core::InvalidArgumentError("ScalarArg expression cannot be empty.");
    }
    if (text.front() == '$') {
        throw cad::core::InvalidArgumentError(
            "Variable references are not numeric literals.");
    }

    try {
        const std::string owned{text};
        size_t idx = 0;
        const double value = std::stod(owned, &idx);
        return ParsedNumber{value, trim(text.substr(idx))};
    } catch (const std::exception&) {
        throw cad::core::InvalidArgumentError(
            fmt::format("Invalid numeric/unit expression '{}'.", text));
    }
}

std::string parse_variable_name(const ScalarArg& arg) {
    const auto text = trim(arg.expr);
    if (text.empty() || text.front() != '$') return {};
    const auto name = trim(text.substr(1));
    if (name.empty()) {
        throw cad::core::InvalidArgumentError("ScalarArg variable name cannot be empty.");
    }
    return std::string{name};
}

cad::units::Length parse_length_literal(const ScalarArg& arg) {
    const auto parsed = parse_number_and_unit(arg);
    const auto unit = parsed.unit;
    const double v = parsed.value;

    if (unit == "mm") return cad::units::Length::from_mm(v);
    if (unit == "cm") return cad::units::Length::from_cm(v);
    if (unit == "m") return cad::units::Length::from_m(v);
    if (unit == "in" || unit == "inch" || unit == "inches") {
        return cad::units::Length::from_inch(v);
    }

    if (unit.empty()) {
        throw cad::core::InvalidArgumentError(
            fmt::format("Length '{}' is missing a unit (mm/cm/m/in).", arg.expr));
    }
    throw cad::core::InvalidArgumentError(
        fmt::format("Unit '{}' is not a length unit in '{}'.", unit, arg.expr));
}

cad::units::Angle parse_angle_literal(const ScalarArg& arg) {
    const auto parsed = parse_number_and_unit(arg);
    const auto unit = parsed.unit;
    const double v = parsed.value;

    if (unit == "rad") return cad::units::Angle::from_rad(v);
    if (unit == "deg" || unit == "degree" || unit == "degrees") {
        return cad::units::Angle::from_deg(v);
    }

    if (unit.empty()) {
        throw cad::core::InvalidArgumentError(
            fmt::format("Angle '{}' is missing a unit (deg/rad).", arg.expr));
    }
    throw cad::core::InvalidArgumentError(
        fmt::format("Unit '{}' is not an angle unit in '{}'.", unit, arg.expr));
}

cad::LengthExpression parse_length(const ScalarArg& arg) {
    if (const auto name = parse_variable_name(arg); !name.empty()) {
        return cad::LengthExpression::variable(name);
    }
    return cad::LengthExpression{parse_length_literal(arg)};
}

cad::AngleExpression parse_angle(const ScalarArg& arg) {
    if (const auto name = parse_variable_name(arg); !name.empty()) {
        return cad::AngleExpression::variable(name);
    }
    return cad::AngleExpression{parse_angle_literal(arg)};
}

cad::VariableValue parse_variable_value(const ScalarArg& arg) {
    if (!parse_variable_name(arg).empty()) {
        throw cad::core::InvalidArgumentError(
            "DesignProgram variable definitions cannot reference another variable yet.");
    }

    const auto parsed = parse_number_and_unit(arg);
    if (parsed.unit.empty()) return parsed.value;

    if (parsed.unit == "mm" || parsed.unit == "cm" || parsed.unit == "m" ||
        parsed.unit == "in" || parsed.unit == "inch" || parsed.unit == "inches") {
        return parse_length_literal(arg);
    }
    if (parsed.unit == "rad" || parsed.unit == "deg" || parsed.unit == "degree" ||
        parsed.unit == "degrees") {
        return parse_angle_literal(arg);
    }

    throw cad::core::InvalidArgumentError(
        fmt::format("Unsupported unit '{}' in variable '{}'.", parsed.unit, arg.expr));
}

cad::Plane parse_plane(const std::string& s) {
    if (s == "XY") return cad::Plane::XY();
    if (s == "YZ") return cad::Plane::YZ();
    if (s == "ZX") return cad::Plane::ZX();
    throw cad::core::InvalidArgumentError(fmt::format("Unsupported plane '{}'.", s));
}

cad::Axis parse_axis(const std::string& s) {
    if (s == "X") return cad::Axis::X();
    if (s == "Y") return cad::Axis::Y();
    if (s == "Z") return cad::Axis::Z();
    throw cad::core::InvalidArgumentError(fmt::format("Unsupported axis '{}'.", s));
}

cad::BooleanOp parse_boolean_op(const std::string& s) {
    if (s == "fuse") return cad::BooleanOp::Fuse;
    if (s == "cut") return cad::BooleanOp::Cut;
    if (s == "common") return cad::BooleanOp::Common;
    throw cad::core::InvalidArgumentError(fmt::format("Unsupported boolean op '{}'.", s));
}

cad::FilletSpec parse_selector(const Fillet& cmd) {
    cad::FilletSpec spec;
    spec.radius = parse_length(cmd.radius);

    if (cmd.selector == "all_edges") {
        spec.selector = cad::EdgeSelectorKind::AllEdges;
        spec.axis = cad::Axis::Z();
        return spec;
    }
    if (cmd.selector == "parallel_to_x") {
        spec.selector = cad::EdgeSelectorKind::ParallelToAxis;
        spec.axis = cad::Axis::X();
        return spec;
    }
    if (cmd.selector == "parallel_to_y") {
        spec.selector = cad::EdgeSelectorKind::ParallelToAxis;
        spec.axis = cad::Axis::Y();
        return spec;
    }
    if (cmd.selector == "parallel_to_z") {
        spec.selector = cad::EdgeSelectorKind::ParallelToAxis;
        spec.axis = cad::Axis::Z();
        return spec;
    }
    throw cad::core::InvalidArgumentError(fmt::format("Unsupported fillet selector '{}'.", cmd.selector));
}

std::string json_escape(const std::string& s) {
    std::string out;
    out.reserve(s.size() + 8);
    for (char c : s) {
        switch (c) {
            case '\"': out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\n': out += "\\n"; break;
            case '\r': out += "\\r"; break;
            case '\t': out += "\\t"; break;
            default: out += c; break;
        }
    }
    return out;
}

} // namespace

cad::param::Document Interpreter::to_document(const DesignProgram& program) const {
    cad::param::Document doc;

    for (const auto& [name, value] : program.variables) {
        doc.set_variable(name, parse_variable_value(value));
    }

    auto require_ref = [&](const std::string& ref) -> cad::param::NodeId {
        const auto id = doc.find_by_name(ref);
        if (!id.has_value()) {
            throw cad::core::InvalidArgumentError(fmt::format("Unknown command reference '{}'.", ref));
        }
        return *id;
    };

    std::optional<cad::param::NodeId> last_id;

    for (const auto& cmd : program.commands) {
        cad::param::FeatureNode node;

        std::visit(
            [&](const auto& c) {
                using T = std::decay_t<decltype(c)>;

                if constexpr (std::is_same_v<T, MakeRectangle>) {
                    node.name = c.id;
                    node.spec = cad::RectangleSpec{
                        .width = parse_length(c.width),
                        .height = parse_length(c.height),
                        .plane = parse_plane(c.plane),
                        .center = c.center
                    };
                } else if constexpr (std::is_same_v<T, MakeCircle>) {
                    node.name = c.id;
                    node.spec = cad::CircleSpec{
                        .radius = parse_length(c.radius),
                        .plane = parse_plane(c.plane),
                        .center = c.center
                    };
                } else if constexpr (std::is_same_v<T, Extrude>) {
                    node.name = c.id;
                    node.inputs = {require_ref(c.profile_ref)};
                    node.spec = cad::ExtrudeSpec{
                        .distance = parse_length(c.distance),
                        .direction = c.direction
                    };
                } else if constexpr (std::is_same_v<T, Revolve>) {
                    node.name = c.id;
                    node.inputs = {require_ref(c.profile_ref)};
                    node.spec = cad::RevolveSpec{
                        .axis = parse_axis(c.axis),
                        .angle = parse_angle(c.angle)
                    };
                } else if constexpr (std::is_same_v<T, Fillet>) {
                    node.name = c.id;
                    node.inputs = {require_ref(c.solid_ref)};
                    node.spec = parse_selector(c);
                } else if constexpr (std::is_same_v<T, Boolean>) {
                    node.name = c.id;
                    node.inputs = {require_ref(c.lhs_ref), require_ref(c.rhs_ref)};
                    node.spec = cad::BooleanSpec{.op = parse_boolean_op(c.op)};
                }
            },
            cmd);

        last_id = doc.add_node(std::move(node));
    }

    if (last_id.has_value()) {
        doc.set_root(*last_id);
    }

    return doc;
}

std::string to_debug_json(const DesignProgram& program) {
    std::ostringstream oss;
    oss << "{\n";
    oss << "  \"user_prompt\": \"" << json_escape(program.user_prompt) << "\",\n";
    oss << "  \"variables\": {";
    bool first = true;
    for (const auto& [name, value] : program.variables) {
        if (!first) oss << ", ";
        oss << "\"" << json_escape(name) << "\": \"" << json_escape(value.expr) << "\"";
        first = false;
    }
    oss << "},\n";
    oss << "  \"commands\": [\n";

    for (std::size_t i = 0; i < program.commands.size(); ++i) {
        std::visit(
            [&](const auto& c) {
                using T = std::decay_t<decltype(c)>;
                oss << "    {";
                if constexpr (std::is_same_v<T, MakeRectangle>) {
                    oss << "\"type\": \"MakeRectangle\", \"id\": \"" << json_escape(c.id)
                        << "\", \"width\": \"" << json_escape(c.width.expr)
                        << "\", \"height\": \"" << json_escape(c.height.expr)
                        << "\", \"plane\": \"" << json_escape(c.plane) << "\"";
                } else if constexpr (std::is_same_v<T, MakeCircle>) {
                    oss << "\"type\": \"MakeCircle\", \"id\": \"" << json_escape(c.id)
                        << "\", \"radius\": \"" << json_escape(c.radius.expr)
                        << "\", \"plane\": \"" << json_escape(c.plane) << "\"";
                } else if constexpr (std::is_same_v<T, Extrude>) {
                    oss << "\"type\": \"Extrude\", \"id\": \"" << json_escape(c.id)
                        << "\", \"profile_ref\": \"" << json_escape(c.profile_ref)
                        << "\", \"distance\": \"" << json_escape(c.distance.expr) << "\"";
                } else if constexpr (std::is_same_v<T, Revolve>) {
                    oss << "\"type\": \"Revolve\", \"id\": \"" << json_escape(c.id)
                        << "\", \"profile_ref\": \"" << json_escape(c.profile_ref)
                        << "\", \"axis\": \"" << json_escape(c.axis)
                        << "\", \"angle\": \"" << json_escape(c.angle.expr) << "\"";
                } else if constexpr (std::is_same_v<T, Fillet>) {
                    oss << "\"type\": \"Fillet\", \"id\": \"" << json_escape(c.id)
                        << "\", \"solid_ref\": \"" << json_escape(c.solid_ref)
                        << "\", \"selector\": \"" << json_escape(c.selector)
                        << "\", \"radius\": \"" << json_escape(c.radius.expr) << "\"";
                } else if constexpr (std::is_same_v<T, Boolean>) {
                    oss << "\"type\": \"Boolean\", \"id\": \"" << json_escape(c.id)
                        << "\", \"lhs_ref\": \"" << json_escape(c.lhs_ref)
                        << "\", \"rhs_ref\": \"" << json_escape(c.rhs_ref)
                        << "\", \"op\": \"" << json_escape(c.op) << "\"";
                }
                oss << "}";
            },
            program.commands[i]);

        if (i + 1 < program.commands.size()) oss << ",";
        oss << "\n";
    }
    oss << "  ]\n";
    oss << "}\n";
    return oss.str();
}

} // namespace cad::ai
