#include "maps.hpp"
#include <catch2/catch_test_macros.hpp>

TEST_CASE("Grid rejects empty input") {
    REQUIRE_THROWS_AS(map_of(""), std::invalid_argument);
}

TEST_CASE("Grid rejects an empty row") {
    REQUIRE_THROWS_AS(map_of("ASB\n\n"), std::invalid_argument);
}

TEST_CASE("Grid rejects rows of different widths") {
    REQUIRE_THROWS_AS(map_of("ASB\n.."), std::invalid_argument);
}

TEST_CASE("Grid rejects an unknown symbol") {
    REQUIRE_THROWS_AS(map_of("A?SB"), std::invalid_argument);
}

TEST_CASE("Grid rejects spaces inside a row") {
    REQUIRE_THROWS_AS(map_of("A SB"), std::invalid_argument);
}

TEST_CASE("Grid rejects a missing start") {
    REQUIRE_THROWS_AS(map_of("A.B"), std::invalid_argument);
}

TEST_CASE("Grid rejects a missing A exit") {
    REQUIRE_THROWS_AS(map_of(".SB"), std::invalid_argument);
}

TEST_CASE("Grid rejects a missing B exit") {
    REQUIRE_THROWS_AS(map_of("AS."), std::invalid_argument);
}

TEST_CASE("Grid rejects two starting positions") {
    REQUIRE_THROWS_AS(map_of("ASSB"), std::invalid_argument);
}

TEST_CASE("Grid rejects duplicate A exits") {
    REQUIRE_THROWS_AS(map_of("AASB"), std::invalid_argument);
}

TEST_CASE("Grid rejects duplicate B exits") {
    REQUIRE_THROWS_AS(map_of("ASBB"), std::invalid_argument);
}

TEST_CASE("Grid rejects an isolated start") {
    REQUIRE_THROWS_AS(map_of("A#S#B"), std::invalid_argument);
}

TEST_CASE("Windows line endings give the same map") {
    REQUIRE(map_of("AS\r\n.B\r\n").size() == 4);
}

TEST_CASE("A single column connects vertically") {
    auto grid = map_of("A\nS\nB");
    REQUIRE(grid.neighbors(grid.start()) == std::vector<walk::Cell>{0, 2});
}

TEST_CASE("Rows do not wrap at the right edge") {
    auto grid = map_of("AS\nB#");
    REQUIRE(grid.neighbors(grid.start()) == std::vector<walk::Cell>{0});
}

TEST_CASE("Walls exclude blocked neighbors") {
    auto grid = map_of("#A#\n.S.\n#B#");
    REQUIRE(grid.neighbors(grid.start()).size() == 4);
    REQUIRE(grid.neighbors(3).size() == 1);
}

TEST_CASE("Exit tiles are absorbing") {
    auto grid = map_of("ASB");
    REQUIRE(grid.neighbors(0).empty());
    REQUIRE(grid.neighbors(2).empty());
}

TEST_CASE("Squares behind an exit are outside the transient component") {
    REQUIRE(map_of("S.A.B").interior().size() == 2);
}

TEST_CASE("At least one reachable exit suffices") {
    REQUIRE(map_of("SA#B").interior().size() == 1);
}

TEST_CASE("Size limit includes walls") {
    REQUIRE_THROWS_AS(map_of("ASB" + std::string(9998, '#')), std::invalid_argument);
}

TEST_CASE("Maximum size is inclusive") {
    REQUIRE(map_of("ASB" + std::string(9997, '#')).size() == 10000);
}

TEST_CASE("Stream failures are reported") {
    std::istringstream input("ASB");
    input.setstate(std::ios::badbit);
    REQUIRE_THROWS_AS(walk::Grid::read(input), std::runtime_error);
}
