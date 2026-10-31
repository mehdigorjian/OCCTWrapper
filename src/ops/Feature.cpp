#include "cad/ops/Feature.hpp"
#include "cad/core/Exception.hpp"
#include "src/kernel_occt/Conversions.hpp"
#include "src/kernel_occt/ShapeData.hpp"

#include <BRepFilletAPI_MakeFillet.hxx>
#include <BRepPrimAPI_MakePrism.hxx>
#include <BRepPrimAPI_MakeRevol.hxx>
#include <TopAbs_ShapeEnum.hxx>
#include <TopExp_Explorer.hxx>
#include <TopoDS.hxx>
#include <TopoDS_Face.hxx>
#include <TopoDS_Solid.hxx>
#include <type_traits>

namespace cad
{

    namespace
    {

        TopoDS_Face extract_face(const TopoDS_Shape &shape)
        {
            if (shape.ShapeType() == TopAbs_FACE)
            {
                return TopoDS::Face(shape);
            }

            TopoDS_Face candidate;
            std::size_t count = 0;
            for (TopExp_Explorer ex(shape, TopAbs_FACE); ex.More(); ex.Next())
            {
                candidate = TopoDS::Face(ex.Current());
                ++count;
                if (count > 1)
                    break;
            }

            if (count == 1)
            {
                return candidate;
            }
            throw core::InvalidArgumentError("Feature operation expected a face-compatible shape.");
        }

        TopoDS_Solid extract_solid(const TopoDS_Shape &shape)
        {
            if (shape.ShapeType() == TopAbs_SOLID)
            {
                return TopoDS::Solid(shape);
            }

            TopoDS_Solid candidate;
            std::size_t count = 0;
            for (TopExp_Explorer ex(shape, TopAbs_SOLID); ex.More(); ex.Next())
            {
                candidate = TopoDS::Solid(ex.Current());
                ++count;
                if (count > 1)
                    break;
            }

            if (count == 1)
            {
                return candidate;
            }
            throw core::InvalidArgumentError("Feature operation expected a solid-compatible shape.");
        }

    } // namespace

    Solid extrude(const Face &face, double distance, const Vec3 &direction)
    {
        if (face.is_null())
        {
            throw core::InvalidArgumentError("extrude() received a null face.");
        }
        gp_Vec vec(direction.x() * distance, direction.y() * distance, direction.z() * distance);
        const auto &s = static_cast<const detail::OcctShapeData &>(*face.rep_handle()).shape_;
        const auto base_face = extract_face(s);
        BRepPrimAPI_MakePrism op(base_face, vec, true, true);
        op.Build();
        if (!op.IsDone())
            throw core::KernelOperationError("OCCT prism/extrude failed.");
        const auto out_solid = extract_solid(op.Shape());
        return Solid{std::make_shared<detail::OcctShapeData>(out_solid, "Extrude")};
    }

    Shape revolve(const Face &face, const Axis &axis, double radians)
    {
        if (face.is_null())
        {
            throw core::InvalidArgumentError("revolve() received a null face.");
        }
        const auto &s = static_cast<const detail::OcctShapeData &>(*face.rep_handle()).shape_;
        BRepPrimAPI_MakeRevol op(s, detail::to_occt(axis), radians, true);
        op.Build();
        if (!op.IsDone())
            throw core::KernelOperationError("OCCT revolve failed.");
        return Shape{std::make_shared<detail::OcctShapeData>(op.Shape(), "Revolve")};
    }

    Solid fillet(const Solid &solid, const EdgeList &edges, double radius)
    {
        if (solid.is_null())
        {
            throw core::InvalidArgumentError("fillet() received a null solid.");
        }
        const auto &input_shape = static_cast<const detail::OcctShapeData &>(*solid.rep_handle()).shape_;
        auto mk = BRepFilletAPI_MakeFillet(extract_solid(input_shape));
        for (const auto &e : edges)
        {
            if (e.is_null())
                continue;
            mk.Add(radius, TopoDS::Edge(static_cast<const detail::OcctShapeData &>(*e.rep_handle()).shape_));
        }
        mk.Build();
        if (!mk.IsDone())
            throw core::KernelOperationError("OCCT fillet failed.");
        const auto out_solid = extract_solid(mk.Shape());
        return Solid{std::make_shared<detail::OcctShapeData>(out_solid, "Fillet")};
    }

    Shape chamfer(const Shape &, const EdgeList &, double)
    {
        throw core::NotImplementedError("chamfer() is declared for API completeness but not implemented yet.");
    }

    Shape shell(const Shape &, const FaceList &, double)
    {
        throw core::NotImplementedError("shell() is declared for API completeness but not implemented yet.");
    }

    Shape loft(const std::vector<Wire> &, bool)
    {
        throw core::NotImplementedError("loft() is declared for API completeness but not implemented yet.");
    }

    std::string feature_name(const FeatureSpec &spec)
    {
        return std::visit(
            [](const auto &s) -> std::string
            {
                using T = std::decay_t<decltype(s)>;
                if constexpr (std::is_same_v<T, RectangleSpec>)
                    return "Rectangle";
                if constexpr (std::is_same_v<T, CircleSpec>)
                    return "Circle";
                if constexpr (std::is_same_v<T, ExtrudeSpec>)
                    return "Extrude";
                if constexpr (std::is_same_v<T, RevolveSpec>)
                    return "Revolve";
                if constexpr (std::is_same_v<T, FilletSpec>)
                    return "Fillet";
                if constexpr (std::is_same_v<T, BooleanSpec>)
                    return "Boolean";
                if constexpr (std::is_same_v<T, TransformSpec>)
                    return "Transform";
                if constexpr (std::is_same_v<T, ChamferSpec>)
                    return "Chamfer";
                if constexpr (std::is_same_v<T, ShellSpec>)
                    return "Shell";
                if constexpr (std::is_same_v<T, LoftSpec>)
                    return "Loft";
                return "Unknown";
            },
            spec);
    }

} // namespace cad
