#include "GameObject.hpp"

GameObject::GameObject()
{

}

GameObject::~GameObject()
{

}


void GameObject::AddComponent(ComponentBase * component)
{
	Components.push_back(component);
}