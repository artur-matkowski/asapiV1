#include <iostream>
#include "Systems.hpp"

int main(int argc, char** argv)
{
	SystemsInitData initData;

	Systems::init(&initData);
	Systems::run();
	Systems::cleanUp();

	return 0;
}