#include "sunflower.hpp"
#include "../gui/sdl.hpp"
#include "../misc/sunshine.hpp"

Sunflower::Sunflower(float x, float y) : Plant(x, y) {
  this->mTexture = &gPlantTexture[SUNFLOWER];
  this->cd = 6000;
  this->price = 50;
}

void Sunflower::act(int time) {
  cd -= time;
  if (cd < 0) {
    cd = 24000;
    sunshines.push_back(new Sunshine(this->posX + .1, this->posY - .1));
  }
}
