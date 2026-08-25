#pragma once
#include <memory>
#include <string>
#include "cad/math/Types.hpp"

namespace cad {
namespace detail {
struct Curve3DData;
}

class Curve3D {
public:
    Curve3D();
    explicit Curve3D(std::shared_ptr<const detail::Curve3DData> rep);
    virtual ~Curve3D();

    [[nodiscard]] bool is_null() const noexcept;
    [[nodiscard]] std::string debug_label() const;

    [[nodiscard]] double first_parameter() const;
    [[nodiscard]] double last_parameter() const;
    [[nodiscard]] bool is_periodic() const;
    [[nodiscard]] bool is_closed() const;

    Point3 eval(double u) const;
    Vec3 d1(double u) const;
    Vec3 d2(double u) const;

    [[nodiscard]] const std::shared_ptr<const detail::Curve3DData>& rep_handle() const noexcept { return rep_; }

protected:
    std::shared_ptr<const detail::Curve3DData> rep_;
};

} // namespace cad
