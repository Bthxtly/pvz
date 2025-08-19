#include "sunshine.hpp"
#include "../constants/ui.hpp"
#include "../gui/sdl.hpp"

Sunshine::Sunshine(float posX, float posY) : Clickable(posX, posY) {
  area.w = area.h = grassSize;
  sun = 25;
  mTexture = &gSunshineTexture;
}

void Sunshine::click() {
  // FIXME: add sunshine value
}
