#include <vector>

#include "gui/sdl.hpp"
#include "gui/timer.hpp"

#include "bullets/bullet.hpp"
#include "misc/sunshine.hpp"
#include "plants/plant.hpp"
#include "zombies/zombie.hpp"

extern LTimer gTimer;

extern std::vector<Plant *> cards;
extern std::vector<Plant *> plants;
extern std::vector<Zombie *> zombies;
extern std::vector<Bullet *> bullets;
extern std::vector<Sunshine *> sunshines;
extern Uint32 sun;

Uint32 last_time = 0;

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
