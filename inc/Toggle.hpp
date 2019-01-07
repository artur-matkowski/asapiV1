#ifndef H_Toggle
#define H_Toggle
#include "GameObject.hpp"

class Toggle: public ComponentBase
{
public:
	ComponentType ComponentTypeID()
	{
		return TOGGLE;
	}

	void Update(GameObject &);
};

#endif