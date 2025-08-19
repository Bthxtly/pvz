#include "normal_zombie.hpp"
#include "../gui/sdl.hpp"

NormalZombie::NormalZombie(float y) : Zombie(y) {
  this->mTexture = &gZombieTexture[NORMAL_ZOMBIE];
}
