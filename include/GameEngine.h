#ifndef GAMEENGINE_H
#define GAMEENGINE_H

#include <SDL3/SDL.h>
#include "GameComponent.h"
#include <vector>

namespace gui
{
    class GameEngine
    {
        public:
            GameEngine();
            ~GameEngine();
            SDL_Renderer* getRen() const { return ren; }
            void add(CompPtr c);
            void drawRect(const Rect& rect, Color color);
            void run();

        private:
            SDL_Window* win;
            SDL_Renderer* ren;
            std::vector<CompPtr> comps;

    };
}

#endif