#pragma once
#include "walk/grid.hpp"
#include <cstdint>
#include <memory>
#include <ostream>
#include <string>

namespace walk {
struct Settings {
    std::uint64_t trials = 10000;
    std::uint64_t seed = 42;
    std::uint64_t step_budget = 100000000;
};
class Command {
public:
    virtual ~Command() = default;
    virtual double run(const Grid& grid, std::ostream& output) const = 0;
};
std::unique_ptr<Command> make_command(const std::string& name, Settings settings);
}
