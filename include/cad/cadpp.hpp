#pragma once

// Public convenience umbrella header for applications and examples.
// For larger builds, prefer including only the needed module headers.

#include "cad/core/Exception.hpp"
#include "cad/core/Logger.hpp"

#include "cad/math/Types.hpp"
#include "cad/math/VariableValue.hpp"
#include "cad/math/Expression.hpp"
#include "cad/math/QuantityExpression.hpp"

#include "cad/units/Units.hpp"

#include "cad/geom/Axis.hpp"
#include "cad/geom/Plane.hpp"
#include "cad/geom/Transform.hpp"

#include "cad/geometry/Curve2D.hpp"
#include "cad/geometry/Curve3D.hpp"
#include "cad/geometry/BSplineCurve2D.hpp"
#include "cad/geometry/BSplineCurve3D.hpp"
#include "cad/geometry/Surface.hpp"
#include "cad/geometry/BSplineSurface.hpp"

#include "cad/topology/Shape.hpp"
#include "cad/topology/Primitives.hpp"

#include "cad/sketch/Sketch.hpp"

#include "cad/ops/Boolean.hpp"
#include "cad/ops/Feature.hpp"
#include "cad/ops/Parameters.hpp"

#include "cad/select/Query.hpp"

#include "cad/io/StepIO.hpp"
#include "cad/io/StlIO.hpp"

#include "cad/diagnostics/ShapeAnalysis.hpp"
#include "cad/healing/Healing.hpp"

#include "cad/param/FeatureNode.hpp"
#include "cad/param/Document.hpp"
#include "cad/param/Evaluator.hpp"

#include "cad/ai/PromptSchema.hpp"
#include "cad/ai/Interpreter.hpp"
