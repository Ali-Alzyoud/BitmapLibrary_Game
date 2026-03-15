#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#include <emscripten/bind.h>
#endif
#include "Bitmap.h"
#include "Renderer.h"
#include "ImageFile.h"
#include <cmath>
#include <iostream>

#include "../GameEngine/world.h"

int main()
{
    World * WorldInstance = new World(22, 12);
    BitmapBuffer *pImg = WorldInstance->drawScene(-1, 0, 0, 0.66);

    ImageFile::save(pImg, "frame.ppm", PPM_TYPE::PPM_TYPE_P6);
    return 0;
}