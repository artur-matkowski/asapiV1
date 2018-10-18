#ifndef _H_COMPONENTBASE
#define _H_COMPONENTBASE

enum ComponentType {CAMERA, MESH};

class ComponentBase
{
public:
	virtual ComponentType ComponentTypeID() = 0;
};

#endif