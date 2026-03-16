#include <fstream>
#include <iostream>
#include <cmath>
#include "Bitmap.h"
using namespace std;

BitmapBuffer::BitmapBuffer(unsigned int width, unsigned int height)
{
    _dataSize = width * height * PIXEL_SIZE;
    _width = width;
    _height = height;
    _data = (unsigned char *)malloc(_dataSize);
    memset(_data, 0xff, _dataSize);
}

BitmapBuffer::BitmapBuffer(unsigned int width, unsigned int height, Pixel color)
{
    _dataSize = width * height * PIXEL_SIZE;
    _width = width;
    _height = height;
    _data = (unsigned char *)malloc(_dataSize);

    // uint32_t *p32 = (uint32_t *)_data;
    // for (size_t i = 0; i < width * height; i++)
    // {
    //     p32[i] = color.To32();
    // }

     for (UINT y = 0; y < this->_height; y++)
    {
        for (UINT x = 0; x < this->_width; x++)
        {
            this->setPixel(x, y, color);
        }
    }
}

UINT BitmapBuffer::getWidth() const
{
    return this->_width;
}

UINT BitmapBuffer::getHeight() const
{
    return this->_height;
}

BYTE *BitmapBuffer::getBuffer(){
    return this->_data;
}

const UINT BitmapBuffer::getBufferSize() const{
    return this->_dataSize;
}

BitmapBuffer* BitmapBuffer::clone(){
    BitmapBuffer * cloneImage = new BitmapBuffer(this->_width, this->_height);
    memcpy(cloneImage->getBuffer(), this->getBuffer(), this->getBufferSize());
    return cloneImage;
}

void BitmapBuffer::flipVertical(){
    for (UINT y = 0; y < this->_height/2; y++)
    {
        for (UINT x = 0; x < this->_width; x++)
        {
            Pixel pixel1 = this->getPixel(x,y);
            Pixel pixel2 = this->getPixel(x,this->_height - y - 1);
            this->setPixel(x, this->_height - y - 1, pixel1);
            this->setPixel(x, y, pixel2);
        }
    }
}

BitmapBuffer* BitmapBuffer::resize(UINT width, UINT height, BITMAP_RESIZE_OPTION option){
    if(option == RESIZE_OPTION_NEAREST_NEIGHBOR){

        BitmapBuffer * resizeImage = new BitmapBuffer(width, height);

        double x_ratio = this->_width / (double)width;
        double y_ratio = this->_height / (double)height;
        UINT px, py ;
        for (UINT i = 0; i < height; i++)
        {
            for (UINT j = 0; j < width; j++)
            {
                px = (UINT)floor(j * x_ratio);
                py = (UINT)floor(i * y_ratio);
                resizeImage->setPixel(j,i, this->getPixel(px, py));
            }
        }
        return resizeImage;
    }
}

UINT BitmapBuffer::getDataIndex(UINT x, UINT y) const{
   return (y * this->_width * PIXEL_SIZE + x * PIXEL_SIZE);
}

Pixel BitmapBuffer::getPixel(UINT x, UINT y) const
{
    Pixel pixel;
    if (x >= this->_width || y >= this->_height) return pixel;

    UINT index = this->getDataIndex(x,y);
    pixel.r = _data[index];
    pixel.g = _data[index+1];
    pixel.b = _data[index+2];
    pixel.a = _data[index+3];

    return pixel;
}

void BitmapBuffer::setPixel(UINT x, UINT y, Pixel pixel, UINT width){
    if (x >= this->_width || y >= this->_height) return;

    UINT index = this->getDataIndex(x,y);

    if(width == 1){
        _data[index] = pixel.r;
        _data[index+1] = pixel.g;
        _data[index+2] = pixel.b;
        _data[index+3] = pixel.a;
    }
    else{
        int start = -(int)(width / 2);
        int end = start + width;
        for (int i = start; i < end; i++)
        for (int j = start; j < end; j++)
        {
            if (
                (x + i) >= 0 &&
                (x + i) < this->_width &&
                (y + j) >= 0 &&
                (y + j) < this->_height
               )
            {
                index = this->getDataIndex(x + i, y + j);
                _data[index] = pixel.r;
                _data[index + 1] = pixel.g;
                _data[index + 2] = pixel.b;
                _data[index + 3] = pixel.a;
            }
        }
    }
}
