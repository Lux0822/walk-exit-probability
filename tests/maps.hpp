#pragma once
#include "walk/grid.hpp"
#include <sstream>
#include <stdexcept>

/**
 * @brief Creates a grid from a string for use in tests.
 * @param text String containing the map rows.
 * @return Parsed grid ready for testing.
 * @throws std::invalid_argument If the map is invalid or neither exit is reachable.
 * @throws std::runtime_error If reading the map fails.
 */
inline walk::Grid map_of(const std::string& text) {
    std::istringstream input(text);
    return walk::Grid::read(input);
}
