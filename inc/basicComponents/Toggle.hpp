#ifndef H_TOGGLE
#define H_TOGGLE
#include "GameObject.hpp"
#include "morph.hpp"

class Toggle: public ComponentBase
{
	Morph morpher4on, morpher4off;
	bool isOn = true;
public:
	ComponentType ComponentTypeID()
	{
		return TOGGLE;
	}

	void Init(GameObject &);

	void Update(GameObject &, float deltaTime);
};

#endif