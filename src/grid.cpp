#include "walk/grid.hpp"
#include <algorithm>
#include <queue>
#include <stdexcept>

namespace walk {
Grid Grid::read(std::istream& input) {
    Grid grid;
    std::string line;
    std::size_t width = 0;
    while (std::getline(input, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (!width) width = line.size();
        if (line.empty() || line.size() != width)
            throw std::invalid_argument("Map rows must be nonempty and equally wide");
        if (line.find_first_not_of("#.SAB") != std::string::npos)
            throw std::invalid_argument("Unknown map symbol");
        if (line.size() > 10000 - grid.size())
            throw std::invalid_argument("Map exceeds 10000 cells");
        grid.tiles_ += line;
    }
    if (input.bad()) throw std::runtime_error("Map read failed");
    for (char marker : std::string("SAB")) {
        if (std::count(grid.tiles_.begin(), grid.tiles_.end(), marker) != 1)
            throw std::invalid_argument(std::string("Map needs exactly one ") + marker);
    }
    grid.start_ = grid.tiles_.find('S');
    grid.edges_.resize(grid.size());
    for (Cell cell = 0; cell < grid.size(); ++cell) {
        if (grid.tile(cell) != '.' && grid.tile(cell) != 'S') continue;
        auto append = [&](Cell other) {
            if (grid.tile(other) != '#') grid.edges_[cell].push_back(other);
        };
        if (cell >= width) append(cell - width);
        if (cell % width > 0) append(cell - 1);
        if (cell % width + 1 < width) append(cell + 1);
        if (cell + width < grid.size()) append(cell + width);
    }

    std::queue<Cell> pending;
    std::vector<bool> seen(grid.size(), false);
    pending.push(grid.start_);
    seen[grid.start_] = true;
    bool reaches_exit = false;
    while (!pending.empty()) {
        Cell cell = pending.front();
        pending.pop();
        grid.interior_.push_back(cell);
        for (Cell next : grid.neighbors(cell)) {
            if (grid.tile(next) == 'A' || grid.tile(next) == 'B') {
                reaches_exit = true;
            } else if (!seen[next]) {
                seen[next] = true;
                pending.push(next);
            }
        }
    }
    if (!reaches_exit) throw std::invalid_argument("Neither exit is reachable from S");
    return grid;
}
}
