#include "GameObject.hpp"

GameObject::GameObject(GameObject * _Parent)
	:Parent(_Parent)
{
	if(Parent!=0)
		Parent->AddChild(this);
}

GameObject::~GameObject()
{
	if(mesh!=0)
		delete mesh;

	if(texture!=0)
		delete texture;

	for(int i=0; i<Children.size(); i++)
		delete Children[i];
}


void GameObject::AddComponent(ComponentBase * component)
{
	if(component->ComponentTypeID() == MESH || component->ComponentTypeID() == MESH2D)
	{
		mesh = component;
	}
	else if(component->ComponentTypeID() == TEXTURE)
	{
		texture = component;
	}
	else
	{
		Components.push_back(component);
	}
}
void GameObject::AddChild(GameObject * child)
{
	Children.push_back(child);	
}
GameObject* GameObject::GetChild(int i)
{
	return Children[i];
}
int GameObject::GetChildCount()
{
	return Children.size();
}