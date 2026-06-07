#pragma once
#include <SDL3/SDL.h>

class Platform {
public:
    int x, y, w, h;

    Platform(int x, int y, int w, int h);
    SDL_FRect toFRect() const;
};
