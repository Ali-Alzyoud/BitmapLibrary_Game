#include <fstream>
#include <iostream>
#include <cmath>
#include "Pixel.h"
using namespace std;

const Pixel Pixel::RED = Pixel(0xff, 0, 0);
const Pixel Pixel::GREEN = Pixel(0, 0xff, 0);
const Pixel Pixel::TRANSPARENT = Pixel(0, 0, 0, 0);
const Pixel Pixel::BLUE = Pixel(0, 0, 0xff);
const Pixel Pixel::BLACK = Pixel(0, 0, 0);
const Pixel Pixel::WHITE = Pixel(0xff, 0xff, 0xff);
const Pixel Pixel::YELLOW = Pixel(0xff, 0xff, 0);
const Pixel Pixel::GRAY = Pixel(0x80, 0x80, 0x80);
const Pixel Pixel::DARKGRAY = Pixel(0x40, 0x40, 0x40);
const Pixel Pixel::GOLD = Pixel(0xff, 0xd7, 0x00);
const Pixel Pixel::SKYBLUE = Pixel(0x87, 0xce, 0xff);

Pixel::Pixel(BYTE red, BYTE green, BYTE blue)
{
  r = red;
  g = green;
  b = blue;
  a = 0xff;
}
Pixel::Pixel(BYTE red, BYTE green, BYTE blue, BYTE alpha)
{
  r = red;
  g = green;
  b = blue;
  a = alpha;
}
Pixel::Pixel()
{
  r = 0;
  g = 0;
  b = 0;
  a = 0xff;
}

Pixel Pixel::operator/(const int num)
{
  Pixel p;
  p.a = this->a;
  p.r = this->r / num;
  p.g = this->g / num;
  p.b = this->b / num;

  return p;
}

uint32_t Pixel::To32()
{
  // return (uint32_t)r << 24 | (uint32_t)g << 16 | (uint32_t)b << 8 | a;
  return (uint32_t)a << 24 | (uint32_t)b << 16 | (uint32_t)g << 8 | r;
}
