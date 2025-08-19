#include "zombie.hpp"
#include "../constants/ui.hpp"
#include "../constants/velocity.hpp"

Zombie::Zombie(float y) {
  this->posX = grassWidth;
  this->posY = y;
  this->hp = 100;
  this->velocity = Velocity::BASIC;
}

Zombie::Zombie(float x, float y) : Zombie(y) { this->posX = x; }

Zombie::~Zombie() { mTexture = NULL; }

void Zombie::move(int time) {
  // Move the zombie left
  posX -= velocity * time / 1000;
}

void Zombie::render() {
  // Show the zombie
  int x = grassOriginX + posX * grassSize;
  int y = grassOriginY + posY * grassSize;
  mTexture->render(x, y);
}

bool Zombie::isAlive() { return hp > 0 && posX > -1; }
