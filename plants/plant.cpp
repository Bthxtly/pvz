#include "plant.hpp"
#include "../constants/ui.hpp"
#include "../gui/sdl.hpp"
#include <string>

Plant::Plant() {
  this->hp = 100;
  this->height = Height::NORMAL;
}

Plant::Plant(float x, float y) : Plant() {
  this->posX = x;
  this->posY = y;
}

Plant::~Plant() { mTexture = NULL; }

void Plant::render() {
  // Show the plant on the grass
  int x = grassOriginX + posX * grassSize;
  int y = grassOriginY + posY * grassSize;
  mTexture->render(x, y);
}

void Plant::render(int i) {
  // Show the plant texture
  int x = cardOriginX + cardWidthSize * i;
  int y = cardOriginY;
  mTexture->render(x, y);

  // Show the price
  LTexture *lPriceTexture = new LTexture();
  lPriceTexture->addRenderer(gRenderer);
  if (!lPriceTexture->loadFromRenderedText(std::to_string(price), gFont,
                                           {0, 0, 0}))
    printf("Failed to render price");

  x = cardOriginX + cardWidthSize * i +
      (cardWidthSize - lPriceTexture->getWidth()) / 2;
  y = cardOriginY + cardIconHeight +
      (cardLableHeight - lPriceTexture->getHeight()) / 2;
  lPriceTexture->render(x, y);
}

bool Plant::isAlive() { return hp > 0; }
