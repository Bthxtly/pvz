#include <SDL_events.h>
#include <vector>

#include "gui/sdl.hpp"
#include "gui/timer.hpp"

#include "plants/pea_shooter.hpp"
#include "plants/plant.hpp"
#include "plants/sunflower.hpp"

#include "zombies/normal_zombie.hpp"
#include "zombies/zombie.hpp"

#include "bullets/bullet.hpp"

#include "misc/sunshine.hpp"

std::vector<Plant *> cards;
std::vector<Plant *> plants;
std::vector<Zombie *> zombies;
std::vector<Bullet *> bullets;
std::vector<Sunshine *> sunshines;
Uint32 sun = 50;
Uint32 last_time = 0;

void initialize();
bool logic();

int main() {
  // Game initialize
  initialize();

  // NOTE: only for test
  cards.push_back(new PeaShooter());
  cards.push_back(new Sunflower());
  plants.push_back(new PeaShooter(0, 3));
  plants.push_back(new PeaShooter(1, 2));
  plants.push_back(new Sunflower(0, 2));
  zombies.push_back(new NormalZombie(3));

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

bool logic() {
  Uint32 passed_time = gTimer.getTicks() - last_time;

  // update plants and remove dead plants
  for (auto it = plants.begin(); it != plants.end();) {
    auto &plant = (*it);
    if (plant->isAlive()) {
      plant->act(passed_time);
      ++it;
    } else {
      it = plants.erase(it);
    }
  }

  // move alive and remove dead zombies
  for (auto it = zombies.begin(); it != zombies.end();) {
    auto &zombie = (*it);
    if (zombie->isAlive()) {
      zombie->move(passed_time);
      ++it;
    } else {
      it = zombies.erase(it);
      // NOTE: only for test
      zombies.push_back(new NormalZombie(3));
    }
  }

  // move bullets
  for (auto it = bullets.begin(); it != bullets.end();) {
    auto &bullet = (*it);
    // FIXME: only when bullet is not demaged
    if (1) {
      bullet->move(passed_time);
      ++it;
    } else {
      it = bullets.erase(it);
      // NOTE: only for test
      zombies.push_back(new NormalZombie(3));
    }
  }

  last_time = gTimer.getTicks();

  // respond to user's events
  SDL_Event e;
  while (SDL_PollEvent(&e)) {
    if (e.type == SDL_QUIT)
      return false;

    // if mouse button is pressed
    if (e.type == SDL_MOUSEBUTTONDOWN) {
      int x, y;
      SDL_GetMouseState(&x, &y);

      // if the sunshine is collected
      for (auto it = sunshines.begin(); it != sunshines.end();) {
        auto &sunshine = (*it);
        if (sunshine->isClicked(x, y)) {
          it = sunshines.erase(it);
          sun += sunshine->getSun();
          break; // pick only one sunshine for every click
        } else {
          ++it;
        }
      }
    }

    if (e.type == SDL_KEYDOWN) {
      switch (e.key.keysym.sym) {
      case SDLK_q:
        return false;
      }
    }
  }

  return true;
}
