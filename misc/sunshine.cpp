#include "sunshine.hpp"
#include "../constants/ui.hpp"
#include "../gui/sdl.hpp"
#include "clickable.hpp"

Sunshine::Sunshine(float posX, float posY) : Clickable(posX, posY) {
  area.w = area.h = grassSize;
  sun = 25;
  mTexture = &gSunshineTexture;
}

bool Sunshine::isClicked(int x, int y) {
  // a single sunshine can not be picked twice or more
  return !clicked && Clickable::isClicked(x, y);
}

bool Sunshine::isCollected() { return area.x <= 0 || area.y <= 0; }

void Sunshine::click() {
  clicked = true;
  disX = area.x - cardOriginX;
  disY = area.y - cardOriginY;
}

void Sunshine::move(int time) {
  if (!clicked)
    return;

  area.x -= time * disX / 1000;
  area.y -= time * disY / 1000;
}
