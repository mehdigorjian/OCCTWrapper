#pragma once
#include <cmath>
#include <compare>
#include <numbers>

namespace cad::units {

/// Length is stored in millimeters, which matches the most common OCCT/STEP
/// convention used by CAD/CAM and dental workflows. OCCT itself is unitless;
/// this type makes the public API explicit and safer.
class Length {
public:
    constexpr Length() = default;
    [[nodiscard]] static constexpr Length from_mm(double value) noexcept { return Length(value); }
    [[nodiscard]] static constexpr Length from_cm(double value) noexcept { return Length(value * 10.0); }
    [[nodiscard]] static constexpr Length from_m(double value) noexcept { return Length(value * 1000.0); }
    [[nodiscard]] static constexpr Length from_inch(double value) noexcept { return Length(value * 25.4); }

    [[nodiscard]] constexpr double mm() const noexcept { return value_mm_; }
    [[nodiscard]] constexpr double cm() const noexcept { return value_mm_ / 10.0; }
    [[nodiscard]] constexpr double m() const noexcept { return value_mm_ / 1000.0; }
    [[nodiscard]] constexpr double inch() const noexcept { return value_mm_ / 25.4; }

    [[nodiscard]] constexpr Length operator+() const noexcept { return *this; }
    [[nodiscard]] constexpr Length operator-() const noexcept { return Length(-value_mm_); }
    [[nodiscard]] constexpr Length operator+(Length rhs) const noexcept { return Length(value_mm_ + rhs.value_mm_); }
    [[nodiscard]] constexpr Length operator-(Length rhs) const noexcept { return Length(value_mm_ - rhs.value_mm_); }
    [[nodiscard]] constexpr Length operator*(double s) const noexcept { return Length(value_mm_ * s); }
    [[nodiscard]] constexpr Length operator/(double s) const noexcept { return Length(value_mm_ / s); }
    [[nodiscard]] constexpr double operator/(Length rhs) const noexcept { return value_mm_ / rhs.value_mm_; }

    constexpr Length& operator+=(Length rhs) noexcept { value_mm_ += rhs.value_mm_; return *this; }
    constexpr Length& operator-=(Length rhs) noexcept { value_mm_ -= rhs.value_mm_; return *this; }
    constexpr Length& operator*=(double s) noexcept { value_mm_ *= s; return *this; }
    constexpr Length& operator/=(double s) noexcept { value_mm_ /= s; return *this; }

    [[nodiscard]] constexpr auto operator<=>(const Length&) const noexcept = default;

private:
    explicit constexpr Length(double value_mm) noexcept : value_mm_(value_mm) {}
    double value_mm_ = 0.0;
};

[[nodiscard]] constexpr Length operator*(double s, Length length) noexcept { return length * s; }

/// Angle is stored in radians, while user-facing literals support degrees.
class Angle {
public:
    constexpr Angle() = default;
    [[nodiscard]] static constexpr Angle from_rad(double value) noexcept { return Angle(value); }
    [[nodiscard]] static constexpr Angle from_deg(double value) noexcept { return Angle(value * std::numbers::pi / 180.0); }

    [[nodiscard]] constexpr double rad() const noexcept { return value_rad_; }
    [[nodiscard]] constexpr double deg() const noexcept { return value_rad_ * 180.0 / std::numbers::pi; }

    [[nodiscard]] constexpr Angle operator+() const noexcept { return *this; }
    [[nodiscard]] constexpr Angle operator-() const noexcept { return Angle(-value_rad_); }
    [[nodiscard]] constexpr Angle operator+(Angle rhs) const noexcept { return Angle(value_rad_ + rhs.value_rad_); }
    [[nodiscard]] constexpr Angle operator-(Angle rhs) const noexcept { return Angle(value_rad_ - rhs.value_rad_); }
    [[nodiscard]] constexpr Angle operator*(double s) const noexcept { return Angle(value_rad_ * s); }
    [[nodiscard]] constexpr Angle operator/(double s) const noexcept { return Angle(value_rad_ / s); }
    [[nodiscard]] constexpr double operator/(Angle rhs) const noexcept { return value_rad_ / rhs.value_rad_; }

    constexpr Angle& operator+=(Angle rhs) noexcept { value_rad_ += rhs.value_rad_; return *this; }
    constexpr Angle& operator-=(Angle rhs) noexcept { value_rad_ -= rhs.value_rad_; return *this; }
    constexpr Angle& operator*=(double s) noexcept { value_rad_ *= s; return *this; }
    constexpr Angle& operator/=(double s) noexcept { value_rad_ /= s; return *this; }

    [[nodiscard]] constexpr auto operator<=>(const Angle&) const noexcept = default;

private:
    explicit constexpr Angle(double value_rad) noexcept : value_rad_(value_rad) {}
    double value_rad_ = 0.0;
};

[[nodiscard]] constexpr Angle operator*(double s, Angle angle) noexcept { return angle * s; }

} // namespace cad::units

namespace cad::literals {

[[nodiscard]] constexpr units::Length operator""_mm(long double value) noexcept {
    return units::Length::from_mm(static_cast<double>(value));
}
[[nodiscard]] constexpr units::Length operator""_mm(unsigned long long value) noexcept {
    return units::Length::from_mm(static_cast<double>(value));
}
[[nodiscard]] constexpr units::Length operator""_cm(long double value) noexcept {
    return units::Length::from_cm(static_cast<double>(value));
}
[[nodiscard]] constexpr units::Length operator""_cm(unsigned long long value) noexcept {
    return units::Length::from_cm(static_cast<double>(value));
}
[[nodiscard]] constexpr units::Length operator""_m(long double value) noexcept {
    return units::Length::from_m(static_cast<double>(value));
}
[[nodiscard]] constexpr units::Length operator""_m(unsigned long long value) noexcept {
    return units::Length::from_m(static_cast<double>(value));
}
[[nodiscard]] constexpr units::Length operator""_in(long double value) noexcept {
    return units::Length::from_inch(static_cast<double>(value));
}
[[nodiscard]] constexpr units::Length operator""_in(unsigned long long value) noexcept {
    return units::Length::from_inch(static_cast<double>(value));
}

[[nodiscard]] constexpr units::Angle operator""_rad(long double value) noexcept {
    return units::Angle::from_rad(static_cast<double>(value));
}
[[nodiscard]] constexpr units::Angle operator""_rad(unsigned long long value) noexcept {
    return units::Angle::from_rad(static_cast<double>(value));
}
[[nodiscard]] constexpr units::Angle operator""_deg(long double value) noexcept {
    return units::Angle::from_deg(static_cast<double>(value));
}
[[nodiscard]] constexpr units::Angle operator""_deg(unsigned long long value) noexcept {
    return units::Angle::from_deg(static_cast<double>(value));
}

} // namespace cad::literals
