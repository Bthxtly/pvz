#include <SDL_rect.h>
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
extern int sun;

// if two collision box is intersected
bool isIntersected(const SDL_Rect *a, const SDL_Rect *b);
void eat(Zombie *zombie, Plant *plant, int time);

Uint32 last_time = 0;
int game_speed = 1;

bool logic() {
  int passed_time = gTimer.getTicks() - last_time;
  passed_time *= game_speed;

  // move bullets
  for (auto it = bullets.begin(); it != bullets.end();) {
    auto &bullet = (*it);
    for (auto zombie : zombies) {
      if (isIntersected(bullet->getBox(), zombie->getBox())) {
        zombie->hurt(bullet->getDamage());
        delete bullet;
        it = bullets.erase(it);
        goto end_loop;
      }
    }
    bullet->move(passed_time);
    ++it;
  end_loop:;
  }

  // update plants and remove dead plants
  for (auto it = plants.begin(); it != plants.end();) {
    auto &plant = (*it);
    if (plant->isAlive()) {
      plant->act(passed_time);
      ++it;
    } else {
      delete plant;
      it = plants.erase(it);
    }
  }

  // move alive and remove dead zombies
  for (auto it = zombies.begin(); it != zombies.end();) {
    auto &zombie = (*it);
    if (zombie->isAlive()) {
      zombie->update(passed_time);

      // zombie eats plant
      for (auto plant : plants)
        if (isIntersected(zombie->getBox(), plant->getBox()))
          eat(zombie, plant, passed_time);

      ++it;
    } else {
      delete zombie;
      it = zombies.erase(it);
    }
  }

  // update sunshine animation and remove reached sunshine
  for (auto it = sunshines.begin(); it != sunshines.end();) {
    auto &sunshine = (*it);
    if (!sunshine->isCollected()) {
      sunshine->move(passed_time);
      ++it;
    } else {
      delete sunshine;
      it = sunshines.erase(it);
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
      for (auto sunshine : sunshines) {
        if (sunshine->isClicked(x, y)) {
          sunshine->click();
          sun += sunshine->getSun();
          break; // pick only one sunshine for every click
        }
      }
    }

    if (e.type == SDL_KEYDOWN || e.type == SDL_KEYUP) {
      switch (e.key.keysym.sym) {
      // q to quit game
      case SDLK_q:
        return false;

      // space key to speed up 3 times
      case SDLK_SPACE:
        game_speed = e.type == SDL_KEYDOWN ? 3 : 1;
        break;

      // p to pause game: freezing game, but allowing clicks
      case SDLK_p:
        if (e.type == SDL_KEYDOWN)
          game_speed = game_speed ? 0 : 1;
        break;
      }
    }
  }

  return true;
}

bool isIntersected(const SDL_Rect *a, const SDL_Rect *b) {
  return SDL_HasIntersection(a, b);
}

void eat(Zombie *zombie, Plant *plant, int time) {
  zombie->setEating(true);
  plant->hurt(zombie->getDamage() * time / 1000);

  if (!plant->isAlive())
    zombie->setEating(false);
}
