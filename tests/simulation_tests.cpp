#include "maps.hpp"
#include "walk/simulation.hpp"
#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>
#include <cmath>

namespace {
walk::Simulation seeded(const std::string& map, unsigned trials, unsigned seed = 42) {
    auto picker = walk::uniform_steps(seed);
    return walk::simulate(map_of(map), trials, 2000000, picker);
}
}

TEST_CASE("Only A is accessible") {
    REQUIRE(seeded("SA#B", 20).hits_a == 20);
}

TEST_CASE("Only B is accessible") {
    REQUIRE(seeded("SB#A", 20).hits_a == 0);
}

TEST_CASE("Hit counts use the first exit encountered") {
    REQUIRE(seeded("SAB", 12).steps == 12);
}

TEST_CASE("Each trial restarts at S") {
    unsigned calls = 0;
    walk::StepPicker alternate = [&](std::size_t) { return calls++ % 2; };
    auto result = walk::simulate(map_of("ASB"), 6, 6, alternate);
    REQUIRE(result.hits_a == 3);
    REQUIRE(result.probability() == 0.5);
}

TEST_CASE("Scripted trace counts repeated visits") {
    std::vector<std::size_t> script{1, 0, 1, 1};
    std::size_t i = 0;
    walk::StepPicker next = [&](std::size_t) { return script.at(i++); };
    auto result = walk::simulate(map_of("AS.B"), 1, 4, next);
    REQUIRE(result.steps == 4);
    REQUIRE(result.hits_a == 0);
}

TEST_CASE("Picker receives the actual number of moves") {
    walk::StepPicker next = [](std::size_t degree) { REQUIRE(degree == 3); return 0; };
    REQUIRE(walk::simulate(map_of("#A#\n.SB"), 1, 1, next).hits_a == 1);
}

TEST_CASE("An invalid move index is rejected") {
    walk::StepPicker bad = [](std::size_t degree) { return degree; };
    REQUIRE_THROWS_AS(walk::simulate(map_of("ASB"), 1, 1, bad), std::out_of_range);
}

TEST_CASE("Simulation needs a positive trial count") {
    auto next = walk::uniform_steps(1);
    REQUIRE_THROWS_AS(walk::simulate(map_of("ASB"), 0, 1, next), std::invalid_argument);
}

TEST_CASE("Simulation needs a move picker") {
    walk::StepPicker missing;
    REQUIRE_THROWS_AS(walk::simulate(map_of("ASB"), 1, 1, missing), std::invalid_argument);
}

TEST_CASE("No unfinished trial is silently counted") {
    auto next = walk::uniform_steps(1);
    REQUIRE_THROWS_AS(walk::simulate(map_of("ASB"), 2, 1, next), std::runtime_error);
}

TEST_CASE("The step budget also bounds a looping trajectory") {
    walk::StepPicker loop = [](std::size_t) { return 0; };
    REQUIRE_THROWS_AS(walk::simulate(map_of("S.AB"), 1, 10, loop), std::runtime_error);
}

TEST_CASE("Seed reproduces counts and trajectory length") {
    auto seed = GENERATE(0u, 17u, 2026u);
    auto a = seeded("A.S.B", 100, seed);
    auto b = seeded("A.S.B", 100, seed);
    REQUIRE(a.hits_a == b.hits_a);
    REQUIRE(a.steps == b.steps);
}

TEST_CASE("Uniform picker rejects zero degree") {
    auto next = walk::uniform_steps(2);
    REQUIRE_THROWS_AS(next(0), std::invalid_argument);
}

TEST_CASE("A forced move always selects index zero") {
    auto next = walk::uniform_steps(2);
    REQUIRE(next(1) == 0);
}

TEST_CASE("Fixed-seed frequency agrees with the corridor law") {
    REQUIRE(std::abs(seeded("AS..B", 12000).probability() - 0.75) < 0.03);
}
