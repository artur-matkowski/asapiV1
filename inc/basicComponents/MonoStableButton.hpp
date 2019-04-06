#ifndef H_MonoStableButton
#define H_MonoStableButton
#include "GameObject.hpp"
#include "Event.hpp"


class MonoStableButton: public ComponentBase
{

public:
	ComponentType ComponentTypeID()
	{
		return GENERALCOMPONENT;
	}

	void OnAttach(GameObject &);

	void Update(float deltaTime);


};

#endif
