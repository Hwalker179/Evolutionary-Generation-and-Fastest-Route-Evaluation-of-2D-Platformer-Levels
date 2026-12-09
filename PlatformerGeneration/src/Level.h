#pragma once

#include <SDL3/SDL.h>
#include <vector>

struct Platform
{
    float x, y, w, h;
};

struct Level
{
    float size = 700.0f;
    SDL_FPoint start{};
    SDL_FPoint finish{};
    std::vector<Platform> platforms;
};

inline Level makeTestLevel()
{
    Level level;

    level.platforms = {
        {   0.0f, 500.0f, 100.0f, 20.0f },
        { 150.0f, 430.0f, 100.0f, 20.0f },
        { 300.0f, 360.0f, 100.0f, 20.0f },
        { 450.0f, 290.0f, 100.0f, 20.0f },
        { 600.0f, 220.0f, 100.0f, 20.0f }
    };

    level.start = { 50.0f, 500.0f };
    level.finish = { 650.0f, 220.0f };

    return level;
}