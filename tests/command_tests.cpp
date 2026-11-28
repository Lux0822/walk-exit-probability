#include "maps.hpp"
#include "walk/command.hpp"
#include <catch2/catch_test_macros.hpp>
#include <cmath>
#include <sstream>

TEST_CASE("Factory rejects an unknown command") {
    REQUIRE_THROWS_AS(walk::make_command("walk", {}), std::invalid_argument);
}

TEST_CASE("Reference command writes deterministic results to the supplied stream") {
    std::ostringstream out;
    auto command = walk::make_command("reference", {});
    REQUIRE(command->run(map_of("ASB"), out) == 0.5);
    REQUIRE(out.str().find("reference 0.5\n") != std::string::npos);
    REQUIRE(out.str().find("residual 0\n") != std::string::npos);
}

TEST_CASE("Comparison combines the same seed and reference results as standalone commands") {
    const auto grid = map_of("AS..B");
    walk::Settings settings{200, 0, 50000};
    std::ostringstream sample_out, reference_out, combined;
    const auto estimate = walk::make_command("simulate", settings)->run(grid, sample_out);
    const auto reference = walk::make_command("reference", settings)->run(grid, reference_out);
    const auto error = walk::make_command("compare", settings)->run(grid, combined);
    REQUIRE(error == std::abs(estimate - reference));
    REQUIRE(combined.str().find(sample_out.str() + reference_out.str()) == 0);
}
