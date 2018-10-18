#ifndef _H_GAMEOBJECT
#define _H_GAMEOBJECT
#include "Transformation.hpp"
#include "MeshBuilder.hpp"


class GameObject
{
	Transformation transform;

public:
	GameObject();
	~GameObject();
};

#endif