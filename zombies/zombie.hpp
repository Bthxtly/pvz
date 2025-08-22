#ifndef INCLUDE_ZOMBIES_ZOMBIE_HPP
#define INCLUDE_ZOMBIES_ZOMBIE_HPP

#include "../constants/height.hpp"
#include "../gui/texture.hpp"

#include <SDL_rect.h>

class Zombie {
public:
  // Constructors
  Zombie(float y);
  Zombie(float x, float y);
  virtual ~Zombie();

  // Gets and Sets
  float getHp() { return hp; }
  float getVel() { return velocity; }
  float getDamage() { return damage; }
  float getPosX() { return posX; }
  float getPosY() { return posY; }
  const SDL_Rect *getBox() { return &collision_box; }

  void setEating(bool f) { this->eating = f; }

  virtual void hurt(float damage) { this->hp -= damage; }

  // Moves the zombie
  virtual void update(int time);

  // Shows the Zombie on the screen
  void render();

  bool isAlive();

protected:
  // Texture
  LTexture *mTexture;

  // used to check if a bullet hits zombie, etc.
  SDL_Rect collision_box;

  // basic proprieties
  float hp;
  float velocity;
  float damage;
  Height height;
  float posX, posY;

  // is eating plant
  bool eating;
};

#endif // INCLUDE_ZOMBIES_ZOMBIE_HPP
