#ifdef __EMSCRIPTEN__
    #include <emscripten.h>
    #include <emscripten/bind.h>
    #include <emscripten/val.h>
#endif
#include "Bitmap.h"
#include <iostream>


#ifndef IMAGEFILE_H
#define IMAGEFILE_H

enum PPM_TYPE
{
    PPM_TYPE_NONE,
    PPM_TYPE_P3,
    PPM_TYPE_P6
};
class ImageFile
{
public:
    static void save(BitmapBuffer *bmp,std::string path, PPM_TYPE type);
    static BitmapBuffer * load(std::string path);
    static BitmapBuffer * loadFromData(std::string data);
    static BitmapBuffer * loadFromBytes(uintptr_t ptr, int size);
};

#endif //#ifndef IMAGEFILE_H