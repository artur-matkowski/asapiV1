#ifndef H_TOGGLE
#define H_TOGGLE
#include "GameObject.hpp"
#include "morph.hpp"
#include "OGLE.hpp"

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

	void Update(float deltaTime);

	void Flip();

	static void OnMouseClicked(OGLESYSTEMS::EVENT::EVENTDATABASE * , void* );
};

#endif