#pragma once
#include <filesystem>
#include "cad/topology/Shape.hpp"

namespace cad::io {

[[nodiscard]] Shape read_step(const std::filesystem::path& path);
void write_step(const Shape& shape, const std::filesystem::path& path);

} // namespace cad::io
