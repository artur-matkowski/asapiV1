#include "ComponentBase.hpp"
#include "GameObject.hpp"


float lerp(float a, float b, float part)
{
	return (a * part + b * (1.0 - part));
}


string ComponentBase::getGoName()
{
	return go != 0 ? go->getName() : "nullPtr";
}

string ComponentBase::getGoPath()
{
	return go != 0 ? go->getPath() : "nullPtr";
}