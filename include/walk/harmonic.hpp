#pragma once
#include "walk/grid.hpp"

namespace walk {
struct Field {
    std::vector<double> values;
    std::size_t iterations;
    double residual_norm;
};
// Solve the discrete Dirichlet problem on transient cells reachable from S.
Field harmonic(const Grid& grid, double tolerance = 1e-10, std::size_t max_iterations = 20000);
}
