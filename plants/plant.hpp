#ifndef INCLUDE_PLANTS_PLANT_HPP
#define INCLUDE_PLANTS_PLANT_HPP

#include "../constants/height.hpp"
#include "../gui/texture.hpp"
#include <string>

class Plant {
public:
  // Constructor and deconstructor
  Plant(); // for cards
  Plant(float x, float y);
  virtual ~Plant();

  // Gets and Sets
  float getHp() { return hp; }
  Height getHeight() { return height; }
  float getPosX() { return posX; }
  float getPosY() { return posY; }
  const SDL_Rect *getBox() { return &collision_box; }

  virtual void hurt(float damage) { this->hp -= damage; }

  // Acts as time passing by
  virtual void act(int time) = 0;

  // Shows the plant on the grass
  void render();

  // Shows the plant on the cards
  void render(int index);

  bool isAlive();

protected:
  // Texture
  LTexture *mTexture;

  // used to check if a zombie could eat plant, etc.
  SDL_Rect collision_box;

  // basic proprieties
  std::string name;
  float hp;
  Height height;
  float posX, posY;

  int cd;

  int price;
};

#endif // INCLUDE_PLANTS_PLANT_HPP
