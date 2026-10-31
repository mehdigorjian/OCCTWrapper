# cadpp

`cadpp` is a modern C++20 CAD framework starter built on Open CASCADE Technology (OCCT). It aims to provide a cleaner developer-facing API for CAD, geometry-processing, AI-CAD, dental/CAM, and computational-design pipelines.

The project deliberately separates:

- **Strong Eigen-backed math**: distinct `Point3` / `Vec3` types, matrices, transforms
- **CAD semantics**: `Curve2D`, `Curve3D`, `Surface`, `Edge`, `Wire`, `Face`, `Solid`
- **OCCT implementation details**: hidden in `src/kernel_occt`
- **Production-oriented services**: import/export, diagnostics, healing, units, tests, packaging

## What changed in v5.3 typed-units hardening

v5.3 keeps the v5.2 architecture hardening and makes physical dimensions first-class throughout the native and parametric APIs:

- native dimensional operations now require `Length` / `Angle`; raw `double` overloads are no longer public
- both integer and floating literals work naturally: `10_mm`, `2.5_mm`, `90_deg`, `1.57_rad`
- `LengthExpression` / `AngleExpression` preserve dimensions through the parametric graph
- document variables retain whether they are scalar, length, or angle values
- wrong-dimension variable use is rejected during evaluation
- strings such as `"2.5 cm"` / `"90 deg"` are confined to the AI/serialization boundary
- AI dimensional fields require explicit units for literal values
- transform rotations and angular selectors now use `Angle` too
- `Point<Dim>` and `Vec<Dim>` remain **distinct strong Eigen-backed types**
- real B-spline **interpolation** is separated from approximation
- corrected B-spline surface U/V control-grid readback for non-square surfaces
- added knot/pole validation before explicit B-spline construction
- parametric edits now invalidate all downstream cached features
- parametric evaluation detects dependency cycles
- generic `Shape` -> `Edge/Wire/Face/Solid` conversion is checked
- closed `Curve2D` profiles can be added directly to a sketch
- parametric and AI scalar ingress accepts normalized length/angle values and unit literals
- OCCT builder internals are no longer installed as part of the public headers
- added regression tests for the above architectural fixes

The earlier units, STEP/STL I/O, diagnostics, healing, primitive solids, umbrella header, and installable CMake package remain in place. See `docs/V5_3_TYPED_UNITS.md` for the typed-units design and `docs/V5_2_HARDENING.md` for the earlier architecture pass.

## Core dependencies

Required:

- C++20
- Open CASCADE Technology / OpenCASCADE
- Eigen3
- fmt
- spdlog

Optional:

- nlohmann_json, detected automatically when available

## Build

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCADPP_BUILD_EXAMPLES=ON
cmake --build build --parallel
```

With tests:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DCADPP_BUILD_TESTS=ON
cmake --build build -j
ctest --test-dir build --output-on-failure
```

Install:

```bash
cmake --install build --prefix /your/prefix
```

Then consume from another CMake project:

```cmake
find_package(cadpp CONFIG REQUIRED)
target_link_libraries(my_app PRIVATE cadpp::cadpp)
```

If your OCCT installation does not expose a compatible `OpenCASCADEConfig.cmake`, adapt the `find_package(OpenCASCADE ...)` block in `CMakeLists.txt` to your local package manager layout.

On macOS/Homebrew, see [`docs/MACOS_BUILD.md`](docs/MACOS_BUILD.md) for the recommended dependency/configuration recipe, including the keg-only `eigen@3` prefix.

## Example: modern units + direct modeling

```cpp
#include <cad/cadpp.hpp>

int main() {
    using namespace cad;
    using namespace cad::literals;

    Sketch sketch = SketchBuilder{}
        .on(Plane::XY())
        .add(rectangle(80_mm, 50_mm))
        .subtract(circle(8_mm).at({-20.0, 0.0, 0.0}))
        .subtract(circle(8_mm).at({ 20.0, 0.0, 0.0}))
        .build();

    Solid part = extrude(sketch.build_face(), 10_mm);
    auto z_edges = select::parallel_to(select::edges(part), Axis::Z());
    part = fillet(part, z_edges, 2_mm);

    io::write_step(part, "bracket.step");
}
```

## Example: import, diagnose, heal, export

```cpp
#include <cad/cadpp.hpp>
#include <iostream>

int main() {
    using namespace cad;
    using namespace cad::literals;

    Shape imported = io::read_step("input.step");

    auto before = diagnostics::analyze(imported);
    std::cout << before.summary() << '\n';

    healing::HealOptions options;
    options.sewing_tolerance = 0.01_mm;
    options.max_tolerance = 0.1_mm;

    auto result = healing::heal(imported, options);
    std::cout << result.after.summary() << '\n';

    io::write_step(result.shape, "clean.step");
}
```

## Public API layers

- `cad/core` — errors, logging
- `cad/math` — strong Eigen-backed points/vectors and expressions
- `cad/units` — length and angle safety layer
- `cad/geom` — planes, axes, transforms
- `cad/geometry` — curves, surfaces, B-splines
- `cad/topology` — shape/topology wrappers and primitives
- `cad/sketch` — workplane sketching API
- `cad/ops` — modeling operations and feature specs
- `cad/select` — topology selectors
- `cad/io` — STEP/STL import/export
- `cad/diagnostics` — validity, measurements, topology/tolerance reports
- `cad/healing` — sewing and shape-fix operations
- `cad/param` — parametric document and evaluator
- `cad/ai` — normalized command schema for LLM/AI-CAD workflows

## What is implemented vs declared

Implemented:

- rectangle and circle faces
- box and cylinder solids
- sketch boolean composition
- extrude, revolve, fillet
- shape booleans
- topology selectors
- STEP/STL import and export
- diagnostics and basic healing
- parametric evaluation for rectangle, circle, extrude, revolve, fillet, boolean, transform
- AI-to-document conversion scaffold

Declared but still intentionally incomplete:

- chamfer
- shell
- loft

Those currently throw `cad::core::NotImplementedError` so the public API can stabilize while the OCCT implementation is filled in.

## Recommended next production upgrades

After the v5.3 typed-units pass, the biggest remaining items are:

1. Real topological naming and stable subshape references
2. More detailed BRepCheck issue extraction per face/edge/wire
3. Self-intersection checking using OCCT Boolean/DS tools or CGAL-assisted mesh checks
4. More robust import healing presets for STEP, STL, dental meshes, and AI-generated CAD
5. Round-trip tests: STEP import/export, healing validity, boolean validity, fillet failure cases
6. Python bindings after the C++ API stabilizes

## Current positioning

After these changes, the project is closer to:

- **8/10 as a modern OCCT API scaffold**
- **5.5–6/10 as a production-oriented CAD framework starter**

It is still not a finished production CAD kernel wrapper, but it now contains the correct production-facing modules: units, import, diagnostics, healing, tests, and installable packaging.
