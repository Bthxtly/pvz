#include "pea_shooter.hpp"
#include "../gui/sdl.hpp"
#include <vector>

extern std::vector<Zombie *> zombies;

PeaShooter::PeaShooter(float x, float y) : Plant(x, y) {
  this->mTexture = &gPlantTexture[PEA_SHOOTER];
  this->cd = 1500;
  this->price = 100;
}

void PeaShooter::act(int time) {
  cd -= time;
  if (cd < 0 && findZombie()) {
    cd = 1500;
    bullets.push_back(new Bullet(this->posX + .4, this->posY));
  }
}

bool PeaShooter::findZombie() {
  // any zombie is at the same line as peashooter and is ahead of him
  for (auto zombie : zombies) {
    if ((fabs(this->posY - zombie->getPosY()) < 0.01) &&
        this->posX < zombie->getPosX())
      return true;
  }
  return false;
}
