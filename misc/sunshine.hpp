#ifndef INCLUDE_MISC_SUNSHINE_HPP
#define INCLUDE_MISC_SUNSHINE_HPP

#include "clickable.hpp"

class Sunshine : public Clickable {
public:
  Sunshine(float posX, float posY);

  int getSun() { return sun; }

  bool isClicked(int x, int y);

  bool isCollected();

  void click() override;

  void move(int time);

private:
  // how many sunshine value to get
  int sun;

  // for animation, moving from current place to top left
  int disX, disY;
};

#endif // INCLUDE_MISC_SUNSHINE_HPP
