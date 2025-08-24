#include "card.hpp"
#include "clickable.hpp"

#include "../constants/ui.hpp"

extern LTexture gPlantTexture[PLANT_SUM];

void Card::init(PlantType t) {
  this->type = t;
  this->mTexture = &gPlantTexture[t];

  // clang-format off
  switch (t) {
    case PEA_SHOOTER: this->cost = 100; break;
    case SUNFLOWER: this->cost = 50; break;
    default:;
  }
  // clang-format on
}

Card::Card(PlantType t, int index)
    : Clickable(cardOriginX + index * cardWidthSize, cardOriginY, cardWidthSize,
                cardHeightSize) {
  init(t);
}

Card::Card(PlantType t, float posX, float posY) : Clickable(posX, posY) {
  init(t);
  this->area.w = cardWidthSize;
  this->area.h = cardHeightSize;
}

void Card::click() {}
