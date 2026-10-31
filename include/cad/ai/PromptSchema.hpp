#pragma once
#include <map>
#include <optional>
#include <string>
#include <variant>
#include <vector>

#include "cad/math/Types.hpp"

namespace cad::ai {

// This layer is intentionally kernel-agnostic.
// An LLM should target normalized commands and named references,
// not raw OCCT calls.

/// Text exists only at the external/LLM/serialization boundary.
/// Examples: "80 mm", "2.5 cm", "90 deg", "$width".
struct ScalarArg {
    std::string expr;
};

struct MakeRectangle {
    std::string id;
    ScalarArg width;
    ScalarArg height;
    Vec3 center{0.0, 0.0, 0.0};
    std::string plane{"XY"};
};

struct MakeCircle {
    std::string id;
    ScalarArg radius;
    Vec3 center{0.0, 0.0, 0.0};
    std::string plane{"XY"};
};

struct Extrude {
    std::string id;
    std::string profile_ref;
    ScalarArg distance;
    Vec3 direction{0.0, 0.0, 1.0};
};

struct Revolve {
    std::string id;
    std::string profile_ref;
    std::string axis{"Z"};
    ScalarArg angle;
};

struct Fillet {
    std::string id;
    std::string solid_ref;
    std::string selector{"parallel_to_z"};
    ScalarArg radius;
};

struct Boolean {
    std::string id;
    std::string lhs_ref;
    std::string rhs_ref;
    std::string op{"fuse"};
};

using Command = std::variant<MakeRectangle, MakeCircle, Extrude, Revolve, Fillet, Boolean>;

struct DesignProgram {
    std::string user_prompt;

    // Variable definitions retain unit text at the boundary, e.g.
    // {"width", {"80 mm"}}, {"draft", {"3 deg"}}.
    std::map<std::string, ScalarArg> variables;
    std::vector<Command> commands;
};

std::string to_debug_json(const DesignProgram& program);

} // namespace cad::ai
