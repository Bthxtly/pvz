#ifndef INCLUDE_GUI_SDL_HPP
#define INCLUDE_GUI_SDL_HPP

#include "../plants/plant.hpp"
#include "../zombies/zombie.hpp"

#include "../constants/plants.hpp"
#include "../constants/zombies.hpp"

#include "../bullets/bullet.hpp"

#include "../misc/card.hpp"
#include "../misc/sunshine.hpp"

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_mixer.h>
#include <SDL2/SDL_ttf.h>
#include <vector>

#include "texture.hpp"
#include "timer.hpp"

extern SDL_Window *gWindow;

extern SDL_Renderer *gRenderer;

extern LTimer gTimer;

// Font
extern TTF_Font *gFont;

// Music
extern Mix_Music *gMusic;

// Sound effect
extern Mix_Chunk *gScratch;

// Texture
extern LTexture gMapTexture;
extern LTexture gPlantTexture[PLANT_SUM];
extern LTexture gZombieTexture[ZOMBIE_SUM];
extern LTexture gBulletTexture;
extern LTexture gSunshineTexture;

extern std::vector<Card *> cards;
extern std::vector<Plant *> plants;
extern std::vector<Zombie *> zombies;
extern std::vector<Bullet *> bullets;
extern std::vector<Sunshine *> sunshines;

// Value of sunshine
extern int sun;

bool init();

bool loadMedia();

void display();

void close();

// void display();

#endif // INCLUDE_GUI_SDL_HPP
