#!/bin/sh
cd `realpath "${0%/*}"`;
if [ `uname` = "Darwin" ]; then
  clang++ libmode.cpp -shared -arch x86_64 -arch arm64 -framework Cocoa -o libmode.dylib;
elif [ `uname` = "Linux" ]; then
  g++ libmode.cpp $(pkg-config --cflags --libs dbus-1) -shared -static-libgcc -static-libstdc++ -o libmode.so;
fi;
