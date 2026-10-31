# Parametric and AI Layer

This codebase supports three distinct but connected layers.

## 1. Direct modeling

Native C++ uses strongly typed dimensions:

```cpp
using namespace cad::literals;
auto profile = cad::rectangle(80_mm, 50_mm);
auto body = cad::extrude(profile, 10_mm);
auto turned = cad::revolve(profile, cad::Axis::Z(), 90_deg);
```

Strings are not part of the normal C++ modeling API.

## 2. Parametric modeling

`FeatureNode`s use typed `FeatureSpec` structs. Dimensional fields use
`LengthExpression` or `AngleExpression`, while ordinary `Expression` is dimensionless.

```cpp
using namespace cad::literals;

cad::param::Document doc;
doc.set_variable("width", 80_mm);
doc.set_variable("draft", 3_deg);

cad::RectangleSpec rectangle{
    .width = cad::LengthExpression::variable("width"),
    .height = 50_mm
};
```

The variable table stores `double`, `Length`, or `Angle` as distinct runtime values.
A dimension mismatch is diagnosed instead of silently becoming an incorrect CAD model.

## 3. AI-ready command layer

An LLM targets `cad::ai::DesignProgram`. Text values are appropriate here because this is
an external serialization boundary:

- `"80 mm"`
- `"2.5 cm"`
- `"90 deg"`
- `"$width"`

Dimensional command fields require an explicit unit when they contain a literal. A bare
`"10"` is rejected for a radius or extrusion distance. Program variables are parsed to
typed values before they enter the parametric document.

## Why this matters

A robust AI CAD stack should not expose the kernel directly to an LLM. It should separate:

- intent capture
- command normalization
- units/dimensional validation
- parametric evaluation
- geometry generation

The native and AI paths converge on the same `Length` / `Angle` and typed-expression
representation, so an AI-generated design does not bypass the safety guarantees of the C++ API.
