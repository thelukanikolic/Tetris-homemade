#include "GameEngine.h"

class Box : public gui::GameComponent
{
    public:
        static gui::CompPtr make(float x, float y, float w, float h)
        {
            return gui::CompPtr(new Box(x, y, w, h));
        }

        void tick(gui::GameEngine& eng) override
        {
            setPos(getRect().x + dx, getRect().y + dy);
        }

        void draw(gui::GameEngine& eng) const override
        {
            eng.drawRect(getRect(), gui::Color{ 255, 0, 0 });
        }

        void keyDown(gui::Key k) override
        {
            if (k == gui::Key::Left) dx = -3;
            if (k == gui::Key::Right) dx = 3;
            if (k == gui::Key::Up) dx = -3;
            if (k == gui::Key::Down) dx = 3;
        }

        void keyUp(gui::Key k) override
        {
            if (k == gui::Key::Left || k == gui::Key::Right) dx = 0;
            if (k == gui::Key::Up || k == gui::Key::Down) dy = 0;
        }

    protected:
        Box(float x, float y, float w, float h) : GameComponent(x, y, w, h) {}

    private:
        float dx = 0;
        float dy = 0;

};

int main()
{
    gui::GameEngine game;
    game.add(Box::make(100, 100, 50, 50));
    game.run();
}