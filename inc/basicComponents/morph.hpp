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

	void SetMorph0(Mesh &);
	void SetMorph1(Mesh &);
	void SetTargetMorph(Mesh *);
	void DoMorph(float part);
};



#endif