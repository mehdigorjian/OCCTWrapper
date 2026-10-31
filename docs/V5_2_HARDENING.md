# v5.2 Architecture Hardening

This revision focuses on correctness and public-API foundations before adding more OCCT surface area.

## Breaking / notable API changes

### Strong `Point` and `Vec`

`Point<Dim,T>` and `Vec<Dim,T>` are now distinct Eigen-backed types rather than aliases of the same `Eigen::Matrix` type.

```cpp
cad::Point3 p{1.0, 2.0, 3.0};
cad::Vec3 d{4.0, 0.0, 0.0};

auto q = p + d; // Point3
auto v = q - p; // Vec3
// p + q;        // intentionally does not compile
```

Use `.eigen()` when interoperating explicitly with Eigen:

```cpp
Eigen::Vector3d e = d.eigen();
cad::Vec3 d2{e};
```

### True interpolation is separate from approximation

`BSplineCurve2D::interpolate` and `BSplineCurve3D::interpolate` now use OCCT interpolation algorithms. `approximate` remains a separate operation.

```cpp
auto c = cad::BSplineCurve3D::interpolate(points, false, 1.0e-7);
auto a = cad::BSplineCurve3D::approximate(points, 3, 8);
```

`BSplineSurface::interpolate(points, u_periodic)` now uses the surface interpolation path rather than the approximation constructor.

### Checked topology conversion

Generic `Shape` values can be converted to concrete topology only through checked casts:

```cpp
using namespace cad::literals;
cad::Shape s = cad::box(10_mm, 20_mm, 30_mm);
cad::Solid solid = s.as_solid();
// s.as_face(); // throws cad::core::TopologyError
```

Concrete `Edge`, `Wire`, `Face`, and `Solid` constructors also reject incompatible OCCT topology.

### Parametric dependency invalidation

`Document` now tracks reverse dependencies. Editing a feature invalidates that feature and all downstream dependents. The evaluator also detects dependency cycles and reports them as `EvaluationError` instead of recursing indefinitely.

### `Curve2D` enters the sketch workflow

A closed `Curve2D` can now be added directly to a `Sketch` / `SketchBuilder`. It is lifted onto the sketch plane only when converted to BREP topology.

```cpp
auto profile = cad::BSplineCurve2D::interpolate(points, true);
auto sketch = cad::SketchBuilder{}
    .on(cad::Plane::XY())
    .add(profile)
    .build();
```

### Unit-aware parametric / AI ingress

v5.2 introduced unit-aware ingress, but normalized dimensional values into the scalar expression core. **v5.3 supersedes that design** with `LengthExpression` / `AngleExpression` and typed document variables; see `V5_3_TYPED_UNITS.md`.

## Correctness fixes

- corrected U/V indexing when reading a non-square OCCT B-spline surface control net and weight grid;
- added knot/pole validation before creating explicit B-spline definitions;
- separated interpolation and approximation helpers in the private OCCT bridge;
- moved `OccBuilders.hpp` out of the installed public include tree;
- configured the spdlog fallback to use the already-required external `fmt` dependency.

## Added regression tests

- `math_types_smoke.cpp` — Point/Vec type safety and Eigen round-trip;
- `param_graph_smoke.cpp` — downstream invalidation and cycle detection;
- `topology_cast_smoke.cpp` — checked topology casts;
- `bspline_surface_indexing_smoke.cpp` — non-square U/V control-grid round-trip;
- `bspline_curve_interpolation_smoke.cpp` — real 2D/3D interpolation paths;
- `ai_units_smoke.cpp` — AI unit-literal normalization.

## Still intentionally deferred

This hardening pass does **not** attempt to solve stable topological naming, full dimensional-analysis expressions, multi-curve sketch constraint solving, or all OCCT modeling operations. Those should be built after the foundations above are verified on supported OCCT versions.
