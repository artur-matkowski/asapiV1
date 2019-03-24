#ifndef H_SLIDER
#define H_SLIDER
#include "GameObject.hpp"


class Slider: public ComponentBase
{
protected:
	float fill = 0.0f;

public:
	ComponentType ComponentTypeID()
	{
		return SLIDER;
	}

	void Init(GameObject &);

	void Update(float deltaTime);

	void SetSlider(float val);

};

#endif