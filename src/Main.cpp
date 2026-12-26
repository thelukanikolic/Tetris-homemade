#include "GameEngine.h"

class Box : public gui::GameComponent
{
    public:
        static gui::CompPtr make(float x, float y, float w, float h)
        {
            return gui::CompPtr(new Box(x, y, w, h));
        }

        void draw(gui::GameEngine& eng) const override
        {
            eng.drawRect(getRect(), gui::Color{ 255, 0, 0 });
        }

    protected:
        Box(float x, float y, float w, float h) : GameComponent(w, y, w, h) {}

};

int main()
{
    gui::GameEngine game;
    game.add(Box::make(100, 100, 50, 50));
    game.run();
}