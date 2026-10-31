# v5.3 Typed Units Through the Public and Parametric API

v5.3 moves dimensional safety from a convenience overload into the architecture.

## Native C++ API

Geometry dimensions now require `cad::units::Length` and rotations require `cad::units::Angle`.
Use user-defined literals:

```cpp
using namespace cad::literals;

auto plate = cad::rectangle(80_mm, 50_mm);
auto body = cad::extrude(plate, 10_mm);
auto turned = cad::revolve(plate, cad::Axis::Z(), 90_deg);
auto rounded = cad::fillet(body, cad::select::edges(body), 2.5_mm);
```

The suffix describes the physical unit, not the storage type.  Therefore the API uses
`2.5_mm`, not `2.5_mmf`. Both integer and floating-point literals are supported.

Raw `double` overloads for these dimensional operations are intentionally no longer public.
The conversion to OCCT's unitless `double` values happens inside the implementation boundary.
Lengths are normalized to millimeters and angles to radians there.

## Parametric API

Feature specs now carry dimensional expressions:

- `LengthExpression` for width, height, radius, extrusion distance, fillet radius, shell thickness, ...
- `AngleExpression` for revolve angles
- `Expression` remains dimensionless

Document variables retain their type:

```cpp
using namespace cad::literals;

cad::param::Document doc;
doc.set_variable("width", 80_mm);
doc.set_variable("draft", 3_deg);
doc.set_variable("scale", 1.25);

auto half_width = cad::LengthExpression::variable("width") / 2.0;
auto double_draft = cad::AngleExpression::variable("draft") * 2.0;
```

Using an angle variable in a length expression is rejected during evaluation rather than
silently treating both as numbers.

## AI / serialization boundary

Text is still appropriate at the external boundary because JSON, LLMs, and configuration
files do not have C++ types:

```json
{
  "variables": {
    "width": "80 mm",
    "draft": "3 deg"
  }
}
```

The interpreter parses those strings immediately into `Length`, `Angle`, or dimensionless
values. Feature fields that require a length or angle reject unitless literals, so an LLM
cannot silently interpret `10` as either 10 mm or 10 inches.

The intended flow is:

```text
Native C++:  25_mm / 90_deg ----------------------┐
                                                   v
                                           Length / Angle
                                                   |
                                           typed expression
                                                   |
                                           parametric evaluator
                                                   |
                                         OCCT double boundary

LLM / JSON: "25 mm" / "90 deg" -> parser --------┘
```

## Additional typed APIs

v5.3 also types angle-bearing utility APIs such as:

```cpp
cad::Transform::rotation(cad::Axis::Z(), 45_deg);
cad::Location::rotation(cad::Axis::X(), 10_deg);
cad::select::parallel_to(edges, cad::Axis::Z(), 0.01_deg);
```

This makes unit safety consistent across construction, transforms, selectors, and the
parametric feature graph.
