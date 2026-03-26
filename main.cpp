#include <SDL3/SDL.h>

int main(){
    // So here we are initializing the video subsystem of SDL API
    if(!SDL_Init(SDL_INIT_VIDEO)){
        SDL_Log("Failed to initialize");
        return -1; // This stops the main function and ends the program
    }
    // Just make it easier to use this pointer.
    SDL_Window* window;

    window = SDL_CreateWindow("Hello world", 600, 400, 
        SDL_WINDOW_RESIZABLE|SDL_WINDOW_BORDERLESS);
    SDL_Delay(5000);
    SDL_Quit();
    return 0;
}
