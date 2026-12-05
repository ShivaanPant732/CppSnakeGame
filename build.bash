#!/bin/bash
# Usage: ./build.bash snake.cpp
set -e
RAYLIB="$(brew --prefix raylib)"
clang++ -std=c++17 "${1:-snake.cpp}" -o main \
  -I"$RAYLIB/include" -L"$RAYLIB/lib" -lraylib \
  -framework OpenGL \
  -framework IOKit \
  -framework Cocoa \
  -framework CoreVideo
