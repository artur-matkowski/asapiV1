#!/bin/bash

mkdir -p obj
mkdir -p ExternalLibs/libjpeg-turbo/build

cd ExternalLibs/libjpeg-turbo/build
cmake -G"Unix Makefiles"  ../
make

cd ../../../

Image/prebuild.sh
make -C Image

make