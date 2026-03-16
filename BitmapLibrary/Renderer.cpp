#include <fstream>
#include <iostream>
#include <cmath>
#include "Renderer.h"

Renderer::Renderer(BitmapBuffer* buffer){
    this->_buffer = buffer;
    this->_width = 1;
}

void Renderer::setLineWidth(UINT width)
{
    this->_width = width;
}

UINT Renderer::getLineWidth() const
{
    return this->_width;
}

void Renderer::setFillColor(Pixel color){
    this->_fillColor = color;
}

Pixel Renderer::getFillColor() const{
    return this->_fillColor;
}

void Renderer::setStrokeColor(Pixel color){
    this->_strokeColor = color;
}

Pixel Renderer::getStrokeColor() const{
    return this->_strokeColor;
}

void Renderer::fillRect(UINT x, UINT y, UINT width, UINT height)
{
    int index = 0;
    BYTE *data = this->_buffer->getBuffer();

    UINT xmin = x = std::min(x, this->_buffer->getWidth());
    UINT xmax = x = std::min(x + width, this->_buffer->getWidth());

    UINT ymin = x = std::min(y, this->_buffer->getHeight());
    UINT ymax = x = std::min(y + height, this->_buffer->getHeight());


    for (UINT h = ymin; h < ymax; h++)
    {
        for (UINT w = xmin; w < xmax; w++)
        {
            //ali.m replace with filling rows
            index = this->_buffer->getDataIndex(w,h);
            data[index] = this->_fillColor.r;
            data[index+1] = this->_fillColor.g;
            data[index+2] = this->_fillColor.b;
        }
    }
}

void Renderer::fillBitmap(BitmapBuffer *bmp, UINT x, UINT y){

    UINT xmin = std::min(x, this->_buffer->getWidth());
    UINT xmax = std::min(x + bmp->getWidth(), this->_buffer->getWidth());

    UINT ymin = std::min(y, this->_buffer->getHeight());
    UINT ymax = std::min(y + bmp->getHeight(), this->_buffer->getHeight());

    for (UINT h = ymin; h < ymax; h++)
    {
        for (UINT w = xmin; w < xmax; w++)
        {
            //ali.m replace with filling rows
            this->_buffer->setPixel(w, h, bmp->getPixel(w-xmin, h-ymin));
        }
    }
}


void Renderer::drawBitmap(BitmapBuffer *bmp, UINT x, UINT y) {
    UINT xmin = std::min(x, this->_buffer->getWidth());
    UINT xmax = std::min(x + bmp->getWidth(), this->_buffer->getWidth());

    UINT ymin = std::min(y, this->_buffer->getHeight());
    UINT ymax = std::min(y + bmp->getHeight(), this->_buffer->getHeight());

    for (UINT h = ymin; h < ymax; h++) {
        for (UINT w = xmin; w < xmax; w++) {
            Pixel pOriginal = this->_buffer->getPixel(w, h);
            Pixel pBitmap = bmp->getPixel(w - xmin, h - ymin);

            float alpha = (float)pBitmap.a / 255.0f;
            float alphaInverse = 1.0f - alpha;


            pOriginal.r = (int)fmax(fmin((pBitmap.r * alpha + pOriginal.r * alphaInverse), 255.0f), 0.0f);
            pOriginal.g = (int)fmax(fmin((pBitmap.g * alpha + pOriginal.g * alphaInverse), 255.0f), 0.0f);
            pOriginal.b = (int)fmax(fmin((pBitmap.b * alpha + pOriginal.b * alphaInverse), 255.0f), 0.0f);

            this->_buffer->setPixel(w, h, pOriginal);
        }
    }
}

void Renderer::drawLine(UINT x0, UINT y0, UINT x1, UINT y1)
{
    int dx = (int) std::abs((double)x1 - x0), sx = x0 < x1 ? 1 : -1;
    int dy = -(int) std::abs((double)y1 - y0), sy = y0 < y1 ? 1 : -1;
    int err = dx + dy, e2; /* error value e_xy */

    for (;;)
    { /* loop */
        this->_buffer->setPixel(x0, y0, this->_strokeColor, this->_width);
        if (x0 == x1 && y0 == y1)
            break;
        e2 = 2 * err;
        if (e2 >= dy)
        {
            err += dy;
            x0 += sx;
        } /* e_xy+e_x > 0 */
        if (e2 <= dx)
        {
            err += dx;
            y0 += sy;
        } /* e_xy+e_y < 0 */
    }
}


void Renderer::drawCircle(UINT cx, UINT cy, UINT radius)
{
  int error = -(int)radius;
  int x = radius;
  int y = 0;
 
  // The following while loop may altered to 'while (x > y)' for a
  // performance benefit, as long as a call to 'plot4points' follows
  // the body of the loop. This allows for the elimination of the
  // '(x != y') test in 'plot8points', providing a further benefit.
  //
  // For the sake of clarity, this is not shown here.
  while (x >= y)
  {
    plot8points (cx, cy, x, y);
    error += y;
    ++y;
    error += y;
    // The following test may be implemented in assembly language in
    // most machines by testing the carry flag after adding 'y' to
    // the value of 'error' in the previous step, since 'error'
    // nominally has a negative value.
    if (error >= 0)
    {
      --x;
      error -= x;
      error -= x;
    }
  }
}


void
Renderer::plot8points (int cx, int cy, int x, int y)
{
  plot4points (cx, cy, x, y);
  if (x != y) plot4points (cx, cy, y, x);
}
 
// The '(x != 0 && y != 0)' test in the last line of this function
// may be omitted for a performance benefit if the radius of the
// circle is known to be non-zero.
void
Renderer::plot4points (int cx, int cy, int x, int y)
{
  this->_buffer->setPixel (cx + x, cy + y, this->_strokeColor, this->_width);
  if (x != 0) this->_buffer->setPixel (cx - x, cy + y, this->_strokeColor, this->_width);
  if (y != 0) this->_buffer->setPixel (cx + x, cy - y, this->_strokeColor, this->_width);
  if (x != 0 && y != 0) this->_buffer->setPixel (cx - x, cy - y, this->_strokeColor, this->_width);
}
