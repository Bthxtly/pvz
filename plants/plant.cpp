#include "plant.hpp"
#include "../constants/ui.hpp"

Plant::Plant() {
  this->hp = 300;
  this->height = Height::NORMAL;
}

Plant::Plant(float x, float y) : Plant() {
  this->posX = x;
  this->posY = y;

  int box_x = grassOriginX + (posX + .25) * grassSize;
  int box_y = grassOriginY + posY * grassSize;
  this->collision_box = {box_x, box_y, grassSize / 2, grassSize};
}

Plant::~Plant() { mTexture = NULL; }

void Plant::render() {
  // Show the plant on the grass
  int x = grassOriginX + posX * grassSize;
  int y = grassOriginY + posY * grassSize;
  mTexture->render(x, y);
}

bool Plant::isAlive() { return hp > 0; }
