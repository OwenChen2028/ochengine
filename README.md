# Ochengine

Ochengine is a small, header-only 2D physics engine written in C++11 without the
standard library. It uses SFML for windows, input, and drawing. The container
and math routines, including square root, are implemented in the engine.

## Features

- Circle and axis-aligned rectangle collision detection
- Impulse-based collision response with restitution and position correction
- Symplectic Euler and midpoint RK2 integration
- Scenes with event, update, collision, and drawing hooks

## Build

Requirements:

- C++ compiler with C++11 support
- CMake 3.16 or newer
- SFML 2.5 or newer

On Ubuntu, SFML can be installed with `sudo apt install libsfml-dev`.

```bash
cmake -S . -B build
cmake --build build
```

Pass `-DOCHENGINE_BUILD_EXAMPLES=OFF` to CMake to skip the examples.

## Cleaning generated files

Clean generated files and inactive example build directories with CMake's
standard `clean` target:

```bash
cmake --build build --target clean
```

## Examples

```bash
./build/simulation_demo
./build/pong_demo
```

Press R to restart either demo. In Pong, W/S controls the left paddle, the arrow
keys control the right paddle, and Space serves the ball. The first player to
11 points wins. Close the window to quit.

### Full games

- [Brick Breaker](examples/brick_breaker/README.md)
- [Brick Breaker 3D](examples/brick_breaker_3d/README.md)

## Use as a library

Add `include/` to your include path, then include either the complete engine:

```cpp
#include <ochengine/ochengine.hpp>
```

or only the headers needed by your program. The CMake target is
`ochengine::ochengine` when the project is included with `add_subdirectory`.

All engine types and math helpers are in the `ochengine` namespace.

Shape constructors take geometry first: `Circle(radius, center)` and
`Rect(min, max)`. Positions, bounds, and initial velocities use `Vec2`.
Optional trailing arguments are mass, restitution, velocity, and gravity;
these default to 1, 1, zero velocity, and zero gravity.

```cpp
// A stationary wall with infinite mass.
scene.objects.AddValue(new ochengine::Rect({0.0f, 0.0f}, {800.0f, 20.0f}, 0.0f));

// A moving circle.
scene.objects.AddValue(new ochengine::Circle(
    25.0f, {700.0f, 300.0f}, 2.0f, 1.0f, {100.0f, 0.0f}, 500.0f));
```

Derive from `ochengine::Scene` and add an instance to `game.scenes`. `PlayScene` takes the
scene's index. Objects go in the scene's `objects` container. `Game` owns its
scenes, and `Scene` owns its objects.

Inverse mass is computed by `Object::GetInvMass()` from the current `mass`; a
mass of zero represents infinite mass and returns zero inverse mass.

The available hooks are:

- `HandleEvent` for SFML input events
- `HandleUpdates` once per frame
- `HandleFixedUpdate` before each physics step
- `OnCollisionStay` after a collision is resolved
- `HandleDraw` for drawing the frame

The default `HandleDraw` clears the window and draws every active object in
white. An override replaces that behavior.
