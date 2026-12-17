#pragma once

#include "Position.hpp"
#include "Grille.hpp"

enum Directions{
    HAUT,
    BAS,
    GAUCHE,
    DROITE
};

struct Snake{
    std::vector<Position> body {};
    Directions direction {};
    int score {};
    Grille board {};

    bool isSnakeAt(Position pos) const;
    bool isStuck();
    void move();
    void turn(Directions newDir);
    void spawnFood();
    void grow(Position foodPos);
};

Snake newSnake(Grille board = newBoard(), int size = 5);

