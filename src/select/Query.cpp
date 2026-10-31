#include "cad/select/Query.hpp"
#include "src/kernel_occt/ShapeData.hpp"

#include <BRepAdaptor_Curve.hxx>
#include <BRepGProp.hxx>
#include <GProp_GProps.hxx>
#include <TopAbs_ShapeEnum.hxx>
#include <TopExp_Explorer.hxx>
#include <TopoDS.hxx>
#include <TopoDS_Face.hxx>
#include <algorithm>
#include <cmath>
#include <ranges>
#include <vector>

namespace cad::select
{
    namespace
    {

        double face_area(const Face &face)
        {
            GProp_GProps props;
            BRepGProp::SurfaceProperties(TopoDS::Face(static_cast<const detail::OcctShapeData &>(*face.rep_handle()).shape_), props);
            return props.Mass();
        }

    } // namespace

    EdgeList edges(const Shape &shape)
    {
        EdgeList out;
        if (shape.is_null())
            return out;

        const auto &s = static_cast<const detail::OcctShapeData &>(*shape.rep_handle()).shape_;
        for (TopExp_Explorer ex(s, TopAbs_EDGE); ex.More(); ex.Next())
        {
            out.emplace_back(std::make_shared<detail::OcctShapeData>(ex.Current(), "Edge"));
        }
        return out;
    }

    FaceList faces(const Shape &shape)
    {
        FaceList out;
        if (shape.is_null())
            return out;

        const auto &s = static_cast<const detail::OcctShapeData &>(*shape.rep_handle()).shape_;
        for (TopExp_Explorer ex(s, TopAbs_FACE); ex.More(); ex.Next())
        {
            out.emplace_back(std::make_shared<detail::OcctShapeData>(ex.Current(), "Face"));
        }
        return out;
    }

    EdgeList parallel_to(const EdgeList &input, const Axis &axis, double angular_tolerance_rad)
    {
        EdgeList out;
        const Vec3 target = axis.direction().normalized();

        for (const auto &e : input)
        {
            if (e.is_null())
                continue;
            BRepAdaptor_Curve curve(TopoDS::Edge(static_cast<const detail::OcctShapeData &>(*e.rep_handle()).shape_));
            if (curve.GetType() != GeomAbs_Line)
                continue;
            gp_Dir dir = curve.Line().Direction();
            Vec3 edge_dir{dir.X(), dir.Y(), dir.Z()};
            edge_dir.normalize();

            const double c = std::abs(edge_dir.dot(target));
            const double angle = std::acos(std::clamp(c, -1.0, 1.0));
            if (angle <= angular_tolerance_rad)
            {
                out.push_back(e);
            }
        }
        return out;
    }

    FaceList max_area(const FaceList &input, std::size_t n)
    {
        auto tmp = input;
        std::ranges::sort(tmp, [](const Face &a, const Face &b)
                          { return face_area(a) > face_area(b); });
        if (n < tmp.size())
            tmp.resize(n);
        return tmp;
    }

} // namespace cad::select
