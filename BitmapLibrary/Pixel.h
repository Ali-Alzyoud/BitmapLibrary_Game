#ifdef __EMSCRIPTEN__
    #include <emscripten.h>
    #include <emscripten/bind.h>
    #include <emscripten/val.h>
#endif
#include <stdint.h>


#ifndef PIXEL_H
#define PIXEL_H

#define PIXEL_SIZE 4
typedef unsigned int UINT;
typedef unsigned char BYTE;

class Pixel
{
    public :BYTE r, g, b, a;
    Pixel(BYTE red, BYTE green, BYTE blue);
    Pixel(BYTE red, BYTE green, BYTE blue, BYTE alpha);
    Pixel();
    Pixel operator/(const int);
    static const Pixel RED;
    static const Pixel GREEN;
    static const Pixel TRANSPARENT;
    static const Pixel BLUE;
    static const Pixel BLACK;
    static const Pixel YELLOW;
    static const Pixel WHITE;
    static const Pixel GRAY;
    static const Pixel DARKGRAY;
    static const Pixel GOLD;
    static const Pixel SKYBLUE;
    uint32_t To32();
};

#endif //#ifndef PIXEL_H
