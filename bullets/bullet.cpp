#include "bullet.hpp"
#include "../constants/height.hpp"
#include "../constants/ui.hpp"
#include "../gui/sdl.hpp"
#include <cstdlib>

Bullet::Bullet(float x, float y) {
  this->mTexture = &gBulletTexture;
  this->demage = 20;
  this->height = Height::NORMAL;
  this->posX = x;
  this->posY = y;
}

Bullet::~Bullet() { mTexture = NULL; }

void Bullet::move(Uint32 time) { posX += 2. * time / 1000; }

bool Bullet::beat(Zombie *zombie) {
  return ((fabs(this->posY - zombie->getPosY()) < 0.01) &&
          (this->posX >= zombie->getPosX()));
}

void Bullet::render() {
  // Show the bullet
  int x = grassOriginX + posX * grassSize;
  int y = grassOriginY + posY * grassSize;
  mTexture->render(x, y);
}
