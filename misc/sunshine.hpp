#ifndef INCLUDE_MISC_SUNSHINE_HPP
#define INCLUDE_MISC_SUNSHINE_HPP

#include "clickable.hpp"

class Sunshine : public Clickable {
public:
  Sunshine(float posX, float posY);

  int getSun() { return sun; }

  void click() override;

private:
  // how many sunshine value to get
  int sun;
};

#endif // INCLUDE_MISC_SUNSHINE_HPP
