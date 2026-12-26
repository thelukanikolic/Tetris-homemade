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
            virtual void tick(GameEngine& eng) {}
            virtual void keyDown(Key k) {}
            virtual void keyUp(Key k) {}
            void setPos(float x, float y) { rect.x = x; rect.y = y; }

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