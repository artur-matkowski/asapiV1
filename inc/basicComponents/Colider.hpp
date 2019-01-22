#ifndef H_COLIDER
#define H_COLIDER
#include "GameObject.hpp"

class Colider : public ComponentBase
{
public:
	ComponentType ComponentTypeID()
	{
		return COLIDER;
	}

	void Init(GameObject &);

	void Update(GameObject &, float deltaTime);

	void OnMouseButtonDown() = 0;
	void OnMouseButtonUp() = 0;
	void OnMouseDrag() = 0;
	void OnMouseMove() = 0;

};

#endif