#include "Game.h"
#include "constants.h"

Game::Game() : player(100, 400), running(true) {
    SDL_Init(SDL_INIT_VIDEO);
    window   = SDL_CreateWindow("Platformer", WINDOW_W, WINDOW_H, 0);
    renderer = SDL_CreateRenderer(window, nullptr);

    platforms = {
        {0,   560, 800, 40},   // ground
        {100, 420, 160, 20},
        {350, 320, 160, 20},
        {580, 220, 160, 20},
        {200, 180, 120, 20},
    };
}

Game::~Game() {
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

void Game::run() {
    while (running) {
        handleEvents();
        update();
        render();
        SDL_Delay(16);
    }
}

void Game::handleEvents() {
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        if (e.type == SDL_EVENT_QUIT)
            running = false;
        if (e.type == SDL_EVENT_KEY_DOWN && e.key.key == SDLK_ESCAPE)
            running = false;
        if (e.type == SDL_EVENT_KEY_DOWN &&
            (e.key.key == SDLK_SPACE || e.key.key == SDLK_UP || e.key.key == SDLK_W))
            player.jump();
    }
}

void Game::update() {
    const bool* keys = SDL_GetKeyboardState(nullptr);
    player.handleInput(keys);
    player.applyPhysics();
    player.clampToWindow();
    player.resolveCollisions(platforms);
}

void Game::render() {
    SDL_SetRenderDrawColor(renderer, 30, 30, 50, 255);
    SDL_RenderClear(renderer);

    SDL_SetRenderDrawColor(renderer, 60, 180, 75, 255);
    for (const Platform& pl : platforms) {
        SDL_FRect r = pl.toFRect();
        SDL_RenderFillRect(renderer, &r);
    }

    player.draw(renderer);
    SDL_RenderPresent(renderer);
}
