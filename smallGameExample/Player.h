#pragma once
#include <SDL3/SDL.h>
#include <vector>
#include "Platform.h"

class Player {
public:
    Player(float startX, float startY);

    void handleInput(const bool* keys);
    void applyPhysics();
    void clampToWindow();
    void resolveCollisions(const std::vector<Platform>& platforms);
    void jump();
    void draw(SDL_Renderer* renderer) const;

private:
    float x, y;
    float vx, vy;
    bool  on_ground;

    static bool rectsOverlap(float px, float py, int pw, int ph,
                              int rx, int ry, int rw, int rh);
};
