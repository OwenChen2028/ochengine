#pragma once

#include "ochengine/vec2.hpp"

namespace ochengine {

enum class IntegrationType { Euler, RK2 };

enum class ShapeType { Rectangle, Circle };

struct Object {
  float mass;

  float restitution;

  Vec2 velocity;

  float gravityScale;

  ShapeType shape;
  bool active;

  float forceX;
  float forceY;

  Object(
      ShapeType shape_,
      float mass_ = 1.0f,
      float restitution_ = 1.0f,
      float gravityScale_ = 1.0f,
      Vec2 velocity_ = {0.0f, 0.0f})
      : mass(mass_),
        restitution(restitution_),
        velocity(velocity_),
        gravityScale(gravityScale_),
        shape(shape_),
        active(true),
        forceX(0.0f),
        forceY(0.0f) {}

  float GetInvMass() const {
    return mass != 0.0f ? 1.0f / mass : 0.0f;
  }

  virtual ~Object() = default;

  virtual float GetCenterX() const = 0;
  virtual float GetCenterY() const = 0;

  virtual void Move(float dx, float dy) = 0;

  void PhysicsUpdate(float dt, IntegrationType method, float gravity = 0.0f) {
    forceY += mass * gravity * gravityScale;

    const float invMass = GetInvMass();

    if (method == IntegrationType::Euler) { // symplectic euler
      velocity.x += invMass * forceX * dt;
      velocity.y += invMass * forceY * dt;

      Move(velocity.x * dt, velocity.y * dt);
    } else if (method == IntegrationType::RK2) { // midpoint runge kutta 2
      const float accelX = invMass * forceX;
      const float accelY = invMass * forceY;

      const float midVelocityX = velocity.x + accelX * dt / 2.0f;
      const float midVelocityY = velocity.y + accelY * dt / 2.0f;

      Move(midVelocityX * dt, midVelocityY * dt);

      velocity.x += accelX * dt;
      velocity.y += accelY * dt;
    }

    forceX = 0.0f;
    forceY = 0.0f;
  }
};

} // namespace ochengine
