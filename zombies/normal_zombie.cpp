#include "normal_zombie.hpp"
#include "../gui/sdl.hpp"

NormalZombie::NormalZombie(float y) : Zombie(y) { init(); }

NormalZombie::NormalZombie(float x, float y) : Zombie(x, y) { init(); }

void NormalZombie::init() { this->mTexture = &gZombieTexture[NORMAL_ZOMBIE]; }
