#ifndef H_Slimak
#define H_Slimak
#include "GameObject.hpp"
#include "OgleSystems.hpp"
#include "Types.hpp"
#include <mutex>

using std::mutex;

class Slimak: public ComponentBase
{
protected:
	float state = 0.0f;
	float targetState = 0.0f;

	GameObject* knob;

	ShadedMaterial* mat;

	float tempo =  0.0;

	mutex mut;
public:
	ComponentType ComponentTypeID()
	{
		return SLIMAK;
	}

	Slimak(float tempo);

	void OnAttach(GameObject &);

	void Update(float deltaTime);

	void SetSlimakTempo_ThSafe(float tempo);

};

#endif