#include "walk/simulation.hpp"
#include <algorithm>
#include <cmath>
#include <random>
#include <stdexcept>

namespace walk {
StepPicker uniform_steps(std::uint64_t seed) {
    return [engine = std::mt19937_64(seed)](std::size_t degree) mutable {
        if (!degree) throw std::invalid_argument("Cannot choose from zero moves");
        return std::uniform_int_distribution<std::size_t>(0, degree - 1)(engine);
    };
}

Interval wilson95(std::uint64_t successes, std::uint64_t trials) {
    if (!trials || successes > trials) throw std::invalid_argument("Invalid binomial counts");
    constexpr double z = 1.959963984540054;
    const double n = static_cast<double>(trials);
    const double p = static_cast<double>(successes) / n;
    const double scale = 1.0 + z * z / n;
    const double center = (p + z * z / (2 * n)) / scale;
    const double radius = z * std::sqrt((p * (1 - p) + z * z / (4 * n)) / n) / scale;
    return {successes == 0 ? 0.0 : std::max(0.0, center - radius),
            successes == trials ? 1.0 : std::min(1.0, center + radius)};
}

Simulation simulate(const Grid& grid, std::uint64_t trials, std::uint64_t step_budget,
                    StepPicker& choose) {
    if (!trials) throw std::invalid_argument("Trial count must be positive");
    if (!choose) throw std::invalid_argument("Missing step picker");
    Simulation result{0, trials, 0};
    for (std::uint64_t trial = 0; trial < trials; ++trial) {
        Cell current = grid.start();
        while (grid.tile(current) != 'A' && grid.tile(current) != 'B') {
            if (result.steps == step_budget) throw std::runtime_error("Step budget exhausted");
            const auto& moves = grid.neighbors(current);
            current = moves.at(choose(moves.size()));
            ++result.steps;
        }
        if (grid.tile(current) == 'A') ++result.hits_a;
    }
    return result;
}
}
