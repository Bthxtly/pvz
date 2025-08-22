#include "zombie.hpp"
#include "../constants/ui.hpp"
#include "../constants/velocity.hpp"
#include "../constants/zombies.hpp"
#include "../gui/sdl.hpp"

Zombie::Zombie(float y) {
  this->posX = grassWidth;
  this->posY = y;
  this->hp = 270;
  this->velocity = Velocity::BASIC;
  this->damage = 100;
  this->eating = false;

  int box_x = grassOriginX + (posX + .25) * grassSize;
  int box_y = grassOriginY + posY * grassSize;
  this->collision_box = {box_x, box_y, grassSize / 2, grassSize};
}

Zombie::Zombie(float x, float y) : Zombie(y) {
  this->posX = x;
  this->collision_box.x = grassOriginX + (posX + .25) * grassSize;
}

Zombie::~Zombie() { mTexture = NULL; }

void Zombie::update(int time) {
  if (!this->eating) {
    // Move the zombie left
    this->posX -= velocity * time / 1000;

    // Update the collision box
    this->collision_box.x = grassOriginX + (posX + .25) * grassSize;
  }

  // Change status
  if (this->hp <= 90) {
    this->mTexture = &gZombieTexture[HEADLESS_ZOMBIE];
    this->hp -= 60 * time / 1000.;
  } else if (this->hp <= 180)
    this->mTexture = &gZombieTexture[ARMLESS_ZOMBIE];
}

void Zombie::render() {
  // Show the zombie
  int x = grassOriginX + posX * grassSize;
  int y = grassOriginY + posY * grassSize;
  mTexture->render(x, y);
}

bool Zombie::isAlive() { return hp > 0 && posX > -1; }
