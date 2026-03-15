#!/bin/bash


echo "export default BitmapModule;" > esm-export.js;

emcc -g ./BitmapLibrary/*.cpp ./GameEngine/*.cpp \
  --exclude-file ./BitmapLibrary/main.cpp \
  --bind \
  -o Bitmap.js \
  -s INITIAL_MEMORY=67108864 \
  -s ALLOW_MEMORY_GROWTH=1 \
  -s MODULARIZE=1 \
  -s EXPORT_NAME="BitmapModule" \
  -s ENVIRONMENT='web' \
  -s EXPORTED_FUNCTIONS='["_malloc","_free"]' \
  -s EXPORTED_RUNTIME_METHODS='["HEAPU8"]' \
  --extern-post-js ./esm-export.js;


g++ ./BitmapLibrary/*.cpp  ./GameEngine/*.cpp  -o .//BitmapLibrary/myprogram;

# emcc  ./BitmapLibrary/*.cpp   -o hello.wasm --no-entry \
#   -s PURE_WASI   