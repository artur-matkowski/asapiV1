#ifndef H_Gauge
#define H_Gauge
#include "GameObject.hpp"

class Gauge: public ComponentBase
{
	float targetVal = 140.0;

public:
	ComponentType ComponentTypeID()
	{
		return GAUGE;
	}

	void Init(GameObject &);

	void Update(GameObject &, float deltaTime);
};

#endif