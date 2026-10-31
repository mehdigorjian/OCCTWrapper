#pragma once

#include <Eigen/Core>
#include <Eigen/Geometry>
#include <cmath>
#include <cstddef>
#include <type_traits>
#include <utility>

namespace cad {

/// Strong vector type backed by Eigen.
///
/// Unlike a Point, a Vec represents a displacement/direction.  Keeping Point
/// and Vec as distinct types prevents invalid operations such as Point+Point
/// while preserving explicit Eigen interop through eigen().
template<int Dim, class T = double>
class Vec {
public:
    using value_type = T;
    using EigenType = Eigen::Matrix<T, Dim, 1>;
    static constexpr int dimension = Dim;

    Vec() : value_(EigenType::Zero()) {}

    template<class... Args>
        requires (sizeof...(Args) == Dim && (std::is_convertible_v<Args, T> && ...))
    Vec(Args... args) : value_(static_cast<T>(args)...) {}

    explicit Vec(const EigenType& value) : value_(value) {}

    template<class Derived>
    explicit Vec(const Eigen::MatrixBase<Derived>& value) : value_(value.template cast<T>()) {
        static_assert(Derived::RowsAtCompileTime == Dim || Derived::RowsAtCompileTime == Eigen::Dynamic);
        static_assert(Derived::ColsAtCompileTime == 1 || Derived::ColsAtCompileTime == Eigen::Dynamic);
    }

    [[nodiscard]] static Vec Zero() { return Vec{EigenType::Zero()}; }

    [[nodiscard]] const EigenType& eigen() const noexcept { return value_; }
    [[nodiscard]] EigenType& eigen() noexcept { return value_; }

    [[nodiscard]] T& operator[](std::size_t i) noexcept { return value_(static_cast<Eigen::Index>(i)); }
    [[nodiscard]] const T& operator[](std::size_t i) const noexcept { return value_(static_cast<Eigen::Index>(i)); }

    [[nodiscard]] T& x() noexcept requires (Dim >= 1) { return value_.x(); }
    [[nodiscard]] const T& x() const noexcept requires (Dim >= 1) { return value_.x(); }
    [[nodiscard]] T& y() noexcept requires (Dim >= 2) { return value_.y(); }
    [[nodiscard]] const T& y() const noexcept requires (Dim >= 2) { return value_.y(); }
    [[nodiscard]] T& z() noexcept requires (Dim >= 3) { return value_.z(); }
    [[nodiscard]] const T& z() const noexcept requires (Dim >= 3) { return value_.z(); }

    [[nodiscard]] T squared_norm() const noexcept { return value_.squaredNorm(); }
    [[nodiscard]] T norm() const noexcept { return value_.norm(); }

    [[nodiscard]] Vec normalized() const {
        const T n = norm();
        if (n <= T(0)) return Vec{};
        return Vec{value_ / n};
    }

    Vec& normalize() {
        value_.normalize();
        return *this;
    }

    [[nodiscard]] T dot(const Vec& rhs) const noexcept { return value_.dot(rhs.value_); }

    [[nodiscard]] Vec cross(const Vec& rhs) const requires (Dim == 3) {
        return Vec{value_.cross(rhs.value_)};
    }

    [[nodiscard]] Vec operator+() const { return *this; }
    [[nodiscard]] Vec operator-() const { return Vec{-value_}; }
    [[nodiscard]] Vec operator+(const Vec& rhs) const { return Vec{value_ + rhs.value_}; }
    [[nodiscard]] Vec operator-(const Vec& rhs) const { return Vec{value_ - rhs.value_}; }
    [[nodiscard]] Vec operator*(T scalar) const { return Vec{value_ * scalar}; }
    [[nodiscard]] Vec operator/(T scalar) const { return Vec{value_ / scalar}; }

    Vec& operator+=(const Vec& rhs) { value_ += rhs.value_; return *this; }
    Vec& operator-=(const Vec& rhs) { value_ -= rhs.value_; return *this; }
    Vec& operator*=(T scalar) { value_ *= scalar; return *this; }
    Vec& operator/=(T scalar) { value_ /= scalar; return *this; }

    [[nodiscard]] bool is_approx(const Vec& rhs, T tolerance = T(1e-12)) const {
        return value_.isApprox(rhs.value_, tolerance);
    }

    friend Vec operator*(T scalar, const Vec& v) { return v * scalar; }

private:
    EigenType value_;
};

using Vec2 = Vec<2, double>;
using Vec3 = Vec<3, double>;

} // namespace cad
