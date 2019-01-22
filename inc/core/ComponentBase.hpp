#ifndef _H_COMPONENTBASE
#define _H_COMPONENTBASE

enum ComponentType {CAMERA, MESH, TOGGLE, TEXTURE, GAUGE, MORPH, COLIDER};

class GameObject;

class ComponentBase
{
public:
	virtual ComponentType ComponentTypeID() = 0;

	virtual void Init(GameObject &){};
	virtual void Update(GameObject &, float deltaTime){};
};


float lerp(float a, float b, float part);


#endif