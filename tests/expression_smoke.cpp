#include "cad/math/Expression.hpp"
#include <cmath>
#include <cstdlib>

int main() {
    using namespace cad;

    VariableTable vars;
    vars["a"] = 3.0;
    vars["b"] = 5.0;

    const Expression expr = (Expression::variable("a") + Expression::literal(2.0)) * Expression::variable("b");
    const double v = expr.evaluate(vars);

    return (std::abs(v - 25.0) < 1e-9) ? EXIT_SUCCESS : EXIT_FAILURE;
}
