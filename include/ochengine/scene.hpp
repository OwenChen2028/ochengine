#pragma once

#include "ochengine/collision.hpp"
#include "ochengine/container.hpp"
#include <SFML/Graphics.hpp>

namespace ochengine {

struct Scene {
  float gravity;

  Container<Object *> objects; // todo: use diff data structure (e.g. quadtree)

  Scene(const Container<Object *> &objects_ = Container<Object *>())
      : gravity(0.0f),
        objects(objects_) {}

  Scene(const Scene &) = delete;
  Scene &operator=(const Scene &) = delete;

  virtual ~Scene() {
    for (int i = 0; i < objects.GetSize(); i++) {
      delete objects.GetValue(i);
    }
  }

  void HandlePhysicsUpdates(float dt, IntegrationType method) {
    for (int i = 0; i < objects.GetSize(); i++) {
      if (objects.GetValue(i)->active) {
        objects.GetValue(i)->PhysicsUpdate(dt, method, gravity);
      }
    }
  }

  void HandleCollisions() {
    for (int i = 0; i < objects.GetSize(); i++) {
      for (int j = i + 1; j < objects.GetSize(); j++) {
        if (!objects.GetValue(i)->active || !objects.GetValue(j)->active) {
          continue;
        }

        Object *object1 = objects.GetValue(i);
        Object *object2 = objects.GetValue(j);
        bool collision = false;
        bool swapped = false;

        if (object1->shape == ShapeType::Circle && object2->shape == ShapeType::Rectangle) {
          Object *const temp = object1;
          object1 = object2;
          object2 = temp;
          swapped = true;
        }

        Collision col(object1, object2);

        if (object1->shape == ShapeType::Rectangle && object2->shape == ShapeType::Rectangle) {
          collision = CheckRectRectCol(&col);
        } else if (object1->shape == ShapeType::Rectangle && object2->shape == ShapeType::Circle) {
          collision = CheckRectCircleCol(&col);
        } else if (object1->shape == ShapeType::Circle && object2->shape == ShapeType::Circle) {
          collision = CheckCircleCircleCol(&col);
        }

        if (collision) {
          ResolveCollision(&col);
          CorrectPositions(&col);

          if (swapped) {
            Object *const temp = col.object1;
            col.object1 = col.object2;
            col.object2 = temp;

            col.normalX *= -1;
            col.normalY *= -1;
          }

          OnCollisionStay(col);
        }
      }
    }
  }

  virtual void HandleEvent(sf::Event) {}
  virtual void HandleUpdates() {}
  virtual void HandleFixedUpdate(float) {}
  virtual void OnCollisionStay(Collision &) {}

  virtual void HandleDraw(sf::RenderWindow &window) {
    window.clear();

    sf::RectangleShape rectShape;
    sf::CircleShape circleShape;

    for (int i = 0; i < objects.GetSize(); i++) {
      if (!objects.GetValue(i)->active) {
        continue;
      }

      if (objects.GetValue(i)->shape == ShapeType::Rectangle) {
        const Rect *const rect = static_cast<const Rect *>(objects.GetValue(i));

        rectShape.setSize(sf::Vector2f(rect->maxX - rect->minX, rect->maxY - rect->minY));
        rectShape.setPosition(rect->minX, rect->minY);
        rectShape.setFillColor(sf::Color::White);

        window.draw(rectShape);
      } else if (objects.GetValue(i)->shape == ShapeType::Circle) {
        const Circle *const circle = static_cast<const Circle *>(objects.GetValue(i));

        circleShape.setRadius(circle->radius);
        circleShape.setPosition(circle->posX - circle->radius, circle->posY - circle->radius);
        circleShape.setFillColor(sf::Color::White);

        window.draw(circleShape);
      }
    }
  }
};

} // namespace ochengine
