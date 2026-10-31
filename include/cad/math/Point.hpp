#pragma once

#include <Eigen/Core>
#include <cstddef>
#include <type_traits>

#include "cad/math/Vec.hpp"

namespace cad {

/// Strong point type backed by Eigen.
///
/// A Point is a position.  Only mathematically meaningful operations are
/// provided: Point +/- Vec -> Point and Point - Point -> Vec.
template<int Dim, class T = double>
class Point {
public:
    using value_type = T;
    using EigenType = Eigen::Matrix<T, Dim, 1>;
    static constexpr int dimension = Dim;

    Point() : value_(EigenType::Zero()) {}

    template<class... Args>
        requires (sizeof...(Args) == Dim && (std::is_convertible_v<Args, T> && ...))
    Point(Args... args) : value_(static_cast<T>(args)...) {}

    explicit Point(const EigenType& value) : value_(value) {}

    template<class Derived>
    explicit Point(const Eigen::MatrixBase<Derived>& value) : value_(value.template cast<T>()) {
        static_assert(Derived::RowsAtCompileTime == Dim || Derived::RowsAtCompileTime == Eigen::Dynamic);
        static_assert(Derived::ColsAtCompileTime == 1 || Derived::ColsAtCompileTime == Eigen::Dynamic);
    }

    [[nodiscard]] static Point Zero() { return Point{EigenType::Zero()}; }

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

    [[nodiscard]] Point operator+(const Vec<Dim, T>& v) const { return Point{value_ + v.eigen()}; }
    [[nodiscard]] Point operator-(const Vec<Dim, T>& v) const { return Point{value_ - v.eigen()}; }
    [[nodiscard]] Vec<Dim, T> operator-(const Point& p) const { return Vec<Dim, T>{value_ - p.value_}; }

    Point& operator+=(const Vec<Dim, T>& v) { value_ += v.eigen(); return *this; }
    Point& operator-=(const Vec<Dim, T>& v) { value_ -= v.eigen(); return *this; }

    friend Point operator+(const Vec<Dim, T>& v, const Point& p) { return p + v; }

    [[nodiscard]] bool is_approx(const Point& rhs, T tolerance = T(1e-12)) const {
        return value_.isApprox(rhs.value_, tolerance);
    }

private:
    EigenType value_;
};

using Point2 = Point<2, double>;
using Point3 = Point<3, double>;

} // namespace cad
