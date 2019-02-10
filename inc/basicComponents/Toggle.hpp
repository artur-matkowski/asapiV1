#ifndef H_TOGGLE
#define H_TOGGLE
#include "GameObject.hpp"
#include "morph.hpp"
#include "OgleSystems.hpp"

class Toggle: public ComponentBase
{
protected:
	Morph morpher4on, morpher4off;
	bool isOn = true, isMorphing = false;
	float transition = 0.0f;

	Morph* morphOff, *morphOn;

	GameObject* knob;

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