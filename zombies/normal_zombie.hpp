#ifndef INCLUDE_ZOMBIES_NORMAL_ZOMBIE_HPP
#define INCLUDE_ZOMBIES_NORMAL_ZOMBIE_HPP

#include "zombie.hpp"

class NormalZombie : public Zombie {
public:
  NormalZombie(float y);
  using Zombie::render;
};

#endif // INCLUDE_ZOMBIES_NORMAL_ZOMBIE_HPP
