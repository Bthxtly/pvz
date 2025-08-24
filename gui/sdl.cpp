#include "sdl.hpp"
#include "texture.hpp"

#include "../constants/ui.hpp"

#include <cstddef>
#include <cstdio>
#include <iostream>
#include <string>

SDL_Window *gWindow = NULL;

SDL_Renderer *gRenderer = NULL;

// Font
TTF_Font *gFont = NULL;

// Music
Mix_Music *gMusic = NULL;

// Sound effect
Mix_Chunk *gScratch = NULL;

// Global timer
LTimer gTimer;

// Textures
LTexture gMapTexture;
LTexture gPlantTexture[PLANT_SUM];
LTexture gZombieTexture[ZOMBIE_SUM];
LTexture gBulletTexture;
LTexture gSunshineTexture;

// Text textures
LTexture gSunTextTexture;
LTexture gCostTexture[cardWidth * cardHeight];

bool init() {
  // Initialize SDL
  if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) < 0) {
    printf("SDL could not initialize! SDL Error: %s\n", SDL_GetError());
    return false;
  }
  // Set texture filtering to linear
  if (!SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "1")) {
    printf("Warning: Linear texture filtering not enabled!");
  }

  // Create window
  gWindow = SDL_CreateWindow("Plants VS Zombies", SDL_WINDOWPOS_UNDEFINED,
                             SDL_WINDOWPOS_UNDEFINED, mapWidth, mapHeight,
                             SDL_WINDOW_SHOWN);
  if (gWindow == NULL) {
    printf("Window could not be created! SDL Error: %s\n", SDL_GetError());
    return false;
  }
  // Create vsynced renderer for window
  gRenderer = SDL_CreateRenderer(
      gWindow, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
  if (gRenderer == NULL) {
    printf("Renderer could not be created! SDL Error: %s\n", SDL_GetError());
    return false;
  }
  // Initialize renderer color
  SDL_SetRenderDrawColor(gRenderer, 0xFF, 0xFF, 0xFF, 0xFF);

  // Initialize PNG loading
  int imgFlags = IMG_INIT_PNG;
  if (!(IMG_Init(imgFlags) & imgFlags)) {
    printf("SDL_image could not initialize! SDL_image Error: %s\n",
           IMG_GetError());
    return false;
  }

  // Initialize SDL_ttf
  if (TTF_Init() == -1) {
    printf("SDL_ttf could not initialize! SDL_ttf Error: %s\n", TTF_GetError());
    return false;
  }

  // Initialize SDL_mixer
  if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) {
    printf("SDL_mixer could not initialize! SDL_mixer Error: %s\n",
           Mix_GetError());
    return false;
  }

  return true;
}

bool loadMedia() {
  std::string assets = "./assets/";

  // Load map texture
  gMapTexture.addRenderer(gRenderer);
  if (!gMapTexture.loadFromFile((assets + "map.png").c_str())) {
    printf("Failed to load map texture!\n");
    return false;
  }

  // Load plant textures
  do {
    std::string plant_name[PLANT_SUM];
    plant_name[PEA_SHOOTER] = "peashooter";
    plant_name[SUNFLOWER] = "sunflower";

    for (int i = 0; i < PLANT_SUM; ++i) {
      gPlantTexture[i].addRenderer(gRenderer);
      if (!gPlantTexture[i].loadFromFile(assets + "plants/" + plant_name[i] +
                                         ".png"))
        std::cout << "Failed to load texture: " << plant_name[i] << "\n";
    }
  } while (0);

  // Load zombie texture
  do {
    std::string zombie_name[ZOMBIE_SUM];
    zombie_name[HEADLESS_ZOMBIE] = "headless_zombie";
    zombie_name[ARMLESS_ZOMBIE] = "armless_zombie";
    zombie_name[NORMAL_ZOMBIE] = "normal_zombie";
    zombie_name[CONEHEAD_ZOMBIE] = "conehead_zombie";
    zombie_name[BUCKETHEAD_ZOMBIE] = "buckethead_zombie";

    for (int i = 0; i < ZOMBIE_SUM; ++i) {
      gZombieTexture[i].addRenderer(gRenderer);
      if (!gZombieTexture[i].loadFromFile(assets + "zombies/" + zombie_name[i] +
                                          ".png"))
        std::cout << "Falied to load texture: " << zombie_name[i] << "\n";
    }
  } while (0);

  // Load bullet texture
  gBulletTexture.addRenderer(gRenderer);
  if (!gBulletTexture.loadFromFile((assets + "bullets/pea.png").c_str())) {
    printf("Failed to load normal zombie texture!\n");
    return false;
  }

  // Load sunshine texture
  gSunshineTexture.addRenderer(gRenderer);
  if (!gSunshineTexture.loadFromFile(
          (assets + "plants/sunshine.png").c_str())) {
    printf("Failed to load sunshine texture!\n");
    return false;
  }

  // Load font
  if ((gFont =
           TTF_OpenFont((assets + "fonts/ComicShannsMono-Regular.otf").c_str(),
                        28)) == NULL) {
    printf("Failed to load DejaVuSans font! SDL_ttf Error: %s\n",
           TTF_GetError());
    return false;
  }

  // Load music
  gMusic = Mix_LoadMUS((assets + "beat.wav").c_str());
  if (gMusic == NULL) {
    printf("Failed to load beat music! SDL_mixer Error: %s\n", Mix_GetError());
    return false;
  }

  // Load sound effects
  gScratch = Mix_LoadWAV((assets + "scratch.wav").c_str());
  if (gScratch == NULL) {
    printf("Failed to load scratch sound effect! SDL_mixer Error: %s\n",
           Mix_GetError());
    return false;
  }

  return true;
}

