#!/bin/bash

export PATH=$PATH:/usr/local/sbin:/usr/sbin:/sbin

sudo apt-get install cmake git build-essential libasound2-dev libpulse-dev -y

mkdir -p ./deps/SDL_mixer_build/build

git clone https://github.com/libsdl-org/SDL_mixer ./deps/SDL_mixer_build
cd ./deps/SDL_mixer_build

cmake -S . -B ./deps/SDL_mixer_build/build
cmake --build ./deps/SDL_mixer_build/build 
sudo cmake --install ./deps/SDL_mixer_build/build --prefix /usr/local

ldconfig -n /usr/local/libSDL_mixer.so
sudo ldconfig
