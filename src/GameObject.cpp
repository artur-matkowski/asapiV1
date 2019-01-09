#include "GameObject.hpp"

#define DEBUG
#include "../../C-Logger/inc/LOG.hpp"

GameObject::GameObject(string _name, GameObject * _Parent)
	:name(_name)
	,Parent(_Parent)
{
	if(Parent!=0)
	{
		Parent->AddChild(this);
	}

	LOG_DEBUG("created GO: %s", getPath().c_str());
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

void GameObject::Update()
{
	for(int i=0; i<Children.size(); ++i)
	{
		Children[i]->Update();
	}

	for(int i=0; i<Components.size(); ++i)
	{
		Components[i]->Update(*this);
	}
}

void GameObject::Init()
{
	for(int i=0; i<Children.size(); ++i)
	{
		Children[i]->Init();
	}

	for(int i=0; i<Components.size(); ++i)
	{
		Components[i]->Init(*this);
	}
}


string GameObject::getName()
{
	return name;
}
string GameObject::getPath()
{
	if(Parent!=0)
	{
		return string(Parent->getPath() + "/" + name);
	}
	else
	{
		return string("/" + name);
	}
}