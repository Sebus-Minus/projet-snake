#include "Grille.hpp"

Grille create_board(int width, int height) {
    Grille board {};
    board.width = width;
    board.height = height;
    board.grid.assign(height, std::string(width, ' '));

    for (int x {0}; x < width; ++x) {
        board.grid[0][x] = '#';
        board.grid[height - 1][x] = '#';
    }

    for (int y {0}; y < height; ++y) {
        board.grid[y][0] = '#';
        board.grid[y][width - 1] = '#';
    }

    return board;
}

bool is_wall(Grille const& board, Position pos) {
    if (pos.x < 0 || pos.x >= board.width || pos.y < 0 || pos.y >= board.height) {
        return true;
    }

    return board.grid[pos.y][pos.x] == '#';
}