#include "walk/command.hpp"
#include "walk/harmonic.hpp"
#include "walk/simulation.hpp"
#include <cmath>
#include <stdexcept>

namespace walk {
namespace {
class Sample final : public Command {
public:
    explicit Sample(Settings settings) : settings_(settings) {}
    double run(const Grid& grid, std::ostream& out) const override {
        auto picker = uniform_steps(settings_.seed);
        auto sample = simulate(grid, settings_.trials, settings_.step_budget, picker);
        auto ci = wilson95(sample.hits_a, sample.trials);
        out << "trials " << sample.trials << "\nhits_A " << sample.hits_a
            << "\nsteps " << sample.steps << "\nseed " << settings_.seed
            << "\nestimate " << sample.probability()
            << "\nwilson95 " << ci.lower << ' ' << ci.upper << '\n';
        return sample.probability();
    }
private:
    Settings settings_;
};

class Reference final : public Command {
public:
    double run(const Grid& grid, std::ostream& out) const override {
        auto field = harmonic(grid);
        const double p = field.values.at(grid.start());
        out << "reference " << p << "\niterations " << field.iterations
            << "\nresidual " << field.residual_norm << '\n';
        return p;
    }
};

class Compare final : public Command {
public:
    explicit Compare(Settings settings) : sample_(settings) {}
    double run(const Grid& grid, std::ostream& out) const override {
        const double estimate = sample_.run(grid, out);
        const double reference = Reference{}.run(grid, out);
        const double error = std::abs(estimate - reference);
        out << "absolute_error " << error << '\n';
        return error;
    }
private:
    Sample sample_;
};
}

std::unique_ptr<Command> make_command(const std::string& name, Settings settings) {
    if (name == "simulate") return std::make_unique<Sample>(settings);
    if (name == "reference") return std::make_unique<Reference>();
    if (name == "compare") return std::make_unique<Compare>(settings);
    throw std::invalid_argument("Unknown command: " + name);
}
}
