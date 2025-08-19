#ifndef INCLUDE_PLANTS_SUNFLOWER_HPP
#define INCLUDE_PLANTS_SUNFLOWER_HPP

#include "plant.hpp"

class Sunflower : public Plant {
public:
  Sunflower(float x = 0, float y = 0);
  void act(int time) override; // generate sunshine
  using Plant::render;
};

#endif // INCLUDE_PLANTS_SUNFLOWER_HPP
