#include "cad/io/StepIO.hpp"
#include "cad/core/Exception.hpp"
#include "src/kernel_occt/ShapeData.hpp"

#include <utility>
#include <memory>
#include <IFSelect_ReturnStatus.hxx>
#include <STEPControl_Reader.hxx>
#include <STEPControl_Writer.hxx>
#include <TopoDS_Shape.hxx>

namespace cad::io {

Shape read_step(const std::filesystem::path& path) {
    STEPControl_Reader reader;
    const auto status = reader.ReadFile(path.string().c_str());
    if (status != IFSelect_RetDone) {
        throw core::KernelOperationError("STEP import failed: " + path.string());
    }

    const Standard_Integer transferred = reader.TransferRoots();
    if (transferred <= 0) {
        throw core::KernelOperationError("STEP import transferred no roots: " + path.string());
    }

    TopoDS_Shape shape = reader.OneShape();
    if (shape.IsNull()) {
        throw core::KernelOperationError("STEP import produced a null shape: " + path.string());
    }

    return Shape{std::make_shared<detail::OcctShapeData>(std::move(shape), "STEP:" + path.filename().string())};
}

void write_step(const Shape& shape, const std::filesystem::path& path) {
    if (shape.is_null()) {
        throw core::InvalidArgumentError("write_step() received a null shape.");
    }

    STEPControl_Writer writer;
    writer.Transfer(shape.rep_handle()->shape(), STEPControl_AsIs);
    const auto status = writer.Write(path.string().c_str());
    if (status != IFSelect_RetDone) {
        throw core::KernelOperationError("STEP export failed: " + path.string());
    }
}

} // namespace cad::io
