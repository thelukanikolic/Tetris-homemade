#ifndef GAMECOMPONENT_H
#define GAMECOMPONENT_H

#include <memory>
#include "Types.h"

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
            const Rect& getRect() const { return rect; }

        protected:
            GameComponent(float x, float y, float w, float h);
        
        private:
            Rect rect;
    };

    typedef std::shared_ptr<GameComponent> CompPtr;
}

#endif