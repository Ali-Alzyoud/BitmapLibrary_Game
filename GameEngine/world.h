
#ifdef __EMSCRIPTEN__
    #include <emscripten.h>
    #include <emscripten/bind.h>
    #include <emscripten/val.h>
#endif

#ifndef WORLD_H
#define WORLD_H

#define screenWidth 320
#define screenHeight 240
#include "../BitmapLibrary/Bitmap.h"
#include "../BitmapLibrary/Renderer.h"


class World
{
  public:
    World(double positionX, double positionY);
    BitmapBuffer *drawScene(double dirX, double dirY, double planeX, double planeY);
    BitmapBuffer *drawMap(double dirX, double dirY);
    void move(double dirX, double dirY, double moveSpeed);
    double getXPosition();
    double getYPosition();
  private:
    double positionX;
    double positionY;
    BitmapBuffer *pImg;
    Renderer *pRenderer;

    BitmapBuffer *pImgMap;
    Renderer *pRendererMap;

    // int **worldMap;
};
#endif
