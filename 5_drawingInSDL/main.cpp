#include <SDL3/SDL.h>
#include "./draw.h"

#define HEIGHT 480
#define WIDTH 520

int main() {
    // Initialise SDL and the SDL_INIT_VIDEO subsystem
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Failed to initialised");
        return -1;
    }

    // create a pointer to an SDL_Window class to handle the window:
    SDL_Window* window;

    // Define the window and the flags associated with it:
    window = SDL_CreateWindow("Drawing in SDL", WIDTH, HEIGHT, 0);

    // We are going to create a renderer, which is a 2d context for drawing a window.
    SDL_Renderer* renderer;
    renderer = SDL_CreateRenderer(window, NULL);

    

    bool run = true;

    // to take event, we first have to define the event type
    while (run) {
        SDL_Event event;
        // Events
        while (SDL_PollEvent(&event)){
            // check for exit event.
            if (event.type == SDL_EVENT_QUIT) {
                run = false;
                break;
            }
        }
        
        // looks like we can do this
        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
        SDL_RenderClear(renderer);
        drawCircle(renderer, 50, 50, 50);

        SDL_RenderPresent(renderer);
    }

    // At the end here, we need to make sure to clean up all of the initialisation
    SDL_Quit();
    return 0;
}
