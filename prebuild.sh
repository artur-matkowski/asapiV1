#!/bin/bash
cd $(dirname $0)


mkdir -p Logs 

mkdir -p build 
mkdir -p build/rel
mkdir -p build/rel/obj
mkdir -p build/dbg
mkdir -p build/dbg/obj

ln -s ../../assets/ build/dbg/assets
ln -s ../../assets/ build/rel/assets

if [ $1 = "--only-folders" ]; then
	for i in modules/*
	do
		cp -r ./$i/build/rel/obj/ ./build/rel/
		cp -r ./$i/build/dbg/obj/ ./build/dbg/
	done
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

mkdir -p ExternalLibs/libjpeg-turbo/build
cd ExternalLibs/libjpeg-turbo/build
cmake -G"Unix Makefiles"  ../
make
cd ../../../

#Image/prebuild.sh
#make -C Image

exit $?