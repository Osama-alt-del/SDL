#define SDL_MAIN_USE_CALLBACKS 1

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

SDL_Window* window;

SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[]){
    if(!SDL_Init(SDL_INIT_VIDEO)){
        return SDL_APP_FAILURE;
    }
    // Always reference the documentation when using an API function
    // create window after the VIDEO subsystem has been initialized.
    window = SDL_CreateWindow("Hello World2 (callback)", 600, 400, SDL_WINDOW_RESIZABLE);
    return SDL_APP_CONTINUE; /* SUCCESS here will terminate the application */
}
// Aren't really doing anything with this for now, so just continue;
SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event){
    return SDL_APP_CONTINUE;
}

// For this we can return the same as the above
SDL_AppResult SDL_AppIterate(void *appstate){
    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *appstate, SDL_AppResult result){
    SDL_Quit();
}

