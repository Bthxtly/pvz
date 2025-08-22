# Plants VS Zombies implementation with SDL2
PVZ is a time-honored game, and a simple game as well. Just by chance, I want
to implement the game by myself. And at the time of `2025-07-31
18:53:45.532001023 +0800`, this project is created. Enjoy the game!

## Preview
![Ha ha!](preview.png)

The background(map, cards) are drawn with [python](./assets/map_generator.py).
And rest textures like plants and zombies are drawn by myself, waving finger on
touchpad in GIMP... As for purple plants, I'm too lazy to find a type of green
that is visible on the grass, which has three colors.

## Codes
```
.
├── assets
│   ├── beat.wav
│   ├── bg.png
│   ├── bullets/
│   ├── fonts/
│   ├── map.png
│   ├── map_generator.py
│   ├── plants/
│   ├── scratch.wav
│   └── zombies/
├── bullets
│   ├── bullet.cpp
│   └── bullet.hpp
├── CMakeLists.txt
├── constants
│   ├── height.hpp
│   ├── plants.hpp
│   ├── ui.hpp
│   ├── velocity.hpp
│   └── zombies.hpp
├── gui
│   ├── sdl.cpp
│   ├── sdl.hpp
│   ├── texture.cpp
│   ├── texture.hpp
│   ├── timer.cpp
│   └── timer.hpp
├── logic.cpp
├── main.cpp
├── misc
│   ├── card.cpp
│   ├── card.hpp
│   ├── clickable.cpp
│   ├── clickable.hpp
│   ├── coin.cpp
│   ├── coin.hpp
│   ├── sunshine.cpp
│   └── sunshine.hpp
├── plants
│   ├── pea_shooter.cpp
│   ├── pea_shooter.hpp
│   ├── plant.cpp
│   ├── plant.hpp
│   ├── sunflower.cpp
│   └── sunflower.hpp
├── preview.png
├── README.md
└── zombies
    ├── buckethead_zombie.cpp
    ├── buckethead_zombie.hpp
    ├── conehead_zombie.cpp
    ├── conehead_zombie.hpp
    ├── normal_zombie.cpp
    ├── normal_zombie.hpp
    ├── zombie.cpp
    └── zombie.hpp
```
