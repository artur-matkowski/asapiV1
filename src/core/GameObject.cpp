#include "GameObject.hpp"

#include "../../C-Logger/inc/LOG.hpp"

GameObject::GameObject(string _name)
	:name(_name)
	,Parent(0)
{
	//LOG_DEBUG("created GO: %s", getPath().c_str());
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
	if(component->ComponentTypeID() == MESH)
	{
		mesh = component;
	}
	else if(component->ComponentTypeID() == TEXTURE)
	{
		texture = component;
	}
	else if(component->ComponentTypeID() == COLIDER)
	{
		colider = component;
	}
	else if(component->ComponentTypeID() == MATERIAL)
	{
		mat = (MaterialBase*)component;
	}

	Components.push_back(component);
}

ComponentBase* GameObject::GetComponent(ComponentType t)
{
	ComponentBase* ret = 0;

	for(int i=0; i<Components.size(); ++i)
	{
		if(Components[i]->ComponentTypeID() == t)
		{
			ret = Components[i];
			break;
		}
	}

	return ret;
}


void GameObject::SetParent(GameObject * _Parent)
{
	if(Parent==0)
	{
		Parent = _Parent;
		LOG_DEBUG("setting parent GO: %s", getPath().c_str());
	}
}

void GameObject::glRecursiveTransform()
{
	if(Parent!=0)
	{
		Parent->glRecursiveTransform();
	}

	glTranslatef(transform.Position().x, transform.Position().y, 0.0); 
	glTranslatef(pivot.Position().x, pivot.Position().y, 0.0); 
	glRotatef(transform.Rotation().z, 0.0f, 0.0f, 1.0f);
	glTranslatef(-pivot.Position().x, -pivot.Position().y, 0.0); 

}

void GameObject::AddChild(GameObject * child)
{
	Children.push_back(child);	
	child->SetParent(this);
}
GameObject* GameObject::GetChild(int i)
{
	return Children[i];
}
int GameObject::GetChildCount()
{
	return Children.size();
}

void GameObject::Update(float deltaTime)
{
	for(int i=0; i<Children.size(); ++i)
	{
		Children[i]->Update(deltaTime);
	}

	for(int i=0; i<Components.size(); ++i)
	{
		Components[i]->Update(deltaTime);
	}
}

void GameObject::Init()
{
	for(int i=0; i<Components.size(); ++i)
	{
		Components[i]->Init(*this);
	}

	for(int i=0; i<Children.size(); ++i)
	{
		Children[i]->Init();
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