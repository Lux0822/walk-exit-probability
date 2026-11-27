#include "walk/harmonic.hpp"
#include <cmath>
#include <limits>
#include <numeric>
#include <stdexcept>

namespace walk {
namespace {
using Vector = std::vector<double>;

void multiply(const Grid& grid, const Vector& x, Vector& product) {
    for (auto cell : grid.interior()) {
        const auto& adjacent = grid.neighbors(cell);
        double value = static_cast<double>(adjacent.size()) * x[cell];
        for (auto neighbor : adjacent) value -= x[neighbor]; // Exit coordinates of x are zero.
        product[cell] = value;
    }
}

double dot(const Vector& a, const Vector& b) {
    return std::inner_product(a.begin(), a.end(), b.begin(), 0.0);
}
}

Field harmonic(const Grid& grid, double tolerance, std::size_t max_iterations) {
    if (!std::isfinite(tolerance) || tolerance <= 0 || tolerance >= 1)
        throw std::invalid_argument("Residual tolerance must lie between zero and one");
    if (!max_iterations) throw std::invalid_argument("Iteration limit must be positive");

    Vector rhs(grid.size(), 0.0);
    for (auto cell : grid.interior()) {
        for (auto next : grid.neighbors(cell))
            if (grid.tile(next) == 'A') rhs[cell] += 1;
    }
    Vector x(grid.size(), 0.0), product(grid.size(), 0.0);
    Vector residual = rhs;
    Vector direction = residual;
    double squared = dot(residual, residual);
    std::size_t iterations = 0;
    while (std::sqrt(squared) > tolerance) {
        if (iterations == max_iterations) throw std::runtime_error("Harmonic iteration limit reached");
        ++iterations;
        multiply(grid, direction, product);
        const double curvature = dot(direction, product);
        if (!(curvature > 0)) throw std::runtime_error("Conjugate gradient breakdown");
        const double step = squared / curvature;
        for (auto cell : grid.interior()) {
            x[cell] += step * direction[cell];
            residual[cell] -= step * product[cell];
        }
        const double next_squared = dot(residual, residual);
        if (std::sqrt(next_squared) <= tolerance) {
            // Verify convergence against the original equations before returning.
            multiply(grid, x, product);
            for (auto cell : grid.interior()) residual[cell] = rhs[cell] - product[cell];
            squared = dot(residual, residual);
            direction = residual;
        } else {
            const double beta = next_squared / squared;
            for (auto cell : grid.interior()) direction[cell] = residual[cell] + beta * direction[cell];
            squared = next_squared;
        }
        if (!std::isfinite(squared)) throw std::runtime_error("Non-finite harmonic residual");
    }

    Vector values(grid.size(), std::numeric_limits<double>::quiet_NaN());
    for (auto cell : grid.interior()) values[cell] = x[cell];
    for (Cell cell = 0; cell < grid.size(); ++cell) {
        if (grid.tile(cell) == 'A') values[cell] = 1;
        if (grid.tile(cell) == 'B') values[cell] = 0;
    }
    return {std::move(values), iterations, std::sqrt(squared)};
}
}
