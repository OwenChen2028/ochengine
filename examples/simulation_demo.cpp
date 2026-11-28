#include "ochengine/game.hpp"

using namespace ochengine;

struct SimulationScene : Scene {
  SimulationScene() {
    gravity = 500.0f;
    Reset();
  }

  void HandleEvent(sf::Event event) override {
    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::R) {
      Reset();
    }
  }

private:
  void Reset() {
    for (int i = 0; i < objects.GetSize(); i++) {
      delete objects.GetValue(i);
    }
    objects = Container<Object *>();

    auto *circle = new Circle(25.0f, {700.0f, 300.0f}, 2.0f);
    circle->velocity = {100.0f, 0.0f};
    objects.AddValue(circle);
    circle = new Circle(25.0f, {350.0f, 260.0f}, 2.0f);
    circle->velocity = {-100.0f, 0.0f};
    objects.AddValue(circle);

    auto *rect = new Rect({430.0f, 20.0f}, {530.0f, 70.0f}, 2.5f);
    rect->velocity = {100.0f, 0.0f};
    objects.AddValue(rect);
    rect = new Rect({60.0f, 470.0f}, {160.0f, 520.0f}, 2.5f);
    rect->velocity = {-100.0f, 0.0f};
    objects.AddValue(rect);

    rect = new Rect({230.0f, 10.0f}, {330.0f, 110.0f}, 5.0f);
    rect->velocity = {100.0f, 0.0f};
    objects.AddValue(rect);
    circle = new Circle(50.0f, {510.0f, 280.0f}, 5.0f);
    circle->velocity = {-100.0f, 0.0f};
    objects.AddValue(circle);

    objects.AddValue(new Rect({0.0f, -10.0f}, {800.0f, 0.0f}, 0.0f));   // top boundary
    objects.AddValue(new Rect({0.0f, 600.0f}, {800.0f, 610.0f}, 0.0f)); // bottom boundary
    objects.AddValue(new Rect({-10.0f, 0.0f}, {0.0f, 600.0f}, 0.0f));   // left boundary
    objects.AddValue(new Rect({800.0f, 0.0f}, {810.0f, 600.0f}, 0.0f)); // right boundary
  }
};

int main() {
  Game game("Simulation Demo", 800, 600);
  game.scenes.AddValue(new SimulationScene());

  game.ToggleWindow(true);
  game.PlayScene(0);

  return 0;
}
