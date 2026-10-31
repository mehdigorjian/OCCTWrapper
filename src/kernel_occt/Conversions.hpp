#pragma once
#include <gp_Ax1.hxx>
#include <gp_Ax2.hxx>
#include <gp_Ax3.hxx>
#include <gp_Pln.hxx>
#include <gp_Dir.hxx>
#include <gp_Pnt.hxx>
#include <gp_Trsf.hxx>
#include "cad/geom/Axis.hpp"
#include "cad/geom/Plane.hpp"
#include "cad/geom/Transform.hpp"

namespace cad::detail {

inline gp_Pnt to_occt(const cad::Point3& p) {
    return gp_Pnt(p.x(), p.y(), p.z());
}

inline gp_Dir to_occt_dir(const cad::Vec3& v) {
    return gp_Dir(v.x(), v.y(), v.z());
}

inline gp_Ax1 to_occt(const cad::Axis& a) {
    return gp_Ax1(to_occt(a.origin()), to_occt_dir(a.direction()));
}

inline gp_Ax2 to_occt(const cad::Plane& p) {
    return gp_Ax2(to_occt(p.origin()), to_occt_dir(p.normal()), to_occt_dir(p.x_dir()));
}

inline gp_Pln to_occt_plane(const cad::Plane& p) {
    return gp_Pln(gp_Ax3(to_occt(p.origin()), to_occt_dir(p.normal()), to_occt_dir(p.x_dir())));
}

inline gp_Trsf to_occt(const cad::Transform& t) {
    const auto m = t.eigen().matrix();
    gp_Trsf trsf;
    trsf.SetValues(
        m(0,0), m(0,1), m(0,2), m(0,3),
        m(1,0), m(1,1), m(1,2), m(1,3),
        m(2,0), m(2,1), m(2,2), m(2,3)
    );
    return trsf;
}

} // namespace cad::detail
