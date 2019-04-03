#ifndef H_SlideMenu
#define H_SlideMenu
#include "Transformation.hpp"
#include "GameObject.hpp"

class SlideMenu: public ComponentBase
{
	Transformation active;
	Transformation inactive;

	bool isDirty = false;
	float targetWeight = 1.0;
	float currentWeight = 1.0;

	float tempo = 0.0f;

public:
	ComponentType ComponentTypeID()
	{
		return SLIDERMENU;
	}

	void OnAttach(GameObject &);

	void Update(float deltaTime);

	void SetActive();
	void SetInactive();

};

#endif
