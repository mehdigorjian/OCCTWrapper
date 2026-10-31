#pragma once
#include <memory>
#include <string>
#include <vector>
#include "cad/math/Types.hpp"
#include "cad/units/Units.hpp"

namespace cad {
namespace detail {
struct SurfaceData;
}

class Face;
class Wire;

class Surface {
public:
    Surface();
    explicit Surface(std::shared_ptr<const detail::SurfaceData> rep);
    virtual ~Surface();

    [[nodiscard]] bool is_null() const noexcept;
    [[nodiscard]] std::string debug_label() const;

    Point3 eval(double u, double v) const;
    Vec3 du(double u, double v) const;
    Vec3 dv(double u, double v) const;
    Vec3 normal(double u, double v) const;

    [[nodiscard]] Face make_face() const;
    [[nodiscard]] Face make_face(units::Length tolerance) const;
    [[nodiscard]] Face make_trimmed_face(
        const std::vector<Wire>& trims,
        units::Length tolerance = units::Length::from_mm(1e-6)
    ) const;

    [[nodiscard]] const std::shared_ptr<const detail::SurfaceData>& rep_handle() const noexcept { return rep_; }

protected:
    std::shared_ptr<const detail::SurfaceData> rep_;
};

} // namespace cad
