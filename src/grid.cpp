#pragma once
#include <cstddef>
#include <istream>
#include <string>
#include <vector>

namespace walk {
/// Index of a cell in the flattened grid.
using Cell = std::size_t;

/**
 * @brief Represents a grid with a starting cell, walls and two exits.
 */
class Grid {
public:
    /**
     * @brief Reads and validates a grid from a text stream.
     * @param input Stream containing the map rows.
     * @return The parsed grid with its adjacency lists and reachable cells.
     * @throws std::invalid_argument If the map is invalid or neither exit is reachable.
     * @throws std::runtime_error If reading the stream fails.
     */
    static Grid read(std::istream& input);

    /**
     * @brief Returns the starting cell marked with S.
     * @return Index of the starting cell.
     */
    Cell start() const { return start_; }

    /**
     * @brief Returns the map character at a given cell.
     * @param cell Index of the cell.
     * @return Character representing the cell.
     * @throws std::out_of_range If the cell index is invalid.
     */
    char tile(Cell cell) const { return tiles_.at(cell); }

    /**
     * @brief Returns the possible moves from a cell.
     * @param cell Index of the cell.
     * @return Reference to the list of neighboring cells; empty for walls and exits.
     * @throws std::out_of_range If the cell index is invalid.
     */
    const std::vector<Cell>& neighbors(Cell cell) const { return edges_.at(cell); }

    /**
     * @brief Returns the non-exit walkable cells reachable from S.
     * @return Reference to the list of reachable transient cells.
     */
    const std::vector<Cell>& interior() const { return interior_; }

    /**
     * @brief Returns the total number of cells in the grid.
     * @return Number of cells, including walls and exits.
     */
    std::size_t size() const { return tiles_.size(); }
private:
    /// Creates an empty grid for use by read().
    Grid() = default;
    std::string tiles_; ///< Map characters stored in row-major order.
    Cell start_ = 0; ///< Index of the starting cell.
    std::vector<std::vector<Cell>> edges_; ///< Possible moves for each cell.
    std::vector<Cell> interior_; ///< Reachable transient cells.
};
}
