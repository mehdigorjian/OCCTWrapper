#pragma once
#include <memory>
#include <string>
#include <Geom_Curve.hxx>
#include <Geom2d_Curve.hxx>

namespace cad::detail {

struct Curve2DData {
    virtual ~Curve2DData() = default;
    virtual const Handle(Geom2d_Curve)& curve() const = 0;
    virtual std::string label() const = 0;
};

struct OcctCurve2DData final : Curve2DData {
    explicit OcctCurve2DData(Handle(Geom2d_Curve) c, std::string l = "Curve2D")
        : curve_(std::move(c)), label_(std::move(l)) {}

    const Handle(Geom2d_Curve)& curve() const override { return curve_; }
    std::string label() const override { return label_; }

    Handle(Geom2d_Curve) curve_;
    std::string label_;
};

struct Curve3DData {
    virtual ~Curve3DData() = default;
    virtual const Handle(Geom_Curve)& curve() const = 0;
    virtual std::string label() const = 0;
};

struct OcctCurve3DData final : Curve3DData {
    explicit OcctCurve3DData(Handle(Geom_Curve) c, std::string l = "Curve3D")
        : curve_(std::move(c)), label_(std::move(l)) {}

    const Handle(Geom_Curve)& curve() const override { return curve_; }
    std::string label() const override { return label_; }

    Handle(Geom_Curve) curve_;
    std::string label_;
};

} // namespace cad::detail
