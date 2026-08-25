#include "cad/core/Logger.hpp"
#include <memory>
#include <spdlog/sinks/stdout_color_sinks.h>

namespace cad::core {

std::shared_ptr<spdlog::logger> Logger::get() {
    static auto logger = [] {
        auto lg = spdlog::stdout_color_mt("cadpp");
        lg->set_pattern("[%H:%M:%S] [%^%l%$] %v");
        return lg;
    }();
    return logger;
}

void Logger::set_level_debug() {
    get()->set_level(spdlog::level::debug);
}

void Logger::set_level_info() {
    get()->set_level(spdlog::level::info);
}

} // namespace cad::core
