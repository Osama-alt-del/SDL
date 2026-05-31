#include <SDL3/SDL.h>

// gonna have some functions here to draw stuff.

// Draw a circle (we use the midpoint algorithm apparently)
void drawCircle(SDL_Renderer* renderer, int x0, int y0, int radius)
{
    int x = radius-1;
    int y = 0;
    int dx = 1;
    int dy = 1;
    int err = dx - (radius << 1);

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);

    while (x >= y)
    {
      SDL_RenderLine(renderer, x0 + x, y0 - y);
      SDL_RenderLine(renderer, x0 + x, y0 + y);
      SDL_RenderLine(renderer, x0 - x, y0 - y);
      SDL_RenderLine(renderer, x0 - x, y0 + y);
      SDL_RenderLine(renderer, x0 + y, y0 - x);
      SDL_RenderLine(renderer, x0 + y, y0 + x);
      SDL_RenderLine(renderer, x0 - y, y0 - x);
      SDL_RenderLine(renderer, x0 - y, y0 + x);

        if (err <= 0)
        {
            y++;
            err += dy;
            dy += 2;
        }
        
        if (err > 0)
        {
            x--;
            dx += 2;
            err += dx - (radius << 1);
        }
    }
}

