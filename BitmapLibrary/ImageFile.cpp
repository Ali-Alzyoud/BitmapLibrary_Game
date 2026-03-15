#include <fstream>
#include <iostream>
#include <cmath>
#include "ImageFile.h"
#include <csignal>
#include <stdlib.h>
#include <sstream>
using namespace std;

void ImageFile::save(BitmapBuffer *bmp, std::string path, PPM_TYPE type){
    std::ofstream file(path,  std::ios_base::out | std::ios_base::binary);
    if(type == PPM_TYPE_P6){
        file<<"P6"<<'\n';
    }
    else if(type == PPM_TYPE_P3){
        file<<"P3"<<'\n';
    }
    file<<bmp->getWidth()<<" "<<bmp->getHeight()<<'\n';
    file<<255<<'\n';
    if(type == PPM_TYPE_P6){
        int width = bmp->getWidth();
        int height = bmp->getHeight();
        UINT datasize = bmp->getWidth() * bmp->getHeight() * 3;
        BYTE *pData = new BYTE[datasize];

        for (UINT h = 0; h < bmp->getHeight(); h++)
        {
            for (UINT w = 0; w < bmp->getWidth(); w++)
            {
                Pixel p = bmp->getPixel(w, h);
                int location = (w+h*width) * 3;
                pData[location + 0] = p.r;
                pData[location + 1] = p.g;
                pData[location + 2] = p.b;
                bmp->setPixel(w,h,p);
            }
        }

       file.write((char *)pData, datasize);
       delete[] pData;
    }
    else if(type == PPM_TYPE_P3){
       Pixel pixel;
        for (UINT h = 0; h < bmp->getHeight(); h++)
        {
            for (UINT w = 0; w < bmp->getWidth(); w++)
            {
                pixel = bmp->getPixel(w,h);
                file<<(int)pixel.r<<" "<<(int)pixel.g<<" "<<(int)pixel.b<<'\n';
            }
        }
    }
    file.close();
}

BitmapBuffer* ImageFile::load(std::string path){
    std::ifstream file(path, std::ios_base::binary);

    //read p3 p6
    std::string type;
    std::string comment;
    UINT width;
    UINT height;
    UINT pixel_size;
    PPM_TYPE ppmType = PPM_TYPE::PPM_TYPE_NONE;

    file>>type;
     if(type == "P3"|| type == "p3")
    {
        ppmType = PPM_TYPE::PPM_TYPE_P3;
    }
    else if(type == "P6" || type == "p6")
    {
        ppmType = PPM_TYPE::PPM_TYPE_P6;
    }

    //Incase of not supported file
    if(ppmType == PPM_TYPE::PPM_TYPE_NONE){
        return NULL;
    }

    if(file.peek() == '#'){
        //Skip comments
        file>>comment;
    }

    file>>width>>height>>pixel_size;
    file.ignore();

    UINT datasize = width * height * 3;
    BitmapBuffer *bmp = new BitmapBuffer(width, height);
    if(ppmType == PPM_TYPE_P6){
        char *pData = new char[datasize];
        file.read(pData, datasize);
        for (UINT h = 0; h < height; h++)
        {
            for (UINT w = 0; w < width; w++)
            {
                Pixel p;
                int location = (w+h*width) * 3;
                p.r = pData[location + 0];
                p.g = pData[location + 1];
                p.b = pData[location + 2];
                bmp->setPixel(w,h,p);
            }
        }
        delete[] pData;
    }
    else if (ppmType == PPM_TYPE_P3){
        Pixel pixel;
        for (UINT h = 0; h < height; h++)
        {
            for (UINT w = 0; w < width; w++)
            {
                file>>pixel.r>>pixel.g>>pixel.b;
                bmp->setPixel(w,h,pixel);
            }
        }
    }

    file.close();
    return bmp;
}

BitmapBuffer* ImageFile::loadFromBytes(uintptr_t ptr, int size){
    std::cout << "loadFromBytes size: " << size << std::endl;
    std::string data(reinterpret_cast<char*>(ptr), size);
    return ImageFile::loadFromData(data);
}

BitmapBuffer* ImageFile::loadFromData(std::string data) {
    std::istringstream file(data);

    std::string type;
    std::string comment;
    UINT width;
    UINT height;
    UINT pixel_size;
    PPM_TYPE ppmType = PPM_TYPE::PPM_TYPE_NONE;

    file >> type;
    if(type == "P3" || type == "p3") {
        ppmType = PPM_TYPE::PPM_TYPE_P3;
    }
    else if(type == "P6" || type == "p6") {
        ppmType = PPM_TYPE::PPM_TYPE_P6;
    }

    if(ppmType == PPM_TYPE::PPM_TYPE_NONE) {
        return NULL;
    }

    if(file.peek() == '#') {
        file >> comment;
    }

    file >> width >> height >> pixel_size;

    UINT datasize = width * height * 3;

    BitmapBuffer *bmp = new BitmapBuffer(width, height);

    if(ppmType == PPM_TYPE_P6) {
        BYTE *pData = new BYTE[datasize];
        file.read((char *)pData, datasize);
        for (UINT h = 0; h < height; h++) {
            for (UINT w = 0; w < width; w++) {
                Pixel p;
                p.b = pData[(w + h * width) * 3 + 0];
                p.g = pData[(w + h * width) * 3 + 1];
                p.r = pData[(w + h * width) * 3 + 2];
                bmp->setPixel(w, h, p);
            }
        }
        delete[] pData;
    }
    else if(ppmType == PPM_TYPE_P3) {
        Pixel pixel;
        for (UINT h = 0; h < height; h++) {
            for (UINT w = 0; w < width; w++) {
                file >> pixel.r >> pixel.g >> pixel.b;
                bmp->setPixel(w, h, pixel);
            }
        }
    }

    return bmp;
}
