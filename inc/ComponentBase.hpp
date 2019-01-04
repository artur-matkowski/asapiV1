#ifndef _H_COMPONENTBASE
#define _H_COMPONENTBASE

enum ComponentType {CAMERA, MESH, MESH2D, TEXTURE};

class ComponentBase
{
public:
	virtual ComponentType ComponentTypeID() = 0;
};

#endif