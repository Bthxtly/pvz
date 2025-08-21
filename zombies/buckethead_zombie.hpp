#ifndef INCLUDE_ZOMBIES_BUCKETHEAD_ZOMBIE_HPP
#define INCLUDE_ZOMBIES_BUCKETHEAD_ZOMBIE_HPP

#include "zombie.hpp"

class BucketheadZombie : public Zombie {
public:
  BucketheadZombie(float y);
  BucketheadZombie(float x, float y);
  using Zombie::render;

  void update(int time);

private:
  void init();
};

#endif // INCLUDE_ZOMBIES_BUCKETHEAD_ZOMBIE_HPP
