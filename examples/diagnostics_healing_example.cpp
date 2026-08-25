#include <iostream>

#include "cad/cadpp.hpp"

int main(int argc, char** argv) {
    using namespace cad;
    using namespace cad::literals;

    Shape shape;

    if (argc > 1) {
        shape = io::read_step(argv[1]);
    } else {
        // Small built-in example when no file is provided.
        shape = box(80_mm, 50_mm, 10_mm);
    }

    auto before = diagnostics::analyze(shape);
    std::cout << "Before: " << before.summary() << '\n';

    healing::HealOptions options;
    options.sewing_tolerance = 0.01_mm;
    options.max_tolerance = 0.1_mm;

    auto healed = healing::heal(shape, options);
    std::cout << "After:  " << healed.after.summary() << '\n';

    if (!healed.after.ok()) {
        for (const auto& issue : healed.after.issues) {
            std::cout << diagnostics::to_string(issue.severity)
                      << " [" << diagnostics::to_string(issue.code) << "]: "
                      << issue.message << '\n';
        }
    }

    io::write_step(healed.shape, "healed.step");
    return healed.after.ok() ? 0 : 2;
}
