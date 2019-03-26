#ifndef H_Slimak
#define H_Slimak
#include "GameObject.hpp"
#include "OgleSystems.hpp"
#include "Types.hpp"

class Slimak: public ComponentBase
{
protected:
	float state = 0.0f;

	GameObject* knob;

	ShadedMaterial* mat;

	float tempo =  0.2;
public:
	ComponentType ComponentTypeID()
	{
		return SLIMAK;
	}

	Slimak(float tempo);

	void OnAttach(GameObject &);

	void Update(float deltaTime);

	void SetSlimakState(bool active);

};

#endif