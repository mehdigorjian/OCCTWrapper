#include "cad/topology/Primitives.hpp"
#include "src/kernel_occt/Conversions.hpp"
#include "src/kernel_occt/ShapeData.hpp"
#include "cad/core/Exception.hpp"

#include <memory>
#include <BRepBuilderAPI_MakeEdge.hxx>
#include <BRepBuilderAPI_MakeFace.hxx>
#include <BRepBuilderAPI_MakeWire.hxx>
#include <BRepPrimAPI_MakeBox.hxx>
#include <BRepPrimAPI_MakeCylinder.hxx>
#include <GC_MakeCircle.hxx>
#include <Geom_Circle.hxx>
#include <gp_Pnt.hxx>
#include <gp_Ax2.hxx>

namespace cad {

Face rectangle(double width, double height, const Plane& plane) {
    const double hw = 0.5 * width;
    const double hh = 0.5 * height;
    const auto x = plane.x_dir();
    const auto y = plane.y_dir();
    const auto o = plane.origin();

    const Point3 p0 = o + (-hw * x) + (-hh * y);
    const Point3 p1 = o + ( hw * x) + (-hh * y);
    const Point3 p2 = o + ( hw * x) + ( hh * y);
    const Point3 p3 = o + (-hw * x) + ( hh * y);

    BRepBuilderAPI_MakeWire w;
    w.Add(BRepBuilderAPI_MakeEdge(detail::to_occt(p0), detail::to_occt(p1)));
    w.Add(BRepBuilderAPI_MakeEdge(detail::to_occt(p1), detail::to_occt(p2)));
    w.Add(BRepBuilderAPI_MakeEdge(detail::to_occt(p2), detail::to_occt(p3)));
    w.Add(BRepBuilderAPI_MakeEdge(detail::to_occt(p3), detail::to_occt(p0)));

    BRepBuilderAPI_MakeFace f(w.Wire());
    return Face{std::make_shared<detail::OcctShapeData>(f.Face(), "RectangleFace")};
}

Face circle(double radius, const Plane& plane) {
    gp_Ax2 ax = detail::to_occt(plane);
    Handle(Geom_Circle) gc = GC_MakeCircle(ax, radius);
    BRepBuilderAPI_MakeEdge e(gc);
    BRepBuilderAPI_MakeWire w(e.Edge());
    BRepBuilderAPI_MakeFace f(w.Wire());
    return Face{std::make_shared<detail::OcctShapeData>(f.Face(), "CircleFace")};
}

Solid box(double width, double depth, double height, const Point3& base_corner) {
    BRepPrimAPI_MakeBox mk(detail::to_occt(base_corner), width, depth, height);
    mk.Build();
    if (!mk.IsDone()) {
        throw core::KernelOperationError("OCCT box primitive failed.");
    }
    return Solid{std::make_shared<detail::OcctShapeData>(mk.Solid(), "Box")};
}

Solid cylinder(double radius, double height, const Axis& axis) {
    gp_Ax2 ax(detail::to_occt(axis.origin()), detail::to_occt_dir(axis.direction()));
    BRepPrimAPI_MakeCylinder mk(ax, radius, height);
    mk.Build();
    if (!mk.IsDone()) {
        throw core::KernelOperationError("OCCT cylinder primitive failed.");
    }
    return Solid{std::make_shared<detail::OcctShapeData>(mk.Solid(), "Cylinder")};
}

} // namespace cad
