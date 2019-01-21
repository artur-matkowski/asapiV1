#ifndef _H_COMPONENTBASE
#define _H_COMPONENTBASE

enum ComponentType {CAMERA, MESH, MESH2D, TEXTURE, TOGGLE, MORPH};

class GameObject;

class ComponentBase
{
public:
	virtual ComponentType ComponentTypeID() = 0;

	virtual void Init(GameObject &){};
	virtual void Update(GameObject &, float deltaTime){};
};

#endif