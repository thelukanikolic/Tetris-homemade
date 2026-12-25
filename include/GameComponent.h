#ifndef GAMECOMPONENT_H
#define GAMECOMPONENT_H

#include <memory>

namespace gui
{
    class GameEngine;

    class GameComponent
    {
        public:
            virtual ~GameComponent() = default;
            virtual void draw(GameEngine& eng) const = 0;

            GameComponent(const GameComponent&) = delete;
            GameComponent& operator=(const GameComponent&) = delete;

        protected:
            GameComponent(float x, float y, float w, float h);
            float x, y, w, h; //add private and getters later this is just for a simple test to draw
    };

    typedef std::shared_ptr<GameComponent> CompPtr;
}

#endif