#pragma once
#include <cstddef>
#include <istream>
#include <string>
#include <vector>

namespace walk {
using Cell = std::size_t;
class Grid {
public:
    static Grid read(std::istream& input);
    Cell start() const { return start_; }
    char tile(Cell cell) const { return tiles_.at(cell); }
    const std::vector<Cell>& neighbors(Cell cell) const { return edges_.at(cell); }
    const std::vector<Cell>& interior() const { return interior_; }
    std::size_t size() const { return tiles_.size(); }
private:
    Grid() = default;
    std::string tiles_;
    Cell start_ = 0;
    std::vector<std::vector<Cell>> edges_;
    std::vector<Cell> interior_;
};
}
