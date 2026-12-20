#!/bin/sh
cd "${0%/*}";
if [ `uname` = "Darwin" ]; then
  clang++ libmode.cpp -ObjC++ -shared -arch x86_64 -arch arm64 -framework AppKit -framework CoreFoundation -o libmode.dylib;
elif [ `uname` = "Linux" ]; then
  if [ `uname -i` = "x86_64" ]; then
    g++ libmode.cpp $(pkg-config --cflags --libs dbus-1) -shared -static-libgcc -static-libstdc++ -o libmode.so;
  elif [ `uname -i` = "amd64" ]; then
    g++ libmode.cpp $(pkg-config --cflags --libs dbus-1) -shared -static-libgcc -static-libstdc++ -o libmode.so;
  elif [ `uname -i` = "aarch64" ]; then
    g++ libmode.cpp $(pkg-config --cflags --libs dbus-1) -shared -static-libgcc -static-libstdc++ -o libmode_arm64.so;
  elif [ `uname -i` = "arm64" ]; then
    g++ libmode.cpp $(pkg-config --cflags --libs dbus-1) -shared -static-libgcc -static-libstdc++ -o libmode_arm64.so;
  elif [ `uname -i` = "armv7l" ]; then
    g++ libmode.cpp $(pkg-config --cflags --libs dbus-1) -shared -static-libgcc -static-libstdc++ -o libmode_arm.so;
  elif [ `uname -i` = "armhf" ]; then
    g++ libmode.cpp $(pkg-config --cflags --libs dbus-1) -shared -static-libgcc -static-libstdc++ -o libmode_arm.so;
  elif [ `uname -i` = "unknown" ]; then
    g++ libmode.cpp $(pkg-config --cflags --libs dbus-1) -shared -static-libgcc -static-libstdc++ -o libmode_arm.so;
  fi;
fi;
