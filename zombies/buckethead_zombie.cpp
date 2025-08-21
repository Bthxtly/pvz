#include "buckethead_zombie.hpp"
#include "../gui/sdl.hpp"

BucketheadZombie::BucketheadZombie(float y) : Zombie(y) { init(); }

BucketheadZombie::BucketheadZombie(float x, float y) : Zombie(x, y) { init(); }

void BucketheadZombie::init() {
  this->hp = 1370;
  this->mTexture = &gZombieTexture[BUCKETHEAD_ZOMBIE];
}

void BucketheadZombie::update(int time) {
  if (this->hp <= 270)
    this->mTexture = &gZombieTexture[NORMAL_ZOMBIE];
  Zombie::update(time);
}
