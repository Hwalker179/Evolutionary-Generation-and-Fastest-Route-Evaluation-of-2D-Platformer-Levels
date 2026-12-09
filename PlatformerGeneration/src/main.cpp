#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include "Level.h"

int main(int argc, char* argv[])
{
    if (!SDL_Init(SDL_INIT_VIDEO)) return 1;

    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    if (!SDL_CreateWindowAndRenderer("Platformer Generation", 800, 800, 0, &window, &renderer))
    {
        SDL_Quit();
        return 1;
    }

    Level level = makeTestLevel();
    const float offset = 50.0f;
    bool running = true;

    while (running)
    {
        SDL_Event event;
        while (SDL_PollEvent(&event))
            if (event.type == SDL_EVENT_QUIT ||
                (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE))
                running = false;

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_FRect box{ offset, offset, level.size, level.size };
        SDL_RenderRect(renderer, &box);

        for (const Platform& p : level.platforms)
        {
            SDL_FRect r{ offset + p.x, offset + p.y, p.w, p.h };
            SDL_RenderFillRect(renderer, &r);
        }
        //start point drawing
        SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
        SDL_FRect s{ offset + level.start.x - 5, offset + level.start.y - 10, 10, 10 };
        SDL_RenderFillRect(renderer, &s);

        //end point drawing
        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
        SDL_FRect f{ offset + level.finish.x - 5, offset + level.finish.y - 10, 10, 10 };
        SDL_RenderFillRect(renderer, &f);

        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}