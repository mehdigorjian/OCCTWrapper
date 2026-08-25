#pragma once
#include <memory>
#include <string>
#include <TopoDS_Shape.hxx>

namespace cad::detail {

struct ShapeData {
    virtual ~ShapeData() = default;
    virtual const TopoDS_Shape& shape() const = 0;
    virtual std::shared_ptr<ShapeData> transformed(const TopoDS_Shape& moved) const = 0;
    virtual std::string label() const = 0;
};

struct OcctShapeData final : ShapeData {
    explicit OcctShapeData(TopoDS_Shape s, std::string l = "Shape")
        : shape_(std::move(s)), label_(std::move(l)) {}

    const TopoDS_Shape& shape() const override { return shape_; }
    std::shared_ptr<ShapeData> transformed(const TopoDS_Shape& moved) const override {
        return std::make_shared<OcctShapeData>(moved, label_);
    }
    std::string label() const override { return label_; }

    TopoDS_Shape shape_;
    std::string label_;
};

} // namespace cad::detail
