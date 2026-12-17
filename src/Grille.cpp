#include "Grille.hpp"

bool Grille::isWall(Position pos) {
    for (Position wall : walls) {
        if (wall == pos) {
            return true;
        }
    }
    return false;
}

bool Grille::isFood(Position pos) {
        for (Position f : food) {
            if (f == pos) {
                return true;
            }
        }
        return false;
    }

Grille newBoard(int width, int height) {
    Grille board {};
    board.width = width;
    board.height = height;

    for (int x {0}; x < width; ++x) {
        board.walls.push_back(newPos(x,0));
        board.walls.push_back(newPos(x,height-1));
    }

    for (int y {0}; y < height; ++y) {
        board.walls.push_back(newPos(0,y));
        board.walls.push_back(newPos(width-1,y));
    }

    return board;
}
