#pragma once
#include <memory>
#include <spdlog/logger.h>

namespace cad::core {

class Logger {
public:
    static std::shared_ptr<spdlog::logger> get();
    static void set_level_debug();
    static void set_level_info();
};

} // namespace cad::core
