#include "conehead_zombie.hpp"
#include "../gui/sdl.hpp"

ConeheadZombie::ConeheadZombie(float y) : Zombie(y) { init(); }

ConeheadZombie::ConeheadZombie(float x, float y) : Zombie(x, y) { init(); }

void ConeheadZombie::init() {
  this->hp = 640;
  this->mTexture = &gZombieTexture[CONEHEAD_ZOMBIE];
}

void ConeheadZombie::update(int time) {
  if (this->hp <= 370)
    this->mTexture = &gZombieTexture[NORMAL_ZOMBIE];
  Zombie::update(time);
}
