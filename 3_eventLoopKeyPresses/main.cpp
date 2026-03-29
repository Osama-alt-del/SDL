#include <SDL3/SDL.h>

int main(){
    // First we need to intialize SDL:
    if(!SDL_Init(SDL_INIT_VIDEO)){
        SDL_Log("Failure to initialize");
        return -1;
    }

    // Now we have to make the window:
    SDL_Window* window;
    SDL_Window* window2;
    window = SDL_CreateWindow("Event loops and key presses", 600, 400, SDL_WINDOW_RESIZABLE);
    window2 = SDL_CreateWindow("Event loops and key presses", 600, 400, SDL_WINDOW_RESIZABLE);
    
    // Define event:
    SDL_Event event;

    bool running = true;
    while(running){
        // This code will only run if there is an event, and it will check for the event type. 
        while (SDL_PollEvent(&event)){ // This is the loop where we handle all of the events.
            if (event.type == SDL_EVENT_QUIT){
                running =false;
            }else if (event.type == SDL_EVENT_KEY_DOWN){ // If a key is pressed, we do the following:
                SDL_Log("A key was pressed %c", event.key.key);
            }

        }
        // Application code:
    }

    // Make sure to quit and clean up all initialization
    SDL_Quit();

    return 0;
}
