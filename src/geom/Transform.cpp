#include "cad/geom/Transform.hpp"

namespace cad {

Transform::Transform() : affine_(Affine3::Identity()) {}
Transform::Transform(const Affine3& a) : affine_(a) {}

Transform Transform::identity() { return Transform{Affine3::Identity()}; }

Transform Transform::translation(const Vec3& t) {
    Affine3 a = Affine3::Identity();
    a.translation() = t.eigen();
    return Transform{a};
}

Transform Transform::rotation(const Axis& axis, units::Angle angle) {
    Eigen::AngleAxisd rot(angle.rad(), axis.direction().eigen());
    Affine3 a = Affine3::Identity();
    a.translate(axis.origin().eigen());
    a.rotate(rot);
    a.translate(-axis.origin().eigen());
    return Transform{a};
}

Transform Transform::scale(double s) {
    Affine3 a = Affine3::Identity();
    a.scale(s);
    return Transform{a};
}

Transform Transform::operator*(const Transform& other) const {
    return Transform{affine_ * other.affine_};
}

Location::Location() : transform_(Transform::identity()) {}
Location::Location(Transform t) : transform_(std::move(t)) {}

Location Location::translation(const Vec3& t) { return Location{Transform::translation(t)}; }
Location Location::rotation(const Axis& axis, units::Angle angle) { return Location{Transform::rotation(axis, angle)}; }

} // namespace cad
