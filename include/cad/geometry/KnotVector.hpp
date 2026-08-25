#pragma once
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
        if (knots.empty() || knots.size() != multiplicities.size()) return false;
        for (std::size_t i = 0; i < knots.size(); ++i) {
            if (multiplicities[i] <= 0) return false;
            if (i > 0 && knots[i] <= knots[i - 1]) return false;
        }
        return true;
    }
};

} // namespace cad
