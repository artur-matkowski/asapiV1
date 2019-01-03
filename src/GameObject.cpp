#include "GameObject.hpp"

GameObject::GameObject()
{

}

GameObject::~GameObject()
{

}


void GameObject::AddComponent(ComponentBase * component)
{
	if(component->ComponentTypeID() == MESH || component->ComponentTypeID() == MESH2D)
	{
		printf("mesh komponent%d\n", component->ComponentTypeID() );
		mesh = component;
	}
	//else
	{
		Components.push_back(component);
	}
}