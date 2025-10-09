#!/bin/bash

g++ \
-std=c++23 \
src/*.cpp src/layers/*.cpp third-party/src/* \
-I include -I third-party/include \
-L third-party/lib-mac \
-l glfw3 -framework OpenGL -framework Cocoa -framework IOKit -framework CoreVideo \
-l nfd -framework UniformTypeIdentifiers
