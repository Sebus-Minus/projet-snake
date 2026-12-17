#pragma once

#include <iostream>
#include <vector>
#include "Position.hpp"

struct Grille {
    int width {0};
    int height {0};
    std::vector<Position> walls {};
    std::vector<Position> food {};

    bool isWall(Position pos);
    bool isFood(Position pos);
};

Grille newBoard(int width = 45, int height = 15);