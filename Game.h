#pragma once
#include "Snake.h"

// ---------------- Game ----------------
class Game
{
    Snake snakes[2];
    int players;
    vector<Point> obstacles;
    Point fruit, bonus;
    int bonusTime, eaten, highScore;
    bool quit, paused;
    HANDLE console;

    void color(int c);

    bool isObstacle(Point p) const;

    // sudhu khali jaygay fruit ashbe
    Point freeCell() const;

    void makeObstacles();

    int level() const;

    void input();

    void update();

    void border();

    void draw();

public:
    Game();

    void run(int count);
};
