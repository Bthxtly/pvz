#ifndef INCLUDE_BULLETS_BULLET_HPP
#define INCLUDE_BULLETS_BULLET_HPP

#include "../constants/height.hpp"
#include "../gui/texture.hpp"

#include <SDL_rect.h>

class Bullet {
public:
  // Constructor and deconstructor
  Bullet(float x, float y);
  virtual ~Bullet();

  // Gets and Sets
  int getDamage() { return damage; }
  Height getHeight() { return height; }
  float getPosX() { return posX; }
  float getPosY() { return posY; }
  const SDL_Rect *getBox() { return &collision_box; }

  void move(int time);

  // Shows the bullet on the screen
  void render();

private:
  // Texture
  LTexture *mTexture;

  // used to check if a bullet hits zombie, etc.
  SDL_Rect collision_box;

  // basic proprieties
  float damage;
  Height height;
  float posX, posY;
};

#endif // INCLUDE_BULLETS_BULLET_HPP
