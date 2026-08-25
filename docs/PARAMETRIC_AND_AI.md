# Parametric and AI Layer

This codebase now supports three distinct but connected layers.

## 1. Direct modeling
You call `rectangle`, `circle`, `extrude`, `fillet`, and booleans directly.

## 2. Parametric modeling
You create `FeatureNode`s using typed `FeatureSpec` structs:

- `RectangleSpec`
- `CircleSpec`
- `ExtrudeSpec`
- `RevolveSpec`
- `FilletSpec`
- `BooleanSpec`
- `TransformSpec`

These nodes live in a `cad::param::Document` and are evaluated by `cad::param::Evaluator`.

## 3. AI-ready command layer
An LLM should target `cad::ai::DesignProgram`.
That layer uses simple named references and scalar expressions such as:

- `"80"`
- `"$width"`

The current interpreter intentionally supports only numeric literals and `$variable` references.
That keeps the bridge small and reliable while the core architecture matures.

## Why this matters

A good AI CAD stack should not directly expose the kernel to the LLM.
Instead it should separate:

- intent capture
- command normalization
- validation
- parametric evaluation
- geometry generation

That gives you a safer, more debuggable system.
