#pragma once
#include "walk/grid.hpp"
#include <cstdint>
#include <functional>

namespace walk {
/**
 * @brief Callable that selects a move index from the available moves.
 *
 * Takes the number of available moves and returns an index in the range
 * [0, number of moves).
 */
using StepPicker = std::function<std::size_t(std::size_t)>;

/**
 * @brief Creates a step picker that selects moves uniformly at random.
 * @param seed Seed for the random number generator.
 * @return A callable that selects a random move index.
 */
StepPicker uniform_steps(std::uint64_t seed);

/**
 * @brief Represents a confidence interval for a probability estimate.
 */
struct Interval {
    double lower; ///< Lower bound of the interval.
    double upper; ///< Upper bound of the interval.
};

/**
 * @brief Calculates the 95% Wilson confidence interval for a binomial proportion.
 * @param successes Number of successful trials.
 * @param trials Total number of trials.
 * @return Lower and upper bounds of the confidence interval.
 * @throws std::invalid_argument If trials is zero or successes exceeds trials.
 */
Interval wilson95(std::uint64_t successes, std::uint64_t trials);

/**
 * @brief Stores the results of a random walk simulation.
 */
struct Simulation {
    std::uint64_t hits_a; ///< Number of walks ending at exit A.
    std::uint64_t trials; ///< Total number of simulated walks.
    std::uint64_t steps; ///< Total number of steps across all walks.

    /**
     * @brief Calculates the estimated probability of reaching exit A before B.
     * @return Ratio of walks ending at exit A to the total number of trials.
     * @pre trials must be greater than zero.
     */
    double probability() const { return static_cast<double>(hits_a) / static_cast<double>(trials); }
};

/**
 * @brief Simulates random walks from S until they reach exit A or B.
 * @param grid Grid in which the walks take place.
 * @param trials Number of random walks to simulate.
 * @param step_budget Maximum total number of steps allowed across all walks.
 * @param choose Callable used to select the next move from the available neighbors.
 * @return Simulation results containing the number of hits at A, trials and steps.
 * @throws std::invalid_argument If trials is zero or the step picker is missing.
 * @throws std::runtime_error If the step budget is exhausted before completion.
 * @throws std::out_of_range If the step picker returns an invalid move index.
 */
Simulation simulate(const Grid& grid, std::uint64_t trials, std::uint64_t step_budget,
                    StepPicker& choose);
}
