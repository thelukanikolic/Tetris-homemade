#ifndef TYPES_H
#define TYPES_H

namespace gui
{

    struct Rect
    {
        float x, y, w, h;
    };

    struct Color
    {
        unsigned char r, g, b, a = 255;
    };

    enum class Key
    {
        Up, Down, Left, Right, Space, Return, Escape, Other 
    };

}

#endif