#include "GameEngine.h"
#include "Constants.h"
#include "GameComponent.h"

namespace cnts = constants;
namespace gui
{
    GameEngine::GameEngine()
    {
        SDL_Init(SDL_INIT_VIDEO);
        win = SDL_CreateWindow("Window test", cnts::gScreenWidth, cnts::gScreenHeight, 0);
        ren = SDL_CreateRenderer(win, NULL);
    }
    GameEngine::~GameEngine()
    {
        SDL_DestroyRenderer(ren);
        SDL_DestroyWindow(win);
        SDL_Quit();
    }

    void GameEngine::add(CompPtr c)
    {
        comps.push_back(c);
    }

    void GameEngine::drawRect(const Rect& r, Color c)
    {
        SDL_SetRenderDrawColor(ren, c.r, c.g, c.b, c.a);
        SDL_FRect rect { r.x, r.y, r.w, r.h };
        SDL_RenderFillRect(ren, &rect);
    }
                
    void GameEngine::run()
    {
        bool running = true;
        while(running)
        {
            SDL_Event event;
            while(SDL_PollEvent(&event))
            {
                switch(event.type)
                {
                    case SDL_EVENT_QUIT:
                        running = false;
                        break;
                }
            }
            SDL_SetRenderDrawColor(ren, 30, 30, 30, 255);
            SDL_RenderClear(ren);
            for (CompPtr c : comps)
            {
                c->draw(*this);   
            }
            SDL_RenderPresent(ren);
        }
    }
}
