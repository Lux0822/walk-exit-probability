#pragma once
#include "walk/grid.hpp"
#include <sstream>
#include <stdexcept>

inline walk::Grid map_of(const std::string& text) {
    std::istringstream input(text);
    return walk::Grid::read(input);
}
