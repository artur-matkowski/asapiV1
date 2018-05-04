#include "GameObject.hpp"
#include "Systems.hpp"

GameObjetInitData::GameObjetInitData()
{
	this->transform = 0;
	this->meshData = 0;
	this->children = 0;
}

bool GameObject::init(ObjectInitDataBase * initData)
{
	GameObjetInitData & InitData = *(GameObjetInitData*)initData;
	
	this->transform = InitData.transform;
	this->meshData = InitData.meshData;

	if(InitData.children!=0)
	{
		int count = InitData.children->size();

		for (int i=0; i<count; ++i)
		{
			this->children.push_back((*InitData.children)[i]);
		}
	}
}

void GameObject::update(float deltaSec)
{

}

void GameObject::updatePhysics(float deltaSec)
{

}


void GameObject::render()
{
	Systems::getRendererSystem().DoTransform(transform);
	Systems::getRendererSystem().Render(meshData);

	int count = children.size();
	for (int i=0; i<count; ++i)
	{
		this->children[i]->render();
	}
	Systems::getRendererSystem().DeTransform(transform);

}

void GameObject::cleanUp()
{

}