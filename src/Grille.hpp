#pragma once

#include <iostream>
#include <string>
#include <vector>
#include "Position.hpp"

struct Grille {
    int width {0};
    int height {0};
    std::vector<std::string> grid {};
};

Grille create_board(int width, int height);
bool is_wall(Grille const& board, Position pos);