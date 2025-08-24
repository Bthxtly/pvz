#ifndef INCLUDE_MISC_CARD_HPP
#define INCLUDE_MISC_CARD_HPP

#include "../constants/plants.hpp"
#include "clickable.hpp"

class Card : public Clickable {
public:
  Card(PlantType t, int index);
  Card(PlantType t, float posX, float posY);

  int getCost() { return this->cost; }
  PlantType getType() { return this->type; }

  void click() override;

private:
  void init(PlantType t);

  int cost;
  PlantType type;
};

#endif // INCLUDE_MISC_CARD_HPP
