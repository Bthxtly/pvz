#ifndef INCLUDE_MISC_PICK_HPP
#define INCLUDE_MISC_PICK_HPP

#include "../gui/texture.hpp"

#include <SDL_rect.h>

// all elements that is clickable like
// sunshine, cards, and the settings button,
// but not planting, which will be dealt specially
class Clickable {
public:
  // map x, y from grass to the whole window
  Clickable(float posX, float posY);
  // initialize area directly
  Clickable(int x, int y, int w, int h);
  virtual ~Clickable();

  bool isClicked(int x, int y);
  virtual void click() = 0;

  void render();

protected:
  // pickable area
  SDL_Rect area;
  bool clicked;

  // for rendering
  LTexture *mTexture;
};

#endif // INCLUDE_MISC_PICK_HPP
