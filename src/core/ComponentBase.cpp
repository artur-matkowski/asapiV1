#include "ComponentBase.hpp"
#include "GameObject.hpp"


string ComponentBase::getGoName()
{
	return go != 0 ? go->getName() : "nullPtr";
}

string ComponentBase::getGoPath()
{
	return go != 0 ? go->getPath() : "nullPtr";
}

GameObject& ComponentBase::GetGameObject()
{
	return *go;
}