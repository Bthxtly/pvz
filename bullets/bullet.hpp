#ifndef INCLUDE_BULLETS_BULLET_HPP
#define INCLUDE_BULLETS_BULLET_HPP

#include "../constants/height.hpp"
#include "../gui/texture.hpp"

#include "../zombies/zombie.hpp"

#include <vector>

extern std::vector<Zombie *> zombies;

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

  void move(Uint32 time);

  // Whether the bullet beats the zombie
  bool beat(Zombie *zombie);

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
