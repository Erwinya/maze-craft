#pragma once

#include <cstddef>
#include <string>
#include <utility>
#include <vector>

namespace mazecraft {

enum class Cell : char { Wall = '#', Passage = ' ', Path = '.', Start = 'S', Goal = 'G' };

struct Maze {
    int width = 0;
    int height = 0;
    std::vector<Cell> cells;  // row-major
    std::pair<int, int> start{1, 1};
    std::pair<int, int> goal{1, 1};

    Cell at(int x, int y) const { return cells[y * width + x]; }
    void set(int x, int y, Cell c) { cells[y * width + x] = c; }
};

struct MazeAnalysis {
    std::size_t walkable = 0;   // Passage + Start + Goal + Path
    std::size_t dead_ends = 0;  // walkable cells with exactly one walkable neighbor
    std::size_t junctions = 0;  // walkable cells with three or more walkable neighbors
};

// Odd dimensions recommended (width/height >= 5).
Maze generate(int width, int height, unsigned seed);
bool solve_bfs(Maze &maze);
std::size_t count_cells(const Maze &maze, Cell cell);
// Path length after a successful solve (start + path dots + goal).
// Returns 0 when the maze has not been solved (no Path cells).
std::size_t path_length(const Maze &maze);
MazeAnalysis analyze(const Maze &maze);
std::string to_ascii(const Maze &maze);
std::string to_svg(const Maze &maze, int scale = 12);

}  // namespace mazecraft
