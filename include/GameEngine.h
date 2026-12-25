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
            void drawRect(float x, float y, float w, float h, 
                unsigned char r, unsigned char g, unsigned char b);
            void run();

        private:
            SDL_Window* win;
            SDL_Renderer* ren;
            std::vector<CompPtr> comps;

    };
}

#endif