#ifndef GAMEOBJECT
#define GAMEOBJECT
#include "Transform.hpp"

using namespace std;

class GameObject : public EntetyBase
{
	Transform* transform;

	list<GameObject> children;

public:
	GameObject();
};

#endif