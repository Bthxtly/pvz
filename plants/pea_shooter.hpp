#ifndef INCLUDE_PLANTS_PEASHOOTER_HPP
#define INCLUDE_PLANTS_PEASHOOTER_HPP

#include "plant.hpp"

class PeaShooter : public Plant {
public:
  PeaShooter(float x = 0, float y = 0);
  void act(int time) override; // shoot peas
  using Plant::render;

private:
  bool findZombie();
};

#endif // INCLUDE_PLANTS_PEASHOOTER_HPP
