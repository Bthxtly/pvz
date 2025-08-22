#include "bullet.hpp"
#include "../constants/height.hpp"
#include "../constants/ui.hpp"
#include "../gui/sdl.hpp"
#include <cstdlib>

Bullet::Bullet(float x, float y) {
  this->mTexture = &gBulletTexture;
  this->damage = 20;
  this->height = Height::NORMAL;
  this->posX = x;
  this->posY = y;

  int box_x = grassOriginX + (posX + .375) * grassSize;
  int box_y = grassOriginY + (posY + .375) * grassSize;
  this->collision_box = {box_x, box_y, grassSize / 4, grassSize / 4};
}

Bullet::~Bullet() { mTexture = NULL; }

void Bullet::move(int time) {
  this->posX += 3. * time / 1000;
  this->collision_box.x = grassOriginX + (posX + .375) * grassSize;
}

void Bullet::render() {
  // Show the bullet
  int x = grassOriginX + posX * grassSize;
  int y = grassOriginY + posY * grassSize;
  mTexture->render(x, y);
}
