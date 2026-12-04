#pragma once
#include "walk/grid.hpp"

namespace walk {
/**
 * @brief Stores the harmonic solution and solver convergence information.
 */
struct Field {
    std::vector<double> values; ///< Exit-A probabilities; NaN for walls and unreachable transient cells.
    std::size_t iterations; ///< Number of solver iterations performed.
    double residual_norm; ///< Final Euclidean norm of the residual.
};

/**
 * @brief Solves the discrete Dirichlet problem on transient cells reachable from S.
 *
 * Computes the probability of reaching exit A before exit B using the
 * conjugate gradient method, with boundary values 1 at A and 0 at B.
 * @param grid Grid representing the random walk environment.
 * @param tolerance Required residual norm tolerance, strictly between 0 and 1.
 * @param max_iterations Maximum number of solver iterations, greater than zero.
 * @return Probability field and solver convergence information.
 * @throws std::invalid_argument If the tolerance or iteration limit is invalid.
 * @throws std::runtime_error If the solver reaches its iteration limit or encounters a numerical failure.
 */
Field harmonic(const Grid& grid, double tolerance = 1e-10, std::size_t max_iterations = 20000);
}
