#pragma once
#include "walk/grid.hpp"
#include <cstdint>
#include <memory>
#include <ostream>
#include <string>

namespace walk {
/**
 * @brief Configuration settings for random walk simulations.
 */
struct Settings {
    std::uint64_t trials = 10000; ///< Number of walks to simulate.
    std::uint64_t seed = 42; ///< Random number generator seed.
    std::uint64_t step_budget = 100000000; ///< Maximum total number of simulation steps.
};

/**
 * @brief Common interface for simulation, reference and comparison commands.
 */
class Command {
public:
    /// Virtual destructor for derived command objects.
    virtual ~Command() = default;

    /**
     * @brief Executes the command and writes its results to an output stream.
     * @param grid Grid on which the command operates.
     * @param output Stream used to write the command results.
     * @return Estimated probability for simulate, harmonic probability for
     *         reference, or absolute difference between the two for compare.
     */
    virtual double run(const Grid& grid, std::ostream& output) const = 0;
};

/**
 * @brief Creates a command based on its name.
 * @param name Command name: simulate, reference or compare.
 * @param settings Simulation settings used by the simulate and compare commands.
 * @return Unique pointer to the created command object.
 * @throws std::invalid_argument If the command name is unknown.
 */
std::unique_ptr<Command> make_command(const std::string& name, Settings settings);
}
