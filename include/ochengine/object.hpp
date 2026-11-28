#pragma once

#include "ochengine/vec2.hpp"

namespace ochengine {

enum class IntegrationType { Euler, RK2 };

enum class ShapeType { Rectangle, Circle };

struct Object {
  float mass;

  float restitution;

  float velocityX;
  float velocityY;

  float gravity;

  ShapeType shape;
  bool active;

  float forceX;
  float forceY;

  Object(
      ShapeType shape_,
      float mass_ = 1.0f,
      float restitution_ = 1.0f,
      Vec2 velocity = {0.0f, 0.0f},
      float gravity_ = 0.0f)
      : mass(mass_),
        restitution(restitution_),
        velocityX(velocity.x),
        velocityY(velocity.y),
        gravity(gravity_),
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

  void PhysicsUpdate(float dt, IntegrationType method) {
    forceY += mass * gravity;

    const float invMass = GetInvMass();

    if (method == IntegrationType::Euler) { // symplectic euler
      velocityX += invMass * forceX * dt;
      velocityY += invMass * forceY * dt;

      Move(velocityX * dt, velocityY * dt);
    } else if (method == IntegrationType::RK2) { // midpoint runge kutta 2
      const float accelX = invMass * forceX;
      const float accelY = invMass * forceY;

      const float midVelocityX = velocityX + accelX * dt / 2.0f;
      const float midVelocityY = velocityY + accelY * dt / 2.0f;

      Move(midVelocityX * dt, midVelocityY * dt);

      velocityX += accelX * dt;
      velocityY += accelY * dt;
    }

    forceX = 0.0f;
    forceY = 0.0f;
  }
};

} // namespace ochengine
