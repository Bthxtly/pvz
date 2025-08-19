#include "clickable.hpp"
#include "../constants/ui.hpp"

Clickable::Clickable(float posX, float posY) {
  int x = grassOriginX + posX * grassSize;
  int y = grassOriginY + posY * grassSize;
  area.x = x;
  area.y = y;
  // leave width and height for child classes
}

Clickable::Clickable(int x, int y, int w, int h) { area = {x, y, w, h}; }

Clickable::~Clickable() { mTexture = NULL; }

bool Clickable::isClicked(int x, int y) {
  return ((x <= area.x + area.w) && (x >= area.x) && (y <= area.y + area.h) &&
          (y >= area.y));
}

void Clickable::render() { mTexture->render(area.x, area.y); }
