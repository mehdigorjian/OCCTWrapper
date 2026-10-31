#include "cad/geom/Transform.hpp"
#include "cad/ops/Feature.hpp"
#include "cad/topology/Primitives.hpp"
#include "cad/units/Units.hpp"

using namespace cad;

template <class T>
concept RectangleWidth = requires(T value, units::Length h) {
    rectangle(value, h);
};

template <class T>
concept ExtrudeDistance = requires(Face face, T value) {
    extrude(face, value);
};

template <class T>
concept RevolveAngle = requires(Face face, T value) {
    revolve(face, Axis::Z(), value);
};

template <class T>
concept RotationAngle = requires(T value) {
    Transform::rotation(Axis::Z(), value);
};

static_assert(RectangleWidth<units::Length>);
static_assert(!RectangleWidth<double>);
static_assert(ExtrudeDistance<units::Length>);
static_assert(!ExtrudeDistance<double>);
static_assert(RevolveAngle<units::Angle>);
static_assert(!RevolveAngle<double>);
static_assert(RotationAngle<units::Angle>);
static_assert(!RotationAngle<double>);

int main() { return 0; }
