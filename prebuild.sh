#!/bin/bash
cd $(dirname $0)


mkdir -p Logs 

mkdir -p build 
mkdir -p build/rel
mkdir -p build/rel/obj
mkdir -p build/rel/lib
mkdir -p build/dbg
mkdir -p build/dbg/obj
mkdir -p build/dbg/lib

ln -s ../../assets/ build/dbg/assets
ln -s ../../assets/ build/rel/assets

if [ $1 = "--only-folders" ]; then
	for i in modules/*
	do
		cp -r ./$i/build/rel/obj/ ./build/rel/
		cp -r ./$i/build/dbg/obj/ ./build/dbg/
	done
	cp ./libs/libjpeg-turbo/build/libturbojpeg.a ./build/rel/lib/libturbojpeg.a
	cp ./libs/libjpeg-turbo/build/libturbojpeg.a ./build/dbg/lib/libturbojpeg.a
	exit 0
fi

for i in modules/*
do
	echo -e "\e[32mWorking on $i file...\e[0m"
	./$i/prebuild.sh
	make -C $i debug
	make -C $i release
	cp -r ./$i/build/rel/obj/ ./build/rel/
	cp -r ./$i/build/dbg/obj/ ./build/dbg/
done



echo -e "\e[32mWorking on libjpeg-turbo file...\e[0m"

mkdir -p libs/libjpeg-turbo/build
cd libs/libjpeg-turbo/build
cmake -G"Unix Makefiles"  ../
make
cd ../../../
cp ./libs/libjpeg-turbo/build/libturbojpeg.a ./build/rel/lib/libturbojpeg.a
cp ./libs/libjpeg-turbo/build/libturbojpeg.a ./build/dbg/lib/libturbojpeg.a

#Image/prebuild.sh
#make -C Image

exit $?