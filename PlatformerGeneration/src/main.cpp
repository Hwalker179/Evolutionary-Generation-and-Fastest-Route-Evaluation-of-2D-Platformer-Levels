#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include "Level.h"
#include "Player.h"

int main(int argc, char* argv[])
{
    if (!SDL_Init(SDL_INIT_VIDEO)) return 1;

    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;

    //window
    if (!SDL_CreateWindowAndRenderer("Platformer Generation", 800, 800, 0, &window, &renderer))
    {
        SDL_Quit();
        return 1;
    }

    //test level
    Level level = makeTestLevel();
    const float offset = 50.0f;
    
    Player player;
    resetPlayer(player, level);

    //Physics advance in steps of 1/120s
    const float dt = 1.0f / 120.0f;
    //Stores real time that has passed but not been simulated
    float accumulator = 0.0f;
    Uint64 last = SDL_GetTicks();
    
    bool running = true;

    while (running)
    {
        SDL_Event event;
        while (SDL_PollEvent(&event))
            if (event.type == SDL_EVENT_QUIT ||
                (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE))
                running = false;

        //Timing
        Uint64 now = SDL_GetTicks();
        accumulator += (now - last) / 1000.0f; //Add the time since last frame
        last = now;
        if (accumulator > 0.25f) accumulator = 0.25f;

        //Input
        const bool* keys = SDL_GetKeyboardState(nullptr);
        float dir = (keys[SDL_SCANCODE_D] || keys[SDL_SCANCODE_RIGHT] ? 1.0f : 0.0f)
            - (keys[SDL_SCANCODE_A] || keys[SDL_SCANCODE_LEFT] ? 1.0f : 0.0f);
        bool jump = keys[SDL_SCANCODE_SPACE] || keys[SDL_SCANCODE_W] || keys[SDL_SCANCODE_UP];
        //Reset key r
        if (keys[SDL_SCANCODE_R]) resetPlayer(player, level);

        //Physics update - runs as many times as accumulated time allows, keeps movement identical
        while (accumulator >= dt)
        {
            updatePlayer(player, level, dir, jump, dt);
            accumulator -= dt;
        }

        //Clear screen to black
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
        //White border
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_FRect box{ offset, offset, level.size, level.size };
        SDL_RenderRect(renderer, &box);

        //Filled platforms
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

        //player drawing
        SDL_SetRenderDrawColor(renderer, 128, 0, 128, 255);
        SDL_FRect pr{ offset + player.x, offset + player.y, Movement::width, Movement::height };
        SDL_RenderFillRect(renderer, &pr);

        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}