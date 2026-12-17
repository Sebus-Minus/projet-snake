#pragma once

struct Position {
    int x {};
    int y {};
    bool operator==(Position b) {return (x == b.x && y == b.y);}
};

Position newPos(int x, int y);
