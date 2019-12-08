#!/bin/bash


if [ $1 = "dbg" ]; then
	./build/dbg/*.out
elif [ $1 = "rel" ]; then
	./build/rel/*.out
else
	echo "Please specfy to test rel or dbg"
fi