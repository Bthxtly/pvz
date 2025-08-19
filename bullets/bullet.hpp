#ifndef INCLUDE_BULLETS_BULLET_HPP
#define INCLUDE_BULLETS_BULLET_HPP

#include "../constants/height.hpp"
#include "../gui/texture.hpp"

class Bullet {
public:
  // Constructor and deconstructor
  Bullet(float x, float y);
  virtual ~Bullet();

  // Gets and Sets
  int getDemage() { return demage; }
  Height getHeight() { return height; }
  float getPosX() { return posX; }
  float getPosY() { return posY; }

  // Moves
  void move(Uint32 time);

  // Shows the bullet on the screen
  void render();

private:
  // Texture
  LTexture *mTexture;

  // basic proprieties
  int demage;
  Height height;
  float posX, posY;
};

#endif // INCLUDE_BULLETS_BULLET_HPP
