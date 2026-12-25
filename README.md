# Snake King

A console Snake game written in C++ for Windows.

## Features

- Single player and two player modes
- Obstacles inside the board
- Bonus fruit
- Levels with increasing speed
- High score saved to a file
- Colors, sound and pause
- Object-oriented code split into multiple files

## Controls

| Key | Action |
|---|---|
| `W` `A` `S` `D` | Move (Player 1) |
| Arrow keys | Move (Player 2, also works in single player) |
| `P` | Pause / resume |
| `X` | Quit the current game |
| `M` | Back to menu after game over |

## Rules

- A red `*` gives 10 points and makes the snake longer.
- A yellow `$` bonus appears after every 5 fruits. It gives 50 points and disappears after a short time.
- The outer border wraps around to the opposite side.
- Hitting an obstacle or a snake body ends the game.
- In two player mode, the surviving snake wins. If both crash together, it is a draw.

## Build and Run

Requires Windows and a g++ compiler such as MinGW.

In Git Bash:

```bash
g++ -std=c++11 *.cpp -o SnakeKing
./SnakeKing.exe
```

## Project Structure

| File | Contents |
|---|---|
| `main.cpp` | Menu and program entry point |
| `Common.h` | Shared libraries, constants and types |
| `Snake.h`, `Snake.cpp` | Snake movement and collision check |
| `Game.h`, `Game.cpp` | Input, game logic, drawing and score |
