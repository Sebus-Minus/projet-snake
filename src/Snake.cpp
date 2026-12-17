#include "Snake.hpp"
#include <random>

bool Snake::isSnakeAt(Position pos) const {
    for (Position segment : body) {
        if (segment.x == pos.x && segment.y == pos.y) {
            return true;
        }
    }
    return false;
}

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

void Snake::spawnFood(){
    std::vector<Position> emptyPositions {};
    for (int y {0}; y < board.height; ++y) {
        for (int x {0}; x < board.width; ++x) {
            Position pos = newPos(x, y);
            if (!board.isWall(pos) && !isSnakeAt(pos) && !board.isFood(pos)) {
                emptyPositions.push_back(pos);
            }
        }
    }

    if (emptyPositions.empty()) {
        return;
    }

    static std::mt19937 generator {std::random_device{}()};
    std::uniform_int_distribution<std::size_t> choosePosition(0, emptyPositions.size() - 1);
    board.food.push_back(emptyPositions[choosePosition(generator)]);
}


void Snake::grow(Position foodPos){
    for (size_t i {0}; i < board.food.size(); ++i) {
        if (board.food[i].x == foodPos.x && board.food[i].y == foodPos.y) {
            board.food.erase(board.food.begin() + i);
            ++score;
            break;
        }
    }

    Position newSegment = body.back();
    body.push_back(newSegment);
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