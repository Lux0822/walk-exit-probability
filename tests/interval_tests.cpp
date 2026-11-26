#include "walk/simulation.hpp"
#include <catch2/catch_test_macros.hpp>
#include <cmath>
#include <stdexcept>

TEST_CASE("Wilson interval needs observations") {
    REQUIRE_THROWS_AS(walk::wilson95(0, 0), std::invalid_argument);
}

TEST_CASE("Successes cannot exceed observations") {
    REQUIRE_THROWS_AS(walk::wilson95(3, 2), std::invalid_argument);
}

TEST_CASE("No successes still allows a positive probability") {
    auto ci = walk::wilson95(0, 10);
    REQUIRE(ci.lower == 0);
    REQUIRE(std::abs(ci.upper - 0.277533) < 0.000001);
}

TEST_CASE("All successes still allow a failure probability") {
    auto ci = walk::wilson95(10, 10);
    REQUIRE(ci.upper == 1);
    REQUIRE(std::abs(ci.lower - 0.722467) < 0.000001);
}

TEST_CASE("Balanced counts match a known score interval") {
    auto ci = walk::wilson95(50, 100);
    REQUIRE(std::abs(ci.lower - 0.403832) < 0.000001);
    REQUIRE(std::abs(ci.upper - 0.596168) < 0.000001);
}

TEST_CASE("Swapping the exit labels reflects the interval") {
    auto a = walk::wilson95(17, 40);
    auto b = walk::wilson95(23, 40);
    REQUIRE(std::abs(a.lower + b.upper - 1) < 1e-12);
}

TEST_CASE("Larger samples narrow the interval at fixed proportion") {
    REQUIRE(walk::wilson95(500, 1000).upper < walk::wilson95(5, 10).upper);
}

TEST_CASE("A single observation produces finite bounds") {
    auto ci = walk::wilson95(1, 1);
    REQUIRE(ci.lower > 0);
    REQUIRE(ci.lower < ci.upper);
}
