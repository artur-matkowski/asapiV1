#ifndef H_Flame
#define H_Flame
#include "GameObject.hpp"
#include "OgleSystems.hpp"
#include "Types.hpp"
#include <mutex>

using std::mutex;

class Flame: public ComponentBase
{
protected:
	float state = 0.0f;

	GameObject* knob;

	FlameMaterial* mat;

	float tempo =  0.0;

	mutex mut;
public:
	ComponentType ComponentTypeID()
	{
		return FLAME;
	}

	Flame();

	void OnAttach(GameObject &);

	void Update(float deltaTime);
};

#endif