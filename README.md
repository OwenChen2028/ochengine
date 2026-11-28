# Ochengine

Ochengine is a small, header-only 2D physics engine written in C++11. It uses
SFML for windows, input, and drawing, and implements its own containers and
math routines without standard-library headers in the physics code.

## Features

- Circle and axis-aligned rectangle collision detection
- Impulse-based collision response with restitution and position correction
- Symplectic Euler and midpoint RK2 integration
- Scenes with event, update, collision, and drawing hooks

## Build

You need a C++11 compiler, CMake 3.16 or newer, and SFML 2.5 or newer.
On Ubuntu, install SFML with `sudo apt install libsfml-dev`, then build:

```bash
cmake -S . -B build
cmake --build build
```

The build includes two demos. Pass `-DOCHENGINE_BUILD_EXAMPLES=OFF` to skip them.
They are disabled by default when another project includes Ochengine.

## Examples

```bash
./build/simulation_demo
./build/pong_demo
```

Press R to restart either demo. In Pong, W/S controls the left paddle, the arrow
keys control the right paddle, and Space serves the ball. The first player to
11 points wins. Close the window to quit.

For larger examples, see [Brick Breaker](examples/brick_breaker/README.md) and
[Brick Breaker 3D](examples/brick_breaker_3d/README.md). Each has its own build
instructions.

## Use as a library

In CMake, add Ochengine with `add_subdirectory` and link your target to
`ochengine::ochengine`. You can also add `include/` to your compiler's include
path and link SFML yourself. The engine's types are in the `ochengine` namespace.

Here is a complete program with a falling ball and a floor:

```cpp
#include <ochengine/ochengine.hpp>

int main() {
  ochengine::Game game("Demo", 800, 600);
  auto *scene = new ochengine::Scene();
  auto *ball = new ochengine::Circle(20.0f, {400.0f, 100.0f}, {100.0f, 0.0f});
  scene->gravity = 500.0f;
  scene->objects.AddValue(ball);
  scene->objects.AddValue(new ochengine::Rect({0.0f, 580.0f}, {800.0f, 600.0f}, 0.0f));
  game.scenes.AddValue(scene);
  game.ToggleWindow(true);
  game.PlayScene(0);
}
```

Create circles with a radius and center, or rectangles with their minimum and
maximum corners. To give either shape an initial velocity, pass a `Vec2` after
its geometry, as above. You can also change `velocity` afterward.

The remaining optional arguments are mass, restitution, and gravity scale,
which default to 1. Set the scene's `gravity` for downward acceleration. An
object's `gravityScale` multiplies that acceleration; zero disables it.
A mass of zero makes an object unaffected by forces.

The game owns the scenes you add, and each scene owns its objects, so you do not
need to delete them yourself.

To add input, game logic, or custom drawing, derive from `ochengine::Scene` and
override the hooks you need:

- `HandleEvent` for SFML input events
- `HandleUpdates` once per frame
- `HandleFixedUpdate` before each physics step
- `OnCollisionStay` after a collision is resolved
- `HandleDraw` for drawing the frame

Scenes draw active objects in white by default. Override `HandleDraw` to provide
your own drawing code.