void close() {
  // Free loaded images
  gMapTexture.free();
  gSunshineTexture.free();
  gSunTextTexture.free();
  for (auto t : gPlantTexture)
    t.free();
  for (auto t : gZombieTexture)
    t.free();

  // Destroy window
  SDL_DestroyRenderer(gRenderer);
  SDL_DestroyWindow(gWindow);
  gRenderer = NULL;
  gWindow = NULL;

  // Quit SDL subsystems
  TTF_Quit();
  IMG_Quit();
  SDL_Quit();
}

// private function used by dispaly()
void render_sun();
void render_cost();

void display() {
  // Clear screen
  SDL_SetRenderDrawColor(gRenderer, 0xFF, 0xFF, 0xFF, 0xFF);
  SDL_RenderClear(gRenderer);

  // Render map
  gMapTexture.render(0, 0);

  // Render current value of sunshine
  render_sun();

  // Render cards with costs
  for (auto card : cards) {
    card->render();
  }
  render_cost();

  // Render plants
  for (auto plant : plants) {
    plant->render();
  }

  // Render zombies
  for (auto zombie : zombies) {
    zombie->render();
  }

  // Render bullets
  for (auto bullet : bullets) {
    bullet->render();
  }

  // Render sunshines
  for (auto sunshine : sunshines) {
    sunshine->render();
  }

  // Update screen
  SDL_RenderPresent(gRenderer);
}

void render_sun() {
  SDL_Color textColor = {0, 0, 0}; // black

  gSunshineTexture.render(cardOriginX, cardOriginY);

  gSunTextTexture.addRenderer(gRenderer);
  if (!gSunTextTexture.loadFromRenderedText(std::to_string(sun), gFont,
                                            textColor))
    printf("Failed to render sun text");

  int x = cardOriginX + (cardWidthSize - gSunTextTexture.getWidth()) / 2;
  int y = cardOriginY + cardIconHeight +
          (cardLableHeight - gSunTextTexture.getHeight()) / 2;
  gSunTextTexture.render(x, y);
}

void render_cost() {
  SDL_Color textColor = {0, 0, 0}; // black

  int x, y;

  for (size_t i = 0; i < cards.size(); ++i) {
    auto &texture = gCostTexture[i];
    texture.addRenderer(gRenderer);
    if (!texture.loadFromRenderedText(std::to_string(cards[i]->getCost()),
                                      gFont, textColor))
      printf("Failed to render cost text");

    x = cardOriginX + cardWidthSize * (i + 1) +
        (cardWidthSize - texture.getWidth()) / 2;
    y = cardOriginY + cardIconHeight +
        (cardLableHeight - gSunTextTexture.getHeight()) / 2;
    texture.render(x, y);
  }
}
