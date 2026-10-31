#include "cad/io/StlIO.hpp"
#include "cad/core/Exception.hpp"
#include "src/kernel_occt/ShapeData.hpp"

#include <BRepMesh_IncrementalMesh.hxx>
#include <StlAPI_Reader.hxx>
#include <StlAPI_Writer.hxx>
#include <TopoDS_Shape.hxx>
#include <memory>
#include <utility>

namespace cad::io
{

    Shape read_stl(const std::filesystem::path &path)
    {
        StlAPI_Reader reader;
        TopoDS_Shape shape;
        if (!reader.Read(shape, path.string().c_str()) || shape.IsNull())
        {
            throw core::KernelOperationError("STL import failed: " + path.string());
        }
        return Shape{std::make_shared<detail::OcctShapeData>(std::move(shape), "STL:" + path.filename().string())};
    }

    void write_stl(const Shape &shape, const std::filesystem::path &path, bool ascii)
    {
        if (shape.is_null())
        {
            throw core::InvalidArgumentError("write_stl() received a null shape.");
        }

        // Ensure the shape has triangulation data before STL export.
        BRepMesh_IncrementalMesh mesher(shape.rep_handle()->shape(), 0.1, false, 0.5, true);
        mesher.Perform();

        StlAPI_Writer writer;
        writer.ASCIIMode() = ascii;
        if (!writer.Write(shape.rep_handle()->shape(), path.string().c_str()))
        {
            throw core::KernelOperationError("STL export failed: " + path.string());
        }
    }

} // namespace cad::io
