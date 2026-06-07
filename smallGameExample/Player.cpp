#include "Player.h"
#include "constants.h"
#include <algorithm>

Player::Player(float startX, float startY)
    : x(startX), y(startY), vx(0), vy(0), on_ground(false) {}

void Player::jump() {
    if (on_ground)
        vy = JUMP_VEL;
}

void Player::handleInput(const bool* keys) {
    vx = 0;
    if (keys[SDL_SCANCODE_LEFT]  || keys[SDL_SCANCODE_A]) vx = -MOVE_SPEED;
    if (keys[SDL_SCANCODE_RIGHT] || keys[SDL_SCANCODE_D]) vx =  MOVE_SPEED;
}

void Player::applyPhysics() {
    vy += GRAVITY;
    x  += vx;
    y  += vy;
}

void Player::clampToWindow() {
    if (x < 0)                   { x = 0;                   vx = 0; }
    if (x + PLAYER_W > WINDOW_W) { x = WINDOW_W - PLAYER_W; vx = 0; }
}

bool Player::rectsOverlap(float px, float py, int pw, int ph,
                           int rx, int ry, int rw, int rh) {
    return px < rx + rw && px + pw > rx &&
           py < ry + rh && py + ph > ry;
}

void Player::resolveCollisions(const std::vector<Platform>& platforms) {
    on_ground = false;
    for (const Platform& pl : platforms) {
        if (!rectsOverlap(x, y, PLAYER_W, PLAYER_H, pl.x, pl.y, pl.w, pl.h))
            continue;

        float overlap_left  = (x + PLAYER_W) - pl.x;
        float overlap_right = (pl.x + pl.w)  - x;
        float overlap_top   = (y + PLAYER_H)  - pl.y;
        float overlap_bot   = (pl.y + pl.h)   - y;

        float min_h = std::min(overlap_left, overlap_right);
        float min_v = std::min(overlap_top,  overlap_bot);

        if (min_v < min_h) {
            if (overlap_top < overlap_bot) {
                y         = pl.y - PLAYER_H;
                vy        = 0;
                on_ground = true;
            } else {
                y  = pl.y + pl.h;
                vy = 0;
            }
        } else {
            x  = (overlap_left < overlap_right) ? pl.x - PLAYER_W : pl.x + pl.w;
            vx = 0;
        }
    }
}

void Player::draw(SDL_Renderer* renderer) const {
    SDL_SetRenderDrawColor(renderer, 230, 120, 30, 255);
    SDL_FRect rect = { x, y, PLAYER_W, PLAYER_H };
    SDL_RenderFillRect(renderer, &rect);
}
