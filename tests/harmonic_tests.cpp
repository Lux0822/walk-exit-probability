#include "maps.hpp"
#include "walk/harmonic.hpp"
#include "walk/simulation.hpp"
#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>
#include <cmath>
#include <limits>

namespace {
double at_start(const std::string& text) {
    auto grid = map_of(text);
    return walk::harmonic(grid).values.at(grid.start());
}
constexpr double epsilon = 1e-9;
}

TEST_CASE("Single transient cell between exits has equal odds") {
    REQUIRE(at_start("ASB") == 0.5);
}

TEST_CASE("A five-cell corridor has a linear probability profile") {
    auto field = walk::harmonic(map_of("AS..B"));
    for (unsigned i = 0; i < 5; ++i)
        REQUIRE(std::abs(field.values[i] - (1.0 - i / 4.0)) < epsilon);
}

TEST_CASE("Long corridor agrees with gambler's ruin") {
    auto length = GENERATE(8u, 32u, 120u);
    std::string map = "AS" + std::string(length - 2, '.') + "B";
    REQUIRE(std::abs(at_start(map) - (1.0 - 1.0 / length)) < epsilon);
}

TEST_CASE("Directly reachable A is certain when B is sealed off") {
    REQUIRE(at_start("SA#B") == 1.0);
}

TEST_CASE("Zero right-hand side needs no iterations") {
    auto field = walk::harmonic(map_of("SB#A"));
    REQUIRE(field.iterations == 0);
    REQUIRE(field.residual_norm == 0);
    REQUIRE(field.values[0] == 0);
}

TEST_CASE("Exit values obey the Dirichlet boundary conditions") {
    auto field = walk::harmonic(map_of("B.SA"));
    REQUIRE(field.values.front() == 0);
    REQUIRE(field.values.back() == 1);
}

TEST_CASE("A sealed room has no computed probability") {
    auto field = walk::harmonic(map_of("ASB#."));
    REQUIRE(std::isnan(field.values.back()));
}

TEST_CASE("Walls have no field value") {
    REQUIRE(std::isnan(walk::harmonic(map_of("ASB#")).values[3]));
}

TEST_CASE("A dead end changes time but not exit odds") {
    REQUIRE(std::abs(at_start("AS.B\n#.##") - at_start("AS.B")) < epsilon);
}

TEST_CASE("Reflection preserves the probability at the mirrored start") {
    REQUIRE(std::abs(at_start("AS..B\n.##..") - at_start("B..SA\n..##.")) < epsilon);
}

TEST_CASE("Interchanging absorbing labels complements the field") {
    auto a = walk::harmonic(map_of("A...\n.S#.\n...B"));
    auto b = walk::harmonic(map_of("B...\n.S#.\n...A"));
    for (std::size_t i = 0; i < a.values.size(); ++i)
        if (std::isfinite(a.values[i])) REQUIRE(std::abs(a.values[i] + b.values[i] - 1) < epsilon);
}

TEST_CASE("Quarter-turn rotation preserves exit odds") {
    REQUIRE(std::abs(at_start("AS.\n.#B") - at_start(".A\n#S\nB.")) < epsilon);
}

TEST_CASE("Adding an unreachable room preserves the solution") {
    REQUIRE(std::abs(at_start("AS.B#...") - at_start("AS.B")) < epsilon);
}

TEST_CASE("Local mean-value equations hold at every transient cell") {
    auto grid = map_of("A...\n.#S.\n...B");
    auto field = walk::harmonic(grid);
    for (auto cell : grid.interior()) {
        double sum = 0;
        for (auto next : grid.neighbors(cell)) sum += field.values[next];
        REQUIRE(std::abs(field.values[cell] - sum / grid.neighbors(cell).size()) < epsilon);
    }
}

TEST_CASE("Field stays within the boundary extrema") {
    auto grid = map_of("A...\n..S#\n#..B");
    auto field = walk::harmonic(grid);
    for (auto cell : grid.interior()) {
        REQUIRE(field.values[cell] >= -epsilon);
        REQUIRE(field.values[cell] <= 1 + epsilon);
    }
}

TEST_CASE("Reported residual agrees with independently assembled equations") {
    auto grid = map_of("A.#B\n..S.\n.#..");
    auto field = walk::harmonic(grid, 0.02);
    double squared = 0;
    for (auto cell : grid.interior()) {
        double r = 0;
        for (auto next : grid.neighbors(cell)) r += field.values[cell] - field.values[next];
        squared += r * r;
    }
    REQUIRE(std::abs(std::sqrt(squared) - field.residual_norm) < 1e-12);
    REQUIRE(field.residual_norm <= 0.02);
}

TEST_CASE("Invalid residual tolerances are rejected") {
    auto tol = GENERATE(0.0, -1.0, 1.0, std::numeric_limits<double>::infinity(), std::numeric_limits<double>::quiet_NaN());
    REQUIRE_THROWS_AS(walk::harmonic(map_of("ASB"), tol), std::invalid_argument);
}

TEST_CASE("Reference solver requires a positive iteration budget") {
    REQUIRE_THROWS_AS(walk::harmonic(map_of("ASB"), 1e-8, 0), std::invalid_argument);
}

TEST_CASE("Unconverged fields are not returned as solutions") {
    REQUIRE_THROWS_AS(walk::harmonic(map_of("AS..B"), 1e-10, 1), std::runtime_error);
}

TEST_CASE("One iteration suffices for a single unknown") {
    REQUIRE(walk::harmonic(map_of("ASB"), 1e-10, 1).iterations == 1);
}

TEST_CASE("Moving the start within a connected room preserves the field") {
    auto a = walk::harmonic(map_of("AS..\n...B"));
    auto b = walk::harmonic(map_of("A...\n..SB"));
    for (std::size_t i = 0; i < a.values.size(); ++i)
        REQUIRE(std::abs(a.values[i] - b.values[i]) < epsilon);
}

TEST_CASE("Monte Carlo agrees with the reference on a two-dimensional maze") {
    auto grid = map_of("A...\n.#S.\n...B");
    auto picker = walk::uniform_steps(47);
    auto sample = walk::simulate(grid, 16000, 2000000, picker);
    REQUIRE(std::abs(sample.probability() - walk::harmonic(grid).values[grid.start()]) < 0.025);
}
