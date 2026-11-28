#pragma once

#include "ochengine/object.hpp"

namespace ochengine {

struct Rect : Object {
  float minX;
  float minY;

  float maxX;
  float maxY;

  Rect(
      Vec2 min,
      Vec2 max,
      float mass_ = 1.0f,
      float restitution_ = 1.0f,
      float gravityScale_ = 1.0f)
      : Object(ShapeType::Rectangle, mass_, restitution_, gravityScale_),
        minX(min.x),
        minY(min.y),
        maxX(max.x),
        maxY(max.y) {}

  Rect(
      Vec2 min,
      Vec2 max,
      Vec2 velocity_,
      float mass_ = 1.0f,
      float restitution_ = 1.0f,
      float gravityScale_ = 1.0f)
      : Rect(min, max, mass_, restitution_, gravityScale_) {
    velocity = velocity_;
  }

  float GetCenterX() const override {
    return (minX + maxX) / 2;
  }

  float GetCenterY() const override {
    return (minY + maxY) / 2;
  }

  void Move(float dx, float dy) override {
    minX += dx;
    maxX += dx;

    minY += dy;
    maxY += dy;
  }
};

struct Circle : Object {
  float radius;

  float posX;
  float posY;

  Circle(
      float radius_,
      Vec2 center,
      float mass_ = 1.0f,
      float restitution_ = 1.0f,
      float gravityScale_ = 1.0f)
      : Object(ShapeType::Circle, mass_, restitution_, gravityScale_),
        radius(radius_),
        posX(center.x),
        posY(center.y) {}

  Circle(
      float radius_,
      Vec2 center,
      Vec2 velocity_,
      float mass_ = 1.0f,
      float restitution_ = 1.0f,
      float gravityScale_ = 1.0f)
      : Circle(radius_, center, mass_, restitution_, gravityScale_) {
    velocity = velocity_;
  }

  float GetCenterX() const override {
    return posX;
  }

  float GetCenterY() const override {
    return posY;
  }

  void Move(float dx, float dy) override {
    posX += dx;
    posY += dy;
  }
};

} // namespace ochengine
