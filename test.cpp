#include <SDL2/SDL.h>
#include <iostream>

const int SCREEN_WIDTH = 640;
const int SCREEN_HEIGHT = 480;

int main (int argc, char *argv[]) {
  // This is the window:
  SDL_Window * window = NULL;

  //Surface contained by the window
  SDL_Surface* screenSurface = NULL;

  //Initialize SDL
  if (SDL_Init(SDL_INIT_VIDEO) < 0) {
    std::cout << "SDL could not initialize properly";
  }
  else{
    // Create the Window
    window = SDL_CreateWindow( "SDL Tutorial", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN );
    if (window == NULL) {
      std::cout << "Window could not be created!";
    }
    else{
      // Get the window Surface
      screenSurface = SDL_GetWindowSurface(window);

      // Fill in white 
      SDL_FillRect( screenSurface, NULL, SDL_MapRGB( screenSurface->format, 0xFF, 0xFF, 0xFF ) );

      // Update surface
      SDL_UpdateWindowSurface(window);


      std::cout << "The window should be created";
      SDL_Delay(5000);

      // This returns off screen, so I don't have the necessary dependencies installed.
      std::cout << SDL_GetCurrentVideoDriver();

      // Hack to get the window to stay up (??)
      // SDL_Event e; bool quit = false; while( quit == false ){ while( SDL_PollEvent( &e ) ){ if( e.type == SDL_QUIT ) quit = true; } }
    }
  }

  //Destroy window
  SDL_DestroyWindow( window );

  //Quit SDL subsystems
  SDL_Quit();
  return 0;
}

