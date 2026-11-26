#pragma once
#include "walk/grid.hpp"
#include <cstdint>
#include <functional>

namespace walk {
using StepPicker = std::function<std::size_t(std::size_t)>;
StepPicker uniform_steps(std::uint64_t seed);

struct Interval {
    double lower;
    double upper;
};
Interval wilson95(std::uint64_t successes, std::uint64_t trials);

struct Simulation {
    std::uint64_t hits_a;
    std::uint64_t trials;
    std::uint64_t steps;
    double probability() const { return static_cast<double>(hits_a) / static_cast<double>(trials); }
};
Simulation simulate(const Grid& grid, std::uint64_t trials, std::uint64_t step_budget,
                    StepPicker& choose);
}
