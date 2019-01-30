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

	void Update(float deltaTime);

	void SetMorph0(const Mesh &);
	void SetMorph1(const Mesh &);
	void SetTargetMorph(Mesh *);
	void DoMorph(float part);
};



#endif