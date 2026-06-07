#pragma once
#include <SDL3/SDL.h>
#include <vector>
#include "Player.h"
#include "Platform.h"

class Game {
public:
    Game();
    ~Game();

    void run();

private:
    SDL_Window*           window;
    SDL_Renderer*         renderer;
    Player                player;
    std::vector<Platform> platforms;
    bool                  running;

    void handleEvents();
    void update();
    void render();
};
