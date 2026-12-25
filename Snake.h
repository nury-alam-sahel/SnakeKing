#pragma once
#include "Common.h"

// ---------------- Snake ----------------
class Snake
{
public:
    deque<Point> body; // body[0] = head
    Direction dir, nextDir;
    int score = 0;
    bool alive = true;

    void reset(Point head, Direction d);

    // ulta dike turn kora jabe na
    void turn(Direction d);

    Point nextHead() const;

    bool contains(Point p, size_t from = 0) const;
};
