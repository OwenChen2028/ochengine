#pragma once

#include "ochengine/math.hpp"
#include "ochengine/shapes.hpp"

namespace ochengine {

struct Collision {
  Object *object1;
  Object *object2;

  float normalX;
  float normalY;

  float penetration;

  Collision(Object *object1_, Object *object2_)
      : object1(object1_),
        object2(object2_),
        normalX(0.0f),
        normalY(0.0f),
        penetration(0.0f) {}
};

inline bool CheckRectRectCol(Collision *col) {
  const Rect *const r1 = static_cast<const Rect *>(col->object1);
  const Rect *const r2 = static_cast<const Rect *>(col->object2);

  const float dispX = r2->GetCenterX() - r1->GetCenterX();
  const float dispY = r2->GetCenterY() - r1->GetCenterY();

  const float r1EdgeX = r1->maxX - r1->minX;
  const float r2EdgeX = r2->maxX - r2->minX;

  const float overlapX = r1EdgeX / 2 + r2EdgeX / 2 - FindAbs(dispX);

  if (overlapX >= 0) {
    const float r1EdgeY = r1->maxY - r1->minY;
    const float r2EdgeY = r2->maxY - r2->minY;

    const float overlapY = r1EdgeY / 2 + r2EdgeY / 2 - FindAbs(dispY);

    if (overlapY >= 0) {
      if (overlapX < overlapY) {
        col->normalX = FindSign(dispX);
        col->normalY = 0;

        col->penetration = overlapX;

        return true;
      } else {
        col->normalX = 0;
        col->normalY = FindSign(dispY);

        col->penetration = overlapY;

        return true;
      }
    }
  }

  return false;
}

inline bool CheckCircleCircleCol(Collision *col) {
  const Circle *const c1 = static_cast<const Circle *>(col->object1);
  const Circle *const c2 = static_cast<const Circle *>(col->object2);

  const float dispX = c2->posX - c1->posX;
  const float dispY = c2->posY - c1->posY;

  const float rSquared = FindSquare(c1->radius + c2->radius);
  const float dispSquared = FindSquare(dispX) + FindSquare(dispY);

  if (dispSquared > rSquared) {
    return false;
  }

  if (dispSquared != 0) {
    const float dispMagnitude = FindSqrt(dispSquared);

    col->normalX = dispX / dispMagnitude;
    col->normalY = dispY / dispMagnitude;

    col->penetration = c1->radius + c2->radius - dispMagnitude;
  } else {
    col->normalX = 1;
    col->normalY = 0;

    col->penetration = c1->radius + c2->radius;
  }

  return true;
}

inline bool CheckRectCircleCol(Collision *col) {
  const Rect *const r1 = static_cast<const Rect *>(col->object1);
  const Circle *const c2 = static_cast<const Circle *>(col->object2);

  const float dispX = c2->posX - r1->GetCenterX();
  const float dispY = c2->posY - r1->GetCenterY();

  const float r1EdgeX = r1->maxX - r1->minX;
  const float r1EdgeY = r1->maxY - r1->minY;

  const float closestX = FindClamp(dispX, -1 * r1EdgeX / 2, r1EdgeX / 2);
  const float closestY = FindClamp(dispY, -1 * r1EdgeY / 2, r1EdgeY / 2);

  if (dispX == closestX && dispY == closestY) {
    const float distX = r1EdgeX / 2 - FindAbs(dispX);
    const float distY = r1EdgeY / 2 - FindAbs(dispY);

    if (distX < distY) {
      col->normalX = FindSign(dispX);
      col->normalY = 0;
      col->penetration = c2->radius + distX;
    } else {
      col->normalX = 0;
      col->normalY = FindSign(dispY);
      col->penetration = c2->radius + distY;
    }

    return true;
  }

  const float normalX = dispX - closestX;
  const float normalY = dispY - closestY;

  const float radius = c2->radius;
  const float normalSquared = FindSquare(normalX) + FindSquare(normalY);

  if (normalSquared > FindSquare(radius)) {
    return false;
  }

  const float normalMagnitude = FindSqrt(normalSquared);

  col->normalX = normalX / normalMagnitude;
  col->normalY = normalY / normalMagnitude;

  col->penetration = c2->radius - normalMagnitude;

  return true;
}

inline void ResolveCollision(const Collision *col) {
  Object *const object1 = col->object1;
  Object *const object2 = col->object2;

  float tempInvMass1 = object1->GetInvMass();
  float tempInvMass2 = object2->GetInvMass();

  if (tempInvMass1 == 0 && tempInvMass2 == 0) { // two infinite mass objects collide
    if (object1->velocity.x != 0 || object1->velocity.y != 0) {
      tempInvMass1 = 1.0f;
    } else if (object2->velocity.x != 0 || object2->velocity.y != 0) {
      tempInvMass2 = 1.0f;
    } else {
      return;
    }
  }

  const float relVelocityX = object2->velocity.x - object1->velocity.x;
  const float relVelocityY = object2->velocity.y - object1->velocity.y;

  const float normalX = col->normalX;
  const float normalY = col->normalY;

  const float normalVelocity = FindDot(relVelocityX, relVelocityY, normalX, normalY);

  if (normalVelocity > 0) {
    return;
  }

  const float minRestitution = FindMin(object1->restitution, object2->restitution);

  const float impulseMagnitude =
      (-1 * (1 + minRestitution) * normalVelocity) / (tempInvMass1 + tempInvMass2);

  object1->velocity.x -= tempInvMass1 * impulseMagnitude * normalX;
  object1->velocity.y -= tempInvMass1 * impulseMagnitude * normalY;

  object2->velocity.x += tempInvMass2 * impulseMagnitude * normalX;
  object2->velocity.y += tempInvMass2 * impulseMagnitude * normalY;
}

inline void CorrectPositions(const Collision *col) {
  Object *const object1 = col->object1;
  Object *const object2 = col->object2;

  float tempInvMass1 = object1->GetInvMass();
  float tempInvMass2 = object2->GetInvMass();

  if (tempInvMass1 == 0 && tempInvMass2 == 0) { // two infinite mass objects collide
    if (object1->velocity.x != 0 || object1->velocity.y != 0) {
      tempInvMass1 = 1.0f;
    } else if (object2->velocity.x != 0 || object2->velocity.y != 0) {
      tempInvMass2 = 1.0f;
    } else {
      return;
    }
  }

  constexpr float correctionFactor = 0.2f;
  constexpr float correctionThreshold = 0.01f;

  const float correctionMagnitude = correctionFactor *
                                    FindMax(col->penetration - correctionThreshold, 0.0f) /
                                    (tempInvMass1 + tempInvMass2);

  const float correctionX = correctionMagnitude * col->normalX;
  const float correctionY = correctionMagnitude * col->normalY;

  object1->Move(-1 * tempInvMass1 * correctionX, -1 * tempInvMass1 * correctionY);
  object2->Move(tempInvMass2 * correctionX, tempInvMass2 * correctionY);
}

} // namespace ochengine
