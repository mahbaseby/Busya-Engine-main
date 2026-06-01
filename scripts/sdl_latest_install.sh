#!/bin/bash

export PATH=$PATH:/usr/local/sbin:/usr/sbin:/sbin

sudo apt-get install build-essential git make \
pkg-config cmake ninja-build gnome-desktop-testing libasound2-dev libpulse-dev \
libaudio-dev libjack-dev libsndio-dev libx11-dev libxext-dev \
libxrandr-dev libxcursor-dev libxfixes-dev libxi-dev libxss-dev libxtst-dev \
libxkbcommon-dev libdrm-dev libgbm-dev libgl1-mesa-dev libgles2-mesa-dev \
libegl1-mesa-dev libdbus-1-dev libibus-1.0-dev libudev-dev

mkdir -p ./deps/SDL3_build

git clone https://github.com/libsdl-org/SDL ./deps/SDL3_build
cd ./deps/SDL3_build

cmake -S . -B ./deps/SDL3_build/
cmake --build ./deps/SDL3_build/ 
sudo cmake --install ./deps/SDL3_build/ --prefix /usr/local

ldconfig -n /usr/local/libSDL3.so
sudo ldconfig
