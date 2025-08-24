#include <vector>

#include "constants/plants.hpp"
#include "gui/sdl.hpp"
#include "gui/timer.hpp"

#include "plants/pea_shooter.hpp"
#include "plants/plant.hpp"
#include "plants/sunflower.hpp"

#include "zombies/buckethead_zombie.hpp"
#include "zombies/conehead_zombie.hpp"
#include "zombies/normal_zombie.hpp"
#include "zombies/zombie.hpp"

#include "bullets/bullet.hpp"

#include "misc/card.hpp"
#include "misc/sunshine.hpp"

std::vector<Card *> cards;
std::vector<Plant *> plants;
std::vector<Zombie *> zombies;
std::vector<Bullet *> bullets;
std::vector<Sunshine *> sunshines;
int sun = 50;

void initialize();
bool logic();

int main() {
  // Game initialize
  initialize();

  // NOTE: only for test
  cards.push_back(new Card(PEA_SHOOTER, 1));
  cards.push_back(new Card(SUNFLOWER, 2));
  plants.push_back(new PeaShooter(0, 0));
  plants.push_back(new PeaShooter(1, 0));
  plants.push_back(new PeaShooter(2, 0));
  plants.push_back(new PeaShooter(0, 3));
  plants.push_back(new PeaShooter(1, 2));
  plants.push_back(new PeaShooter(2, 2));
  plants.push_back(new Sunflower(0, 2));
  plants.push_back(new Sunflower(7, 0));
  plants.push_back(new Sunflower(8, 2));
  plants.push_back(new Sunflower(8, 3));
  zombies.push_back(new NormalZombie(3));
  zombies.push_back(new ConeheadZombie(2));
  zombies.push_back(new BucketheadZombie(0));

  // Game logic
  gTimer.start();

  for (;;) {
    display();
    if (!logic())
      break;
  }

  // Free resources and close SDL
  close();
  return 0;
}

void initialize() {
  // Start up SDL and create window
  if (!init()) {
    printf("Failed to initialize!\n");
    exit(EXIT_FAILURE);
  }

  // Load media
  if (!loadMedia()) {
    printf("Failed to load media!\n");
    exit(EXIT_FAILURE);
  }
}
