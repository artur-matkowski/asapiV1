#ifndef H_MOPRH
#define H_MOPRH
#include "GameObject.hpp"
#include "Mesh.hpp"

class Morph: public ComponentBase
{
	Mesh morph0;
	Mesh morph1;
	Mesh * target;

public:
	ComponentType ComponentTypeID()
	{
		return MORPH;
	}

	void Init(GameObject &);

	void Update(GameObject &, float deltaTime);
};



#endif