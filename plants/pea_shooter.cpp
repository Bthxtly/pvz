#include "pea_shooter.hpp"
#include "../gui/sdl.hpp"

PeaShooter::PeaShooter(float x, float y) : Plant(x, y) {
  this->mTexture = &gPlantTexture[PEA_SHOOTER];
  this->cd = 2000;
  this->price = 100;
}

void PeaShooter::act(int time) {
  cd -= time;
  if (cd < 0) {
    cd = 2000;
    bullets.push_back(new Bullet(this->posX + .4, this->posY));
  }
}
