#ifdef __EMSCRIPTEN__
#include "Pixel.h"
#include "Bitmap.h"
#include "Renderer.h"
#include "ImageFile.h"
#include "../GameEngine/world.h"
#include <emscripten/bind.h>

EMSCRIPTEN_BINDINGS(bitmap_buffer)
{
  using namespace emscripten;

  enum_<BITMAP_RESIZE_OPTION>("BITMAP_RESIZE_OPTION")
        .value("NEAREST_NEIGHBOR", RESIZE_OPTION_NEAREST_NEIGHBOR);

  class_<BitmapBuffer>("BitmapBuffer")
      // Constructors
      .constructor<UINT, UINT>()
      .constructor<UINT, UINT, Pixel>()

      // Getters
      .function("getWidth", &BitmapBuffer::getWidth)
      .function("getHeight", &BitmapBuffer::getHeight)
      .function("getBufferSize", &BitmapBuffer::getBufferSize)
      .function("getDataIndex", &BitmapBuffer::getDataIndex)

      // Pixel access
      .function("getPixel", &BitmapBuffer::getPixel)
      .function("setPixel", optional_override([](BitmapBuffer &self, UINT x, UINT y, Pixel pixel)
                                              { self.setPixel(x, y, pixel); }))
      .function("setPixelWithWidth", optional_override([](BitmapBuffer &self, UINT x, UINT y, Pixel pixel, UINT width)
                                                       { self.setPixel(x, y, pixel, width); }))

      // Buffer access — returns a Uint8Array view into the WASM memory
      .function("getBuffer", optional_override([](BitmapBuffer &self)
                                               { return val(typed_memory_view(self.getBufferSize(), self.getBuffer())); }))

      // These return raw pointers — wrap in allow_raw_pointers
      .function("resize", optional_override([](BitmapBuffer &self, UINT width, UINT height, BITMAP_RESIZE_OPTION option)
                                            { return self.resize(width, height, option); }),
                allow_raw_pointers())
      .function("clone", optional_override([](BitmapBuffer &self)
                                           { return self.clone(); }),
                allow_raw_pointers())
      .function("clone", &BitmapBuffer::clone, allow_raw_pointers())
      .function("flipVertical", &BitmapBuffer::flipVertical, allow_raw_pointers());

  class_<Pixel>("Pixel")
      // Constructors
      .constructor<>()
      .constructor<BYTE, BYTE, BYTE>()
      .constructor<BYTE, BYTE, BYTE, BYTE>()

      // Properties
      .property("r", &Pixel::r)
      .property("g", &Pixel::g)
      .property("b", &Pixel::b)
      .property("a", &Pixel::a)

      // Methods
      .function("To32", &Pixel::To32)

      // Static color constants
      .class_property("RED", &Pixel::RED)
      .class_property("GREEN", &Pixel::GREEN)
      .class_property("TRANSPARENT", &Pixel::TRANSPARENT)
      .class_property("BLUE", &Pixel::BLUE)
      .class_property("BLACK", &Pixel::BLACK)
      .class_property("YELLOW", &Pixel::YELLOW)
      .class_property("WHITE", &Pixel::WHITE)
      .class_property("GRAY", &Pixel::GRAY)
      .class_property("DARKGRAY", &Pixel::DARKGRAY)
      .class_property("GOLD", &Pixel::GOLD)
      .class_property("SKYBLUE", &Pixel::SKYBLUE);

  class_<Renderer>("Renderer")
      .constructor(optional_override([](BitmapBuffer *buf)
                                     { return new Renderer(buf); }),
                   allow_raw_pointers())

      .function("setFillColor", &Renderer::setFillColor)
      .function("getFillColor", &Renderer::getFillColor)
      .function("setStrokeColor", &Renderer::setStrokeColor)
      .function("getStrokeColor", &Renderer::getStrokeColor)
      .function("setLineWidth", &Renderer::setLineWidth)
      .function("getLineWidth", &Renderer::getLineWidth)
      .function("fillRect", &Renderer::fillRect)
      .function("fillBitmap", &Renderer::fillBitmap, allow_raw_pointers())
      .function("drawBitmap", &Renderer::drawBitmap, allow_raw_pointers())
      .function("drawLine", &Renderer::drawLine)
      .function("drawCircle", &Renderer::drawCircle);

    enum_<PPM_TYPE>("PPM_TYPE")
        .value("NONE", PPM_TYPE_NONE)
        .value("P3", PPM_TYPE_P3)
        .value("P6", PPM_TYPE_P6)
        ;

    class_<ImageFile>("ImageFile")
        .class_function("save", &ImageFile::save, allow_raw_pointers())
        .class_function("load", &ImageFile::load, allow_raw_pointers())
        .class_function("loadFromData", &ImageFile::loadFromData, allow_raw_pointers())
        .class_function("loadFromBytes", &ImageFile::loadFromBytes, allow_raw_pointers())
        ;
    class_<World>("World")
        .constructor<double, double>()
        .function("drawScene", &World::drawScene, allow_raw_pointers())
        .function("drawMap", &World::drawMap, allow_raw_pointers())
        .function("move", &World::move)
        .function("getXPosition", &World::getXPosition)
        .function("getYPosition", &World::getYPosition);
}

#endif