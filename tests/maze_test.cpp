#include "maze.hpp"

#include <cstdlib>
#include <iostream>
#include <string>

namespace {

int fail(const std::string &message) {
    std::cerr << "FAIL: " << message << '\n';
    return 1;
}

bool is_border_wall(const mazecraft::Maze &maze) {
    for (int x = 0; x < maze.width; ++x) {
        if (maze.at(x, 0) != mazecraft::Cell::Wall) return false;
        if (maze.at(x, maze.height - 1) != mazecraft::Cell::Wall) return false;
    }
    for (int y = 0; y < maze.height; ++y) {
        if (maze.at(0, y) != mazecraft::Cell::Wall) return false;
        if (maze.at(maze.width - 1, y) != mazecraft::Cell::Wall) return false;
    }
    return true;
}

}  // namespace

int main() {
    mazecraft::Maze a = mazecraft::generate(21, 11, 7);
    mazecraft::Maze b = mazecraft::generate(21, 11, 7);
    if (mazecraft::to_ascii(a) != mazecraft::to_ascii(b)) {
        return fail("same seed should produce identical mazes");
    }

    mazecraft::Maze tiny = mazecraft::generate(2, 2, 1);
    if (tiny.width < 5 || tiny.height < 5 || tiny.width % 2 == 0 || tiny.height % 2 == 0) {
        return fail("tiny inputs should normalize to odd dimensions >= 5");
    }
    if (!is_border_wall(tiny)) {
        return fail("generated maze should keep a closed wall border");
    }
    if (!mazecraft::solve_bfs(tiny)) {
        return fail("generated maze should be solvable");
    }
    if (mazecraft::path_length(tiny) < 3) {
        return fail("solved maze should report path_length >= 3");
    }

    mazecraft::Maze unsolved = mazecraft::generate(15, 9, 3);
    if (mazecraft::path_length(unsolved) != 0) {
        return fail("unsolved maze should report path_length 0");
    }

    // Handcrafted corridor: S . . G inside a wall frame.
    mazecraft::Maze hand;
    hand.width = 6;
    hand.height = 3;
    hand.cells.assign(18, mazecraft::Cell::Wall);
    hand.set(1, 1, mazecraft::Cell::Start);
    hand.set(2, 1, mazecraft::Cell::Path);
    hand.set(3, 1, mazecraft::Cell::Path);
    hand.set(4, 1, mazecraft::Cell::Goal);
    hand.start = {1, 1};
    hand.goal = {4, 1};
    mazecraft::MazeAnalysis analysis = mazecraft::analyze(hand);
    if (analysis.walkable != 4) {
        return fail("handcrafted walkable count");
    }
    if (analysis.dead_ends != 2) {
        return fail("handcrafted dead_ends should be start/goal ends");
    }
    if (analysis.junctions != 0) {
        return fail("handcrafted corridor should have no junctions");
    }
    if (mazecraft::path_length(hand) != 4) {
        return fail("handcrafted path_length should be 4");
    }

    const std::string ascii = mazecraft::to_ascii(hand);
    if (ascii.find('S') == std::string::npos || ascii.find('G') == std::string::npos) {
        return fail("ascii missing markers");
    }
    const std::string svg = mazecraft::to_svg(hand, 10);
    if (svg.find("width=\"60\"") == std::string::npos || svg.find("height=\"30\"") == std::string::npos) {
        return fail("svg dimensions incorrect");
    }

    std::cout << "maze_test: ok\n";
    return 0;
}
