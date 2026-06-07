#include "Platform.h"

Platform::Platform(int x, int y, int w, int h) : x(x), y(y), w(w), h(h) {}

SDL_FRect Platform::toFRect() const {
    return { (float)x, (float)y, (float)w, (float)h };
}
