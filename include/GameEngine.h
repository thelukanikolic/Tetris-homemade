#ifndef GAMEENGINE_H
#define GAMEENGINE_H

#include <SDL3/SDL.h>

namespace gui
{
    class GameEngine
    {
        public:
            GameEngine();
            ~GameEngine();
        private:
            SDL_Window* win;
    };
    extern GameEngine eng;
}

#endif