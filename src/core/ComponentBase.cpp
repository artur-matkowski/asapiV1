#include "ComponentBase.hpp"
#include "GameObject.hpp"
#include "OgleSystems.hpp"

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

void ComponentBase::OnAttachInternal(GameObject & _go) 
{ 
	go = &_go;
	OnAttach();

	OGLESYSTEMS::AwakableComponents.push_back(this);
}


void ComponentBase::OnAwakeInternal(float deltaTime)
{
	OnAwake(deltaTime);

	OGLESYSTEMS::UpdatableComponents.push_back(this);
}