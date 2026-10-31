#pragma once
#include "cad/math/Types.hpp"
#include "cad/geom/Axis.hpp"
#include "cad/units/Units.hpp"

namespace cad {

class Transform {
public:
    Transform();
    explicit Transform(const Affine3& a);

    static Transform identity();
    static Transform translation(const Vec3& t);
    static Transform rotation(const Axis& axis, units::Angle angle);
    static Transform scale(double s);

    const Affine3& eigen() const noexcept { return affine_; }
    Transform operator*(const Transform& other) const;

private:
    Affine3 affine_;
};

class Location {
public:
    Location();
    explicit Location(Transform t);

    static Location translation(const Vec3& t);
    static Location rotation(const Axis& axis, units::Angle angle);

    const Transform& transform() const noexcept { return transform_; }

private:
    Transform transform_;
};

} // namespace cad
