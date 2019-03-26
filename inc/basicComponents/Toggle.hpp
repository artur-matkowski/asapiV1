#ifndef H_TOGGLE
#define H_TOGGLE
#include "GameObject.hpp"
#include "morph.hpp"
#include "OgleSystems.hpp"
#include "TextureBlendMaterial.hpp"

class Toggle: public ComponentBase
{
	bool isOn = true, isMorphing = false;
	float transition = 0.0f;

	TextureBlendMaterial* mat;
	GameObject* knob;

public:
	ComponentType ComponentTypeID()
	{
		return TOGGLE;
	}

	void OnAttach(GameObject &);

	void Update(float deltaTime);

	void Flip();

	static void OnMouseClicked(OGLESYSTEMS::EVENT::EVENTDATABASE * , void* );
};

#endif