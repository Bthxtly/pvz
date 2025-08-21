#ifndef INCLUDE_ZOMBIES_ZOMBIE_HPP
#define INCLUDE_ZOMBIES_ZOMBIE_HPP

#include "../gui/texture.hpp"

class Zombie {
public:
  // Constructors
  Zombie(float y);
  Zombie(float x, float y);
  virtual ~Zombie();

  // Gets and Sets
  int getHp() { return hp; }
  float getVel() { return velocity; }
  float getPosX() { return posX; }
  float getPosY() { return posY; }

  void hurt(int demage) { this->hp -= demage; }

  // Moves the zombie
  void move(int time);

  // Shows the Zombie on the screen
  void render();

  bool isAlive();

protected:
  // Texture
  LTexture *mTexture;

  // basic proprieties
  int hp;
  float velocity;
  float posX, posY;
};

#endif // INCLUDE_ZOMBIES_ZOMBIE_HPP
