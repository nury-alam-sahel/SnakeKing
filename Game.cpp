#include "Game.h"

void Game::color(int c) { SetConsoleTextAttribute(console, c); }

bool Game::isObstacle(Point p) const
{
    for (const Point &o : obstacles)
        if (o == p)
            return true;
    return false;
}

Point Game::freeCell() const
{
    vector<Point> cells;
    for (int y = 0; y < HEIGHT; y++)
        for (int x = 0; x < WIDTH; x++)
        {
            Point p = {x, y};
            bool used = isObstacle(p) || p == fruit || p == bonus;
            for (int i = 0; i < players; i++)
                used = used || snakes[i].contains(p);
            if (!used)
                cells.push_back(p);
        }
    if (cells.empty())
        return {-1, -1};
    return cells[rand() % cells.size()];
}

void Game::makeObstacles()
{
    obstacles.clear();
    for (int y = 7; y <= 12; y++)
    {
        obstacles.push_back({10, y});
        obstacles.push_back({19, y});
    }
    for (int x = 12; x <= 17; x++)
    {
        obstacles.push_back({x, 3});
        obstacles.push_back({x, 16});
    }
}

int Game::level() const { return eaten / 5 + 1; }

void Game::input()
{
    while (_kbhit())
    {
        int key = _getch();
        if (key == 0 || key == 224)
        { // arrow key
            int arrow = _getch();
            Snake &s = snakes[players == 2 ? 1 : 0];
            if (arrow == 72)
                s.turn(UP);
            if (arrow == 80)
                s.turn(DOWN);
            if (arrow == 75)
                s.turn(LEFT);
            if (arrow == 77)
                s.turn(RIGHT);
            continue;
        }
        switch (tolower(key))
        {
        case 'w':
            snakes[0].turn(UP);
            break;
        case 's':
            snakes[0].turn(DOWN);
            break;
        case 'a':
            snakes[0].turn(LEFT);
            break;
        case 'd':
            snakes[0].turn(RIGHT);
            break;
        case 'p':
            paused = !paused;
            break;
        case 'x':
            quit = true;
            break;
        }
    }
}

void Game::update()
{
    Point next[2];
    bool grow[2] = {false, false};

    // age shob snake er lej soray, tarpor collision check
    for (int i = 0; i < players; i++)
    {
        next[i] = snakes[i].nextHead();
        grow[i] = next[i] == fruit;
        if (!grow[i])
            snakes[i].body.pop_back();
    }
    for (int i = 0; i < players; i++)
    {
        snakes[i].dir = snakes[i].nextDir;
        snakes[i].body.push_front(next[i]);
    }
    for (int i = 0; i < players; i++)
    {
        bool hit = isObstacle(next[i]) || snakes[i].contains(next[i], 1);
        if (players == 2)
            hit = hit || snakes[1 - i].contains(next[i]);
        if (hit)
            snakes[i].alive = false;
    }

    for (int i = 0; i < players; i++)
    {
        if (!snakes[i].alive)
            continue;
        if (next[i] == bonus)
        {
            snakes[i].score += 50;
            bonus = {-1, -1};
            Beep(1200, 40);
        }
        if (grow[i])
        {
            snakes[i].score += 10;
            eaten++;
            Beep(800, 30);
            fruit = freeCell();
            if (eaten % 5 == 0)
            { // protiti 5 fruit e bonus
                bonus = freeCell();
                bonusTime = 60;
            }
        }
    }
    if (bonusTime > 0 && --bonusTime == 0)
        bonus = {-1, -1};
}

void Game::border()
{
    color(WHITE);
    cout << "  " << string(WIDTH * 2 + 2, '#') << "\n";
}

void Game::draw()
{
    SetConsoleCursorPosition(console, {0, 0}); // flicker hobe na
    border();
    for (int y = 0; y < HEIGHT; y++)
    {
        color(WHITE);
        cout << "  #";
        for (int x = 0; x < WIDTH; x++)
        {
            Point p = {x, y};
            string cell = "  "; // protiti ghor 2 character
            int c = WHITE;
            if (isObstacle(p))
            {
                cell = "# ";
                c = GRAY;
            }
            if (p == fruit)
            {
                cell = "* ";
                c = RED;
            }
            if (p == bonus)
            {
                cell = "$ ";
                c = YELLOW;
            }
            for (int i = 0; i < players; i++)
            {
                const Snake &s = snakes[i];
                if (!s.contains(p))
                    continue;
                c = i == 0 ? GREEN : CYAN;
                if (p == s.body.front())
                { // matha
                    if (s.dir == RIGHT)
                        cell = ":>";
                    else if (s.dir == LEFT)
                        cell = "<:";
                    else if (s.dir == UP)
                        cell = "^^";
                    else
                        cell = "vv";
                }
                else if (p == s.body.back())
                    cell = ".."; // lej er sheshe
                else
                    cell = "()"; // shorir
            }
            color(c);
            cout << cell;
        }
        color(WHITE);
        cout << "#\n";
    }
    border();
    color(GREEN);
    cout << "  P1: " << snakes[0].score << "   ";
    if (players == 2)
    {
        color(CYAN);
        cout << "P2: " << snakes[1].score << "   ";
    }
    color(YELLOW);
    cout << "Level: " << level() << "   High Score: " << highScore << "      \n";
    color(WHITE);
    cout << (paused ? "  PAUSED - abar 'p' chapun        " : "  p = pause, x = quit             ") << "\n";
}

Game::Game() : highScore(0)
{
    console = GetStdHandle(STD_OUTPUT_HANDLE);
    ifstream in("highscore.txt");
    in >> highScore;
}

void Game::run(int count)
{
    players = count;
    snakes[0].reset({5, 5}, RIGHT);
    snakes[1].reset({24, 14}, LEFT);
    makeObstacles();
    fruit = bonus = {-1, -1};
    fruit = freeCell();
    bonusTime = eaten = 0;
    quit = paused = false;

    system("cls");
    while (!quit)
    {
        input();
        if (!paused)
            update();
        draw();
        if (!snakes[0].alive || (players == 2 && !snakes[1].alive))
            break;
        Sleep(max(60, 160 - (level() - 1) * 12));
    }

    int best = snakes[0].score;
    if (players == 2)
        best = max(best, snakes[1].score);
    if (best > highScore)
    {
        highScore = best;
        ofstream("highscore.txt") << highScore;
    }

    color(RED);
    cout << "\n  GAME OVER!  ";
    if (players == 2 && !quit)
    {
        if (snakes[0].alive)
            cout << "Player 1 jiteche!";
        else if (snakes[1].alive)
            cout << "Player 2 jiteche!";
        else
            cout << "Draw!";
    }
    color(WHITE);
    cout << "\n";
}
