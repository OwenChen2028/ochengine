# Brick Breaker

A brick-breaker game built with Ochengine. Clear the bricks with the ball while
keeping it above the paddle.

## Build

You need a C++11 compiler, CMake 3.16 or newer, and SFML 2.5 or newer.
Build and run the game from this directory:

```bash
cmake -S . -B build
cmake --build build
./build/brick_breaker
```

## Controls

- A/D or Left/Right: move the paddle
- Space: launch the ball
- R: restart the game

## Gameplay

You start with three lives and 40 bricks. Clearing the board starts the next
level with a faster launch speed. The window title shows the score, remaining
lives, and current level.
