#pragma once
#include <filesystem>
#include "cad/topology/Shape.hpp"

namespace cad::io {

[[nodiscard]] Shape read_stl(const std::filesystem::path& path);
void write_stl(const Shape& shape, const std::filesystem::path& path, bool ascii = false);

} // namespace cad::io
