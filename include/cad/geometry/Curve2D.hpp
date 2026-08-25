#pragma once
#include <memory>
#include <string>
#include "cad/math/Types.hpp"

namespace cad {
namespace detail {
struct Curve2DData;
}

class Curve2D {
public:
    Curve2D();
    explicit Curve2D(std::shared_ptr<const detail::Curve2DData> rep);
    virtual ~Curve2D();

    [[nodiscard]] bool is_null() const noexcept;
    [[nodiscard]] std::string debug_label() const;

    [[nodiscard]] double first_parameter() const;
    [[nodiscard]] double last_parameter() const;
    [[nodiscard]] bool is_periodic() const;
    [[nodiscard]] bool is_closed() const;

    Point2 eval(double u) const;
    Vec2 d1(double u) const;

    [[nodiscard]] const std::shared_ptr<const detail::Curve2DData>& rep_handle() const noexcept { return rep_; }

protected:
    std::shared_ptr<const detail::Curve2DData> rep_;
};

} // namespace cad
