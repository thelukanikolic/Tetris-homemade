#include "GameEngine.h"
#include "Constants.h"
#include "GameComponent.h"

namespace
{
    gui::Key toKey(SDL_Keycode k)
    {
        switch(k)
        {
            case SDLK_LEFT : return gui::Key::Left;
            case SDLK_RIGHT : return gui::Key::Right;
            case SDLK_UP : return gui::Key::Up;
            case SDLK_DOWN : return gui::Key::Down;
            case SDLK_SPACE : return gui::Key::Space;
            case SDLK_RETURN : return gui::Key::Return;
            case SDLK_ESCAPE : return gui::Key::Escape;
            default: return gui::Key::Other;
        }
    }
}

namespace cnts = constants;
namespace gui
{
    GameEngine::GameEngine()
    {
        SDL_Init(SDL_INIT_VIDEO);
        win = SDL_CreateWindow("Tetris Homemade", cnts::gScreenWidth, cnts::gScreenHeight, 0);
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

    void GameEngine::drawRect(const Rect& rect, Color color)
    {
        SDL_SetRenderDrawColor(ren, color.r, color.g, color.b, color.a);
        SDL_FRect frect { rect.x, rect.y, rect.w, rect.h };
        SDL_RenderFillRect(ren, &frect);
    }
                
    void GameEngine::run()
    {
        const Uint64 frameTime = 1000 / 60; 
        bool running = true;
        while(running)
        {
            Uint64 frameStart = SDL_GetTicks();

            SDL_Event event;
            while(SDL_PollEvent(&event))
            {
                switch(event.type)
                {
                    case SDL_EVENT_QUIT:
                        running = false;
                        break;
                    case SDL_EVENT_KEY_DOWN:
                        for (CompPtr comp : comps)
                        {
                            comp->keyDown(toKey(event.key.key));
                        }
                        break;
                    case SDL_EVENT_KEY_UP:
                        for (CompPtr comp : comps)
                        {
                            comp->keyUp(toKey(event.key.key));
                        }
                        break;
                }
            }

            //Tick
            for (CompPtr c : comps)
            {
                c->tick(*this);
            }

            //Rita
            SDL_SetRenderDrawColor(ren, 30, 30, 30, 255);
            SDL_RenderClear(ren);
            for (CompPtr c : comps)
            {
                c->draw(*this);   
            }
            SDL_RenderPresent(ren);

            //FPS begränsning
            Uint64 elapsedTime = SDL_GetTicks() - frameStart;
            if (elapsedTime < frameTime)
            {
                SDL_Delay(static_cast<Uint32>(frameTime - elapsedTime));
            }
        }
    }
}
