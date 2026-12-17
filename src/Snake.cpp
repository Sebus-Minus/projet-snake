#include "Snake.hpp"

bool Snake::isStuck(){
    if (board.isWall(body.front())) {
        return true;
    }
    for (size_t i {1}; i < body.size(); ++i) {
        if (body.front() == body[i]) {
            return true;
        }
    }
    return false;
}

void Snake::move(){
    Position newHead = body.front();

    switch (direction) {
        case HAUT:
            newHead.y -= 1;
            break;
        case BAS:
            newHead.y += 1;
            break;
        case GAUCHE:
            newHead.x -= 1;
            break;
        case DROITE:
            newHead.x += 1;
            break;
    }

    body.insert(body.begin(), newHead);
    body.pop_back();
}

void Snake::turn(Directions newDir){
    if ((direction == HAUT && newDir != BAS) ||
        (direction == BAS && newDir != HAUT) ||
        (direction == GAUCHE && newDir != DROITE) ||
        (direction == DROITE && newDir != GAUCHE)) {
        direction = newDir;
    }
}

Snake newSnake(Grille board, int size){
    Snake snake {};
    snake.board = board;
    snake.direction = DROITE;
    snake.score = 0;

    int startX = board.width / 2;
    int startY = board.height / 2;

    for (int i {0}; i < size; ++i) {
        snake.body.push_back(newPos(startX - i, startY));
    }

    return snake;
}