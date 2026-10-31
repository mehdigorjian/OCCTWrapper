# Architecture Notes

## Public API philosophy

`cadpp` follows a hybrid design:

- **CGAL-like math ergonomics** with distinct strong `Point<Dim>` and `Vec<Dim>` types backed by Eigen
- **OCCT-like CAD semantics** for curves, surfaces, sketches, and BREP topology
- **A hidden OCCT bridge** so user code does not depend on `gp_*`, `Geom_*`, `Geom2d_*`, or `TopoDS_*`
- **Production-oriented service modules** for diagnostics, healing, units, and import/export

The public surface is intentionally split into:

- `cad::Point<Dim>` / `cad::Vec<Dim>` for type-safe lightweight math (`Point - Point -> Vec`, `Point + Vec -> Point`)
- `cad::units::Length` / `cad::units::Angle` for dimension-safe native API calls
- `cad::Curve2D`, `cad::Curve3D`, `cad::Surface` for geometric entities
- `cad::Edge`, `cad::Wire`, `cad::Face`, `cad::Solid` for topology
- `cad::diagnostics` and `cad::healing` for production CAD workflows

## Why Eigen?

Eigen is used for supplemental math, transforms, optimization helpers, and later solver-heavy modules. `Point` and `Vec` wrap Eigen storage but remain distinct public types. OCCT remains the geometry/BREP kernel.

This avoids turning Eigen into a CAD kernel and avoids leaking raw OCCT primitives into the application API.

## Why units?

OCCT shapes are unitless, but real CAD workflows are not. A `double`-only API makes it easy to confuse millimeters, meters, inches, and radians. `cad::units` keeps the core simple while allowing calls like:

```cpp
using namespace cad::literals;
auto part = extrude(profile, 10_mm);
auto turned = revolve(profile, Axis::Z(), 90_deg);
```

Internally, length values are passed to OCCT as millimeters by convention, and angles are passed as radians.

## Why diagnostics and healing belong in the core library

Most CAD-as-code libraries focus on construction. Production systems also need to answer:

- Is the BREP valid?
- How many faces/edges/solids exist?
- What are the shape tolerances?
- Does the imported STEP file need sewing?
- Did healing improve or damage the shape?
- Can this result be safely sent to CAM, dental tooling, meshing, or simulation?

That is why the improved architecture adds:

- `cad/diagnostics` for report generation
- `cad/healing` for sewing and shape-fix passes

These modules are the beginning of a robust engineering layer, not just a modeling DSL.

## Updated layering

- `cad/core` — errors, logging, config
- `cad/math` — Eigen-backed points/vectors, dimensionless expressions, and typed quantity expressions
- `cad/units` — length/angle wrappers and literals
- `cad/geom` — planes, axes, transforms, frames, locations
- `cad/geometry` — `Curve2D`, `Curve3D`, `Surface`, spline/analytic geometry
- `cad/topology` — `Shape`, `Edge`, `Wire`, `Face`, `Solid`, primitives
- `cad/sketch` — workplane sketching API
- `cad/ops` — modeling algorithms and feature-level operations
- `cad/select` — queries and selectors
- `cad/io` — STEP/STL import/export seams
- `cad/diagnostics` — validity, topology counts, tolerance stats, bounds, properties
- `cad/healing` — sewing and OCCT shape-fix operations
- `cad/param` — parametric document and evaluator
- `cad/ai` — LLM-facing normalized command layer
- `src/kernel_occt` — all OCCT-specific adapters and builders

## v5.2 correctness boundaries

Before adding more OCCT algorithms, v5.2 hardens several seams:

- interpolation and approximation are separate operations;
- B-spline U/V control-grid indexing is regression-tested on non-square grids;
- topology downcasts are checked;
- parametric cache invalidation propagates downstream;
- evaluator recursion is cycle-safe;
- closed `Curve2D` profiles can enter the sketch workflow directly;
- parametric features retain `LengthExpression` / `AngleExpression` dimensions until the OCCT boundary;
- AI/serialization inputs use unit strings only at ingress and are parsed immediately to typed values.

The private OCCT adapter remains under `src/kernel_occt`; application code should not depend on raw `gp_*`, `Geom_*`, `Geom2d_*`, or `TopoDS_*` types.

## v5-style flow

User/API command
-> typed CAD operation
-> OCCT-backed topology
-> diagnostics report
-> optional healing
-> validation
-> export/viewer/downstream manufacturing

For AI-CAD workflows:

User text
-> LLM
-> normalized command schema (`cad::ai`)
-> interpreter / validation
-> typed feature nodes (`cad::param`)
-> evaluator
-> OCCT-backed geometry
-> diagnostics/healing
-> export/viewer/downstream manufacturing

## Next hard problems

1. Stable subshape references / topological naming
2. Richer analytic geometry wrappers
3. Trimmed surfaces and p-curves
4. Detailed BRepCheck issue mapping
5. Self-intersection checks
6. Document serialization and replay
7. Viewer + selection bridge
8. OCAF integration or a custom persistent history model
