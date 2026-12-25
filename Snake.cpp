#include "Snake.h"

void Snake::reset(Point head, Direction d)
{
    int step = (d == RIGHT) ? -1 : 1;
    body = {head, {head.x + step, head.y}, {head.x + 2 * step, head.y}};
    dir = nextDir = d;
    score = 0;
    alive = true;
}

void Snake::turn(Direction d)
{
    bool reverse = (d == LEFT && dir == RIGHT) || (d == RIGHT && dir == LEFT) ||
                   (d == UP && dir == DOWN) || (d == DOWN && dir == UP);
    if (!reverse)
        nextDir = d;
}

Point Snake::nextHead() const
{
    Point p = body.front();
    if (nextDir == LEFT)
        p.x--;
    if (nextDir == RIGHT)
        p.x++;
    if (nextDir == UP)
        p.y--;
    if (nextDir == DOWN)
        p.y++;
    p.x = (p.x + WIDTH) % WIDTH; // deyal diye opposite side e jabe
    p.y = (p.y + HEIGHT) % HEIGHT;
    return p;
}

bool Snake::contains(Point p, size_t from) const
{
    for (size_t i = from; i < body.size(); i++)
        if (body[i] == p)
            return true;
    return false;
}
