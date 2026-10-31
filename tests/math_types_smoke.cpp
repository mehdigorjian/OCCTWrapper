#include <cassert>
#include <concepts>
#include <type_traits>

#include <Eigen/Core>

#include "cad/math/Types.hpp"

template<class A, class B>
concept Addable = requires(A a, B b) { a + b; };

template<class A, class B>
concept Subtractable = requires(A a, B b) { a - b; };

int main() {
    using namespace cad;

    static_assert(!std::same_as<Point3, Vec3>);
    static_assert(Addable<Point3, Vec3>);
    static_assert(Addable<Vec3, Point3>);
    static_assert(Subtractable<Point3, Vec3>);
    static_assert(Subtractable<Point3, Point3>);
    static_assert(!Addable<Point3, Point3>);

    Point3 p{1.0, 2.0, 3.0};
    Vec3 v{4.0, 5.0, 6.0};
    const Point3 q = p + v;
    const Vec3 d = q - p;

    assert(q.is_approx(Point3{5.0, 7.0, 9.0}));
    assert(d.is_approx(v));

    Eigen::Vector3d eigen_v = v.eigen();
    Vec3 roundtrip{eigen_v};
    assert(roundtrip.is_approx(v));
    return 0;
}
