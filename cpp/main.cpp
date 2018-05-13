#include <iostream>
#include "Systems.hpp"

int main(int argc, char** argv)
{
	SystemsInitData initData;

	GameObject obj;
	GameObjetInitData objInitData;
	objInitData.transform = new Transform();

	Systems::init(&initData);
	Systems::run();
	Systems::cleanUp();

	return 0;
}