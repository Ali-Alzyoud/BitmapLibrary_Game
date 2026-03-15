#ifdef __EMSCRIPTEN__
    #include <emscripten.h>
    #include <emscripten/bind.h>
    #include <emscripten/val.h>
#endif
#include <stdint.h>
#include "Pixel.h"


#ifndef BITMAP_H
#define BITMAP_H

#define PIXEL_SIZE 4
typedef unsigned int UINT;
typedef unsigned char BYTE;

enum BITMAP_RESIZE_OPTION {
    RESIZE_OPTION_NEAREST_NEIGHBOR = 0,
    // BILINEAR,
    // BICUBIC, 
};


class BitmapBuffer
{
public:
    BitmapBuffer(UINT width, UINT height);
    BitmapBuffer(UINT width, UINT height, Pixel pixel);
    UINT getWidth() const;
    UINT getHeight() const;
    BYTE *getBuffer();
    BitmapBuffer* resize(UINT width, UINT height, BITMAP_RESIZE_OPTION option);
    void flipVertical();
    BitmapBuffer* clone();
    const UINT getBufferSize() const;
    Pixel getPixel(UINT x, UINT y) const;
    void setPixel(UINT x, UINT y, Pixel pixel, UINT width = 1);
    // Pixel* getRow(UINT y) const;
    // void setRow(UINT y, Pixel* row);
    UINT getDataIndex(UINT x, UINT y) const;

private:
    UINT _width;
    UINT _height;
    BYTE *_data;
    UINT _dataSize;
};

#endif //#ifndef BITMAP_H