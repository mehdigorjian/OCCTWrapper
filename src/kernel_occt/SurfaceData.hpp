#pragma once
#include <memory>
#include <string>
#include <Geom_Surface.hxx>

namespace cad::detail {

struct SurfaceData {
    virtual ~SurfaceData() = default;
    virtual const Handle(Geom_Surface)& surface() const = 0;
    virtual std::string label() const = 0;
};

struct OcctSurfaceData final : SurfaceData {
    explicit OcctSurfaceData(Handle(Geom_Surface) s, std::string l = "Surface")
        : surface_(std::move(s)), label_(std::move(l)) {}

    const Handle(Geom_Surface)& surface() const override { return surface_; }
    std::string label() const override { return label_; }

    Handle(Geom_Surface) surface_;
    std::string label_;
};

} // namespace cad::detail
