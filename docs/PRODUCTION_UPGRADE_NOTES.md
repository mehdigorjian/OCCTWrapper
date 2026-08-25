# Production Upgrade Notes

This branch focuses on raising the project from an API scaffold toward a production-oriented CAD framework.

## Added modules

### `cad/units`

Adds explicit `Length` and `Angle` wrappers with user-defined literals:

```cpp
using namespace cad::literals;
auto h = 10_mm;
auto a = 90_deg;
```

This keeps the simple `double` API alive while letting production code avoid unit mistakes.

### `cad/diagnostics`

Adds `diagnostics::analyze(shape)` returning a `ShapeReport` with:

- OCCT BRep validity
- topology counts
- bounding box
- area and volume
- tolerance statistics
- issue list
- degenerate-edge warnings

This is the beginning of the validation layer needed for AI-CAD, dental/CAM, imported STEP repair, and automated pipelines.

### `cad/healing`

Adds:

- `healing::sew(...)`
- `healing::fix_shape(...)`
- `healing::heal(...)`

The default healing pipeline runs sewing and `ShapeFix_Shape`, then compares diagnostics before and after.

### `cad/io`

Adds import:

- `io::read_step(...)`
- `io::read_stl(...)`

The project previously only exported STEP/STL.

### CMake packaging

Adds install/export rules so downstream projects can use:

```cmake
find_package(cadpp CONFIG REQUIRED)
target_link_libraries(app PRIVATE cadpp::cadpp)
```

## What this improves

Previous estimate:

- 7/10 as a modern OCCT API scaffold
- 4/10 as a production-ready CAD framework

Updated estimate after these changes:

- 8/10 as a modern OCCT API scaffold
- 5.5–6/10 as a production-oriented CAD framework starter

The production score is still not higher because the project still needs real topological naming, more detailed issue extraction, more modeling operations, serialization, stronger round-trip tests, and self-intersection detection.

## Recommended next work

1. Add stable subshape identity/topological naming.
2. Add detailed BRepCheck status extraction instead of a single validity flag.
3. Add self-intersection diagnostics.
4. Implement chamfer, shell, loft.
5. Add STEP round-trip and healing regression tests.
6. Add Python bindings only after the C++ API is more stable.
