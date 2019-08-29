#ifndef _H_COMPONENTBASE
#define _H_COMPONENTBASE
#include <string>

using std::string;

enum ComponentType {GENERALCOMPONENT, CAMERA, MESH, TOGGLE, TEXTURE, GAUGE, MORPH, COLIDER, 
	MATERIAL, SLIDER, SLIMAK, FLAME, SLIDERMENU, BISTABLEBUTTON, 
	ANIMATOR, componentsCount};

class GameObject;

class ComponentBase
{
protected:
	GameObject * go = 0;
public:
	virtual ComponentType ComponentTypeID() = 0;

	void OnAttachInternal(GameObject & _go);
	virtual void OnAttach(){};

	void OnAwakeInternal(float deltaTime) ;
	virtual void OnAwake(float deltaTime){};
	
	virtual void Update(float deltaTime){};

	string getGoName();
	string getGoPath();

	GameObject& GetGameObject();
};

template<class T>
class Component: public ComponentBase
{
public:
/*
	virtual void OnAwakeInternal(float deltaTime)
	{
		//LOG_DEBUG("RegisterUpdate",2);
		OnAwake(deltaTime);

		//if( (void*)&ComponentBase::Update != (void*)&T::Update)
		if( (void*)(this.*(&ComponentBase::Update)) != (void*)(&ComponentBase::Update) )
		{
			RegisterUpdate();
		}

	}*/
};



#endif