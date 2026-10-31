#pragma once
#include <cstddef>
#include <numeric>
#include <vector>

namespace cad {

struct KnotVector {
    std::vector<double> knots;
    std::vector<int> multiplicities;

    [[nodiscard]] bool empty() const noexcept {
        return knots.empty() && multiplicities.empty();
    }

    [[nodiscard]] bool valid_for_degree(int degree) const noexcept {
        if (degree < 1) return false;
        if (knots.size() < 2 || knots.size() != multiplicities.size()) return false;
        for (std::size_t i = 0; i < knots.size(); ++i) {
            if (multiplicities[i] <= 0) return false;
            if (i > 0 && knots[i] <= knots[i - 1]) return false;
        }
        return true;
    }

    /// Validates the OCCT B-spline constructor invariants that can be checked
    /// without kernel calls.  Periodic pole-count rules are intentionally left
    /// partly to OCCT because their compact representation depends on the end
    /// multiplicity; non-periodic definitions are checked exactly.
    [[nodiscard]] bool valid_for_definition(
        int degree,
        std::size_t pole_count,
        bool periodic
    ) const noexcept {
        if (!valid_for_degree(degree) || pole_count < 2) return false;

        for (std::size_t i = 0; i < multiplicities.size(); ++i) {
            const bool endpoint = (i == 0 || i + 1 == multiplicities.size());
            const int max_mult = (!periodic && endpoint) ? degree + 1 : degree;
            if (multiplicities[i] > max_mult) return false;
        }

        if (periodic) {
            return multiplicities.front() == multiplicities.back();
        }

        const auto sum = std::accumulate(multiplicities.begin(), multiplicities.end(), std::size_t{0},
            [](std::size_t acc, int m) { return acc + static_cast<std::size_t>(m); });
        return sum == pole_count + static_cast<std::size_t>(degree) + 1;
    }
};

} // namespace cad
