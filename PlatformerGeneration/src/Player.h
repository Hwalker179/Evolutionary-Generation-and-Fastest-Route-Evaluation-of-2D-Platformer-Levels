#pragma once

#include "Level.h"
#include <algorithm>

//Movement model constants
namespace Movement
{
    constexpr float walkSpeed = 200.0f;
    constexpr float gravity = 1200.0f;
    constexpr float jumpSpeed = 500.0f;
    constexpr float width = 16.0f;
    constexpr float height = 24.0f;
}

struct Player
{
    float x = 0, y = 0; //top left corner of the player
    float vx = 0, vy = 0; //velocity
    bool onGround = false;
};
//Reset
inline void resetPlayer(Player& p, const Level& level)
{
    p = Player{};
    p.x = level.start.x - Movement::width / 2;
    p.y = level.start.y - Movement::height;
}

inline bool overlaps(const Player& p, const Platform& pl)
{
    return p.x < pl.x + pl.w && p.x + Movement::width  > pl.x &&
        p.y < pl.y + pl.h && p.y + Movement::height > pl.y;
}

//Advance the player by one fixed timestep
//dir : -1 left, 0 none, +1 right
inline void updatePlayer(Player& p, const Level& level, float dir, bool jump, float dt)
{
    using namespace Movement;
    //Velocity
    p.vx = dir * walkSpeed;
    if (jump && p.onGround)
        p.vy = -jumpSpeed;
    p.vy += gravity * dt;

    //Horizontal movement and collision
    p.x += p.vx * dt;
    p.x = std::clamp(p.x, 0.0f, level.size - width);
    for (const Platform& pl : level.platforms)
        if (overlaps(p, pl))
        {
            if (p.vx > 0) p.x = pl.x - width;
            else if (p.vx < 0) p.x = pl.x + pl.w;
        }

    //Vertical movement and collision
    p.y += p.vy * dt;
    p.onGround = false;
    if (p.y < 0) { p.y = 0; p.vy = 0; }
    for (const Platform& pl : level.platforms)
        if (overlaps(p, pl))
        {
            if (p.vy > 0) { p.y = pl.y - height; p.onGround = true; }
            else if (p.vy < 0) p.y = pl.y + pl.h;
            p.vy = 0;
        }

    if (p.y > level.size)
        resetPlayer(p, level);
}