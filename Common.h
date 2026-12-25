#pragma once
#define NOMINMAX
#include <windows.h>
#include <conio.h>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <deque>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

const int WIDTH = 30;
const int HEIGHT = 20;

enum Direction
{
    LEFT,
    RIGHT,
    UP,
    DOWN
};
enum Color
{
    GREEN = 10,
    CYAN = 11,
    RED = 12,
    YELLOW = 14,
    WHITE = 15,
    GRAY = 8
};

struct Point
{
    int x, y;
    bool operator==(const Point &o) const { return x == o.x && y == o.y; }
};
