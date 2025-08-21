#ifndef INCLUDE_ZOMBIES_NORMAL_ZOMBIE_HPP
#define INCLUDE_ZOMBIES_NORMAL_ZOMBIE_HPP

#include "zombie.hpp"

class NormalZombie : public Zombie {
public:
  NormalZombie(float y);
  NormalZombie(float x, float y);
  using Zombie::render;

private:
  void init();
};

#endif // INCLUDE_ZOMBIES_NORMAL_ZOMBIE_HPP
